#include "Model/GameModel.h"
#include <iostream>
#include <ostream>
#include <QFile>
#include <vector>
#include <algorithm>
#include <random>
#include <stdexcept>
#include "Model/Entities/Components/Transform/TransformComponent.h"
#include <qimage.h>
#include <set>
#include <nlohmann/json.hpp>
#include "eNetArch/NetworkClient.h"
#include "Model/Alg/Chaikin.h"
#include "Model/Entities/Components/Animation/PlayerAnimationComponent.h"
#include "Model/Entities/Components/Animation/ProjectileAnimationComponent.h"
#include "Model/Entities/Components/Animation/WeaponAnimationComponent.h"
#include "Model/Entities/Components/Body/RigidBodyComponent.h"
#include "Model/Entities/Components/Data/WeaponStateComponent.h"
#include "Model/Entities/Components/Movement/MovementComponent.h"
#include "Model/Entities/Components/Input/PlayerInputHandlerComponent.h"
#include "Model/Entities/Components/Input/WeaponInputHandlerComponent.h"
#include "Model/Entities/Components/Physics/PlayerPhysicsComponent.h"
#include "Model/Entities/Components/Physics/ProjectilePhysicsComponent.h"
#include <glm/glm.hpp>
#include "Model/Entities/Components/Data/DamageDataComponent.h"
#include "Model/Entities/Components/Data/PlayerDataComponent.h"


namespace client::model {
    GameModel::GameModel(networking::NetworkClient& networkClient, uint32_t playerId, const std::string& mapId, float roundDuration, int weaponCount):
    _networkClient(networkClient), _playerId(playerId), _mapId(mapId), _roundDuration(roundDuration), _weaponCount(weaponCount), _httpRepository("127.0.0.1", 5000) {
        _renderableFactory = std::make_unique<entities::components::RenderableComponentFactory>();
        _collisionHandler = std::make_unique<systems::CollisionHandler>();
    }

    void GameModel::setRenderState(std::shared_ptr<dto::RenderState> renderState) {
        _renderState = std::move(renderState);
    }

    event::EventReactor::Sender GameModel::getEventSender() const {
        return _eventReactor.sender();
    }

    void GameModel::start() {
        _gameThread = std::thread([this]() {
           run();
        });
    }

    void GameModel::stop() {
        _running.store(false, std::memory_order::relaxed);
        _gameThread.join();
    }

    using Clock = std::chrono::steady_clock;

    void GameModel::run() {
    auto lastTime = Clock::now();
        initEventListeners();
        while (_running.load()) {
			// Poll incoming messages from the network client and push them to the event reactor
            //*
			// MessageRepository::pullIncomingMessages() returns a vector of NetworkEvent objects, which we can then process and post to the event reactor.
			// and its iteration drains the incoming queue in the MessageRepository, so we don't have to worry about processing the same message multiple times.
            // **

			std::vector<model::events::NetworkEvent> IncomingNetworkEvents = _networkClient.repository.pullIncomingMessages();

			// Process the network events and post them to the event reactor
            for (const auto& nEvent: IncomingNetworkEvents) {
                std::visit([&](const auto& event) {
                    using T = std::decay_t<decltype(event)>;
                    auto sender = _eventReactor.sender();
                        sender.post(event, events::EventOrigin::NETWORK);
                    },
                    nEvent
                );
            }


            auto currentTime = Clock::now();
            float dt = std::chrono::duration<float>(currentTime - lastTime).count();
            lastTime = currentTime;

            handleTurnTime(dt);
            updateWeaponStates(dt);
            _eventReactor.handleEvents();
            updateEntityPositions(dt);
            handleCollisions();
            updateJumpStates(dt);
            updateAnimations(dt);
            emitPlayerEntitySnapshot();
            updateRenderState();

        }
        _entities.clear();
        _spawnProjectileSubscription.reset();
        _spawnHitFieldSubscription.reset();
        _destroyEntitySubscription.reset();
        _initialStateSubscription.reset();
        _outgoingSubscriptions.clear();
        _consolidateOpponentEntitySnapshotSubscription.reset();
        _turnSubscription.reset();
        _gameFinishedSubscription.reset();
        _spawnWeaponSubscription.reset();
        _weaponPickUpSubscription.reset();
    }

    void GameModel::initEventListeners() {
        _eventReactor.bindToCurrentThread();

        //events:
        // --- KIMENŐ HÁLÓZATI ÜZENETEK (Reactor -> MessageRepository) ---
        _outgoingSubscriptions.clear();
        auto forwardOutgoing = [this](const auto& event, events::EventOrigin origin) {
            if (origin == events::EventOrigin::INTERNAL) {
                _networkClient.repository.pushOutgoingMessage(event);
            }
        };

        _outgoingSubscriptions.push_back(_eventReactor.subscribe<events::SpawnProjectileEvent>(forwardOutgoing));
        _outgoingSubscriptions.push_back(_eventReactor.subscribe<events::SpawnHitFieldEvent>(forwardOutgoing));
        _outgoingSubscriptions.push_back(_eventReactor.subscribe<events::DestroyEntityEvent>(forwardOutgoing));
        _outgoingSubscriptions.push_back(_eventReactor.subscribe<events::SpawnWeaponEvent>(forwardOutgoing));
        _outgoingSubscriptions.push_back(_eventReactor.subscribe<events::PlayerEntitySnapshotEvent>(forwardOutgoing));
        _outgoingSubscriptions.push_back(_eventReactor.subscribe<events::WeaponPickupEvent>(forwardOutgoing));
        _outgoingSubscriptions.push_back(_eventReactor.subscribe<events::CharacterSelectedEvent>(forwardOutgoing));
        _outgoingSubscriptions.push_back(_eventReactor.subscribe<events::ReadyEvent>(forwardOutgoing));
        _outgoingSubscriptions.push_back(_eventReactor.subscribe<events::StartRoundEvent>(forwardOutgoing));
        _outgoingSubscriptions.push_back(_eventReactor.subscribe<events::EndRoundEvent>(forwardOutgoing));
        _outgoingSubscriptions.push_back(_eventReactor.subscribe<events::EndGameEvent>(forwardOutgoing));
        _outgoingSubscriptions.push_back(_eventReactor.subscribe<events::InitEvent>(forwardOutgoing));

        _spawnHitFieldSubscription.reset();
        _spawnHitFieldSubscription = _eventReactor.subscribe<events::SpawnHitFieldEvent>(
            [this](const events::SpawnHitFieldEvent& event) {
                spawnHitField(event);
            }
        );


        _spawnProjectileSubscription.reset();
        _spawnProjectileSubscription = _eventReactor.subscribe<events::SpawnProjectileEvent>(
            [this](const events::SpawnProjectileEvent& event) {
                spawnProjectile(event);
            }
        );

        _destroyEntitySubscription.reset();
        _destroyEntitySubscription = _eventReactor.subscribe<events::DestroyEntityEvent>(
            [this](const events::DestroyEntityEvent& event) {
                destroyEntity(event);
            }
        );

        _initialStateSubscription.reset();
        _initialStateSubscription = _eventReactor.subscribe<events::InitEvent>(
            [this](const events::InitEvent& event) {
                setUpInitialState(event);
            }
        );

        _consolidateOpponentEntitySnapshotSubscription.reset();
        _consolidateOpponentEntitySnapshotSubscription = _eventReactor.subscribe<events::PlayerEntitySnapshotEvent>(
            [this](const events::PlayerEntitySnapshotEvent& event, events::EventOrigin origin) {
                if (origin == events::EventOrigin::NETWORK) {
                    consolidateOpponentEntitySnapshot(event);
                }
            }
        );

        _turnSubscription.reset();
        _turnSubscription = _eventReactor.subscribe<events::StartRoundEvent>(
            [this](const events::StartRoundEvent& event, events::EventOrigin origin) {
                if (origin == events::EventOrigin::NETWORK) {
                    handleTurnStart(event);
                }
            }
        );

        _gameFinishedSubscription.reset();
        _gameFinishedSubscription = _eventReactor.subscribe<events::EndGameEvent> (
            [this](const events::EndGameEvent& event, events::EventOrigin origin) {
                if (origin == events::EventOrigin::NETWORK) {
                    handleGameEnd(event);
                }
            }
        );

        _spawnWeaponSubscription.reset();
        _spawnWeaponSubscription = _eventReactor.subscribe<events::SpawnWeaponEvent>(
            [this](const events::SpawnWeaponEvent& event, events::EventOrigin origin) {
                handleWeaponSpawnEvent(event);
            }
        );

        _weaponPickUpSubscription.reset();
        _weaponPickUpSubscription = _eventReactor.subscribe<events::WeaponPickupEvent>(
            [this](const events::WeaponPickupEvent& event, events::EventOrigin origin) {
                handleWeaponPickUp(event);
            }
        );
    }

    void GameModel::spawnProjectile(const events::SpawnProjectileEvent &event) {

        entities::components::ProjectileAnimationComponent::ProjectileAnimationStateDefinition idle{
            .offsetX = 0.0f,
            .offsetY = 0.0f,
            .tileSize = 64.f,
            .tileCount = 6,
            .duration = 1.0f,
            .looped = true
        };

        entities::components::ProjectileAnimationComponent::ProjectileAnimationStateDefinition destroy{
            .offsetX = 0.0f,
            .offsetY = 64.0f,
            .tileSize = 64.f,
            .tileCount = 6,
            .duration = 1.0f,
            .looped = false
        };


        entities::components::ProjectileAnimationComponent::ProjectileAnimationDefinition animations = {
            {entities::components::ProjectileAnimationComponent::ProjectileAnimationTypes::IDLE, idle},
            {entities::components::ProjectileAnimationComponent::ProjectileAnimationTypes::DESTROY, destroy},
        };

        auto texture = _availableTexturesMap[event.texture];
        auto entity = std::make_unique<entities::Entity>(++_nextEntityId, entities::EntityType::PROJECTILE);
        entity->emplaceComponent<entities::components::RenderComponent>(_animatedTexturedGeometryId, texture.id);
        auto& transformComponent = entity->emplaceComponent<entities::components::TransformComponent>();
        transformComponent.setPosition(event.startPosition);
        entity->emplaceComponent<entities::components::ProjectilePhysicsComponent>(transformComponent, event.direction * event.velocity);
        entity->emplaceComponent<entities::components::RigidBodyComponent>(entities::systems::CircleShape());
        entity->emplaceComponent<entities::components::ProjectileAnimationComponent>(animations, _eventReactor, *entity);
        entity->emplaceComponent<entities::components::DamageDataComponent>(event.damage, event.ignoreEntity);

        _entities.emplace(_nextEntityId, std::move(entity));
    }

    void GameModel::spawnHitField(const events::SpawnHitFieldEvent &event) {
        auto entity = std::make_unique<entities::Entity>(++_nextEntityId, entities::EntityType::HITFIELD);
        auto& transformComponent = entity->emplaceComponent<entities::components::TransformComponent>();
        transformComponent.setPosition(event.startPosition);
        entity->emplaceComponent<entities::components::RigidBodyComponent>(entities::systems::CircleShape());
        entity->emplaceComponent<entities::components::DamageDataComponent>(event.damage, event.ignoreEntity);

        _entities.emplace(_nextEntityId, std::move(entity));
    }

    void GameModel::destroyEntity(const events::DestroyEntityEvent &event) {
        _entities.erase(event.entityId);
    }

    void GameModel::setUpInitialState(const events::InitEvent &event) {
        if (_initDone)
            return;

        _nextEntityId = event.playerEntityId;
        _nextEntityId++;

        auto animationDefinition = createPlayerAnimationDefinition();
        auto wormConfigJson = loadWormConfig();

        //Query needed worm config for each player
        nlohmann::json configForPlayer;
        nlohmann::json configForOpponent;
        for (const auto& item: wormConfigJson) {
            if (item["id"].get<uint32_t>() == event.playerCharacterIndex) {
                configForPlayer = item;
            }
            if (item["id"].get<uint32_t>() == event.opponentCharacterIndex) {
                configForOpponent = item;
            }
        }

        //Create worm for player
        auto wormTexture = _availableTexturesMap[configForPlayer["spriteSheet"].get<std::string>()];
        auto wormEntity = std::make_unique<entities::Entity>(event.playerEntityId, entities::EntityType::PLAYER);
        wormEntity->emplaceComponent<entities::components::RenderComponent>(_animatedTexturedGeometryId, wormTexture.id);
        auto& transformComponent = wormEntity->emplaceComponent<entities::components::TransformComponent>();
        transformComponent.setPosition(event.playerPosition);
        auto& movementComponent = wormEntity->emplaceComponent<entities::components::MovementComponent>();
        auto& inputHandler = wormEntity->emplaceComponent<entities::components::PlayerInputHandlerComponent>(movementComponent);
        wormEntity->emplaceComponent<entities::components::PlayerDataComponent>(configForPlayer["health"].get<float>());
        inputHandler.subscribe(_eventReactor, _onTurn);
        wormEntity->emplaceComponent<entities::components::PlayerPhysicsComponent>(
            movementComponent,
            transformComponent,
            configForPlayer["speed"].get<float>(),
            configForPlayer["jumpSpeed"].get<float>()
        );
        wormEntity->emplaceComponent<entities::components::RigidBodyComponent>(entities::systems::CircleShape());
        wormEntity->emplaceComponent<entities::components::PlayerAnimationComponent>(animationDefinition);
        _entities.emplace(event.playerEntityId, std::move(wormEntity));
        _playerEntityId = event.playerEntityId;
        



        //Create worm for opponent
        auto wormTextureOpponent = _availableTexturesMap[configForOpponent["spriteSheet"].get<std::string>()];
        auto wormEntityOpponent = std::make_unique<entities::Entity>(event.opponentEntityId, entities::EntityType::PLAYER);
        wormEntityOpponent->emplaceComponent<entities::components::RenderComponent>(_animatedTexturedGeometryId, wormTextureOpponent.id);
        auto& transformComponentOpponent = wormEntityOpponent->emplaceComponent<entities::components::TransformComponent>();
        transformComponentOpponent.setPosition(event.opponentPosition);
        wormEntityOpponent->emplaceComponent<entities::components::RigidBodyComponent>(entities::systems::CircleShape());
        wormEntityOpponent->emplaceComponent<entities::components::PlayerDataComponent>(configForOpponent["health"].get<float>());
        wormEntityOpponent->emplaceComponent<entities::components::PlayerAnimationComponent>(animationDefinition);
        _entities.emplace(event.opponentEntityId, std::move(wormEntityOpponent));
        _opponentEntityId = event.opponentEntityId;

        _initDone = true;
        _networkClient.repository.pushOutgoingMessage({events::ReadyEvent{_playerId}});
    }


    void GameModel::consolidateOpponentEntitySnapshot(const events::PlayerEntitySnapshotEvent &event) {
        auto entityIt = _entities.find(event.entityId);
        if (entityIt == _entities.end()) {
            return;
        }

        auto& entity = entityIt->second;

        auto* transformComponent = entity->getComponent<entities::components::TransformComponent>();
        auto* animationComponent = entity->getComponent<entities::components::PlayerAnimationComponent>();
        auto* dataComponent = entity->getComponent<entities::components::PlayerDataComponent>();

        dataComponent->setHealth(event.health);
        transformComponent->setPosition(event.position);
        animationComponent->setAnimationType(event.animationType);
        animationComponent->setAnimationTime(event.currentAnimationTime);
        animationComponent->setFacingRight(event.facingRight);

        auto childEntityIt = std::ranges::find_if(
                _entities.begin(), _entities.end(),
                [&](const auto& item) {
                    if (item.second->hasOwner())
                        return item.second->getOwner().getId() == event.entityId;
                    return false;
                }
            );
        if (childEntityIt != _entities.end()) {
            auto childAnimComponent = childEntityIt->second->getComponent<entities::components::WeaponAnimationComponent>();
            childAnimComponent->setFacingRight(event.facingRight);
            childAnimComponent->setAnimationTime(event.weaponAnimationTime);
            childAnimComponent->setAnimationType(event.weaponAnimationType);
        }
    }


    void GameModel::handleTurnStart(const events::StartRoundEvent &event) {
        if (event.playerId != _playerEntityId)
            return;

        if (_onTurn)
            return;

        _currentRoundDuration = _roundDuration;
        _onTurn = true;
    }

    void GameModel::handleGameEnd(const events::EndGameEvent &event) {
        _gameFinished = true;
        _won = event.win;
    }

    void GameModel::handleWeaponSpawnEvent(const events::SpawnWeaponEvent &event) {
        _weaponCount--;
        auto config = loadWeaponConfig();

        for (const auto& item: config) {
            if (item["id"].get<uint32_t>() == event.weaponId) {
                createWeaponEntity(
                    event.entityId,
                    event.position,
                    item["damage"].get<float>(),
                    item["type"].get<std::string>() != "projectile",
                    item["projectile"].get<std::string>(),
                    10.f,
                    3,
                    item["useCount"].get<uint32_t>(),
                    item["spriteSheet"].get<std::string>()
                );
                break;
            }
        }
    }

    void GameModel::handleWeaponPickUp(const events::WeaponPickupEvent &event) {
        auto playerIt = _entities.find(event.playerEntityId);
        auto weaponIt = _entities.find(event.weaponEntityId);
        if (playerIt == _entities.end() || weaponIt == _entities.end()) {
            return;
        }

        weaponIt->second->removeComponent<entities::components::TransformComponent>();
        weaponIt->second->removeComponent<entities::components::RigidBodyComponent>();
        if (event.playerEntityId != _playerEntityId) {
            weaponIt->second->removeComponent<entities::components::WeaponInputHandlerComponent>();
        }
        weaponIt->second->setOwner(playerIt->second.get());
    }


    void GameModel::preloadAllTexturesAndCommonGeometries() {

        _availableTexturesMap.insert({
            ":/images/background.png",
            loadTextureFromResource(++_nextItemid,":/images/background.png", false)
        });

        _availableTexturesMap.insert({
           ":/images/terain.png",
           loadTextureFromResource(++_nextItemid,":/images/terain.png", true)
       });

        _availableTexturesMap.insert({
           ":/images/worm_blue.png",
           loadTextureFromResource(++_nextItemid,":/images/worm_blue.png", false)
       });

        _availableTexturesMap.insert({
           ":/images/worm_red.png",
           loadTextureFromResource(++_nextItemid,":/images/worm_red.png", false)
       });

        _availableTexturesMap.insert({
           ":/images/melee_weapon.png",
           loadTextureFromResource(++_nextItemid,":/images/melee_weapon.png", false)
       });

        _availableTexturesMap.insert({
          ":/images/projectile.png",
          loadTextureFromResource(++_nextItemid,":/images/projectile.png", false)
        });

        _availableTexturesMap.insert({
          ":/images/weapon_projectile.png",
          loadTextureFromResource(++_nextItemid,":/images/weapon_projectile.png", false)
        });

        for (const auto& pair: _availableTexturesMap) {
            _initDtos.emplace_back(pair.second);
        }

        auto texturedSquare = _renderableFactory->makeTexturedSquare();
        auto animatedTexturedSquare = _renderableFactory->makeTexturedTileAnimatedSquare();
        auto splineGeometry = _renderableFactory->makeTexturedSpline(
            _terrainPoints,
            0.0f
        );

        _initDtos.emplace_back(texturedSquare);
        _initDtos.emplace_back(animatedTexturedSquare);
        _initDtos.emplace_back(splineGeometry);

        _texturedSplineGeometryId = splineGeometry.id;
        _texturedSquareGeometryId = texturedSquare.id;
        _animatedTexturedGeometryId = animatedTexturedSquare.id;

    }

    void GameModel::createBackgroundEntity() {
        auto backgroundTexture = _availableTexturesMap[":/images/background.png"];;
        auto entity = std::make_unique<entities::Entity>(backgroundId, entities::EntityType::BACKGROUND);
        entity->emplaceComponent<entities::components::RenderComponent>(_texturedSquareGeometryId, backgroundTexture.id);
        auto& transformComponent1 = entity->emplaceComponent<entities::components::TransformComponent>();
        transformComponent1.setScale({_width, _height});
        _entities.emplace(backgroundId, std::move(entity));
    }

    void GameModel::createTerrainEntity() {
        //Ez csak egyszer fut.
        auto terrainTexture = _availableTexturesMap[":/images/terain.png"];
        auto terrainEntity = std::make_unique<entities::Entity>(mapId, entities::EntityType::MAP);
        terrainEntity->emplaceComponent<entities::components::RenderComponent>(_texturedSplineGeometryId, terrainTexture.id);
        auto& transformComponent3 = terrainEntity->emplaceComponent<entities::components::TransformComponent>();
        transformComponent3.setPosition({ -_width / 2.0f, -_height / 2.0f});
        terrainEntity->emplaceComponent<entities::components::RigidBodyComponent>(entities::systems::PolylineShape(_terrainPoints));
        _entities.emplace(mapId, std::move(terrainEntity));
    }


    entities::components::PlayerAnimationComponent::PlayerAnimationDefinition GameModel::createPlayerAnimationDefinition() {
        //Worm
        entities::components::PlayerAnimationComponent::PlayerAnimationStateDefinition idle{
            .offsetX = 0.0f,
            .offsetY = 0.0f,
            .tileSize = 64.f,
            .tileCount = 6,
            .duration = 1.0f,
            .looped = true
        };

        entities::components::PlayerAnimationComponent::PlayerAnimationStateDefinition walk{
            .offsetX = 0.0f,
            .offsetY = 64.0f,
            .tileSize = 64.f,
            .tileCount = 6,
            .duration = 1.0f,
            .looped = true
        };

        entities::components::PlayerAnimationComponent::PlayerAnimationStateDefinition jump{
            .offsetX = 0.0f,
            .offsetY = 128.0f,
            .tileSize = 64.f,
            .tileCount = 6,
            .duration = 1.0f,
            .looped = false
        };

        entities::components::PlayerAnimationComponent::PlayerAnimationStateDefinition fall{
            .offsetX = 0.0f,
            .offsetY = 192.0f,
            .tileSize = 64.f,
            .tileCount = 6,
            .duration = 1.0f,
            .looped = true
        };

        entities::components::PlayerAnimationComponent::PlayerAnimationStateDefinition die{
            .offsetX = 0.0f,
            .offsetY = 0.0f,
            .tileSize = 64.f,
            .tileCount = 6,
            .duration = 1.0f,
            .looped = false
        };

        entities::components::PlayerAnimationComponent::PlayerAnimationDefinition animations{
            {entities::components::PlayerAnimationComponent::PlayerAnimationTypes::IDLE, idle},
            {entities::components::PlayerAnimationComponent::PlayerAnimationTypes::WALK, walk},
            {entities::components::PlayerAnimationComponent::PlayerAnimationTypes::JUMP, jump},
            {entities::components::PlayerAnimationComponent::PlayerAnimationTypes::FALL, fall},
            {entities::components::PlayerAnimationComponent::PlayerAnimationTypes::DIE, die}
        };

        return animations;
    }


    nlohmann::json GameModel::loadWormConfig() {
        QFile file(":/config/characterConfig.json");

        if (!file.open(QIODevice::ReadOnly)) {
            throw std::runtime_error("Cannot open characterConfig.json");
        }

        QByteArray data = file.readAll();

        return nlohmann::json::parse(
            data.constData(),
            data.constData() + data.size()
        );
    }

    nlohmann::json GameModel::loadWeaponConfig() {
        QFile file(":/config/weaponConfig.json");

        if (!file.open(QIODevice::ReadOnly)) {
            throw std::runtime_error("Cannot open weaponConfig.json");
        }

        QByteArray data = file.readAll();

        return nlohmann::json::parse(
            data.constData(),
            data.constData() + data.size()
        );
    }


    void GameModel::createWeaponEntity(
            entities::Entity::EntityId id,
            const glm::vec2& position,
            float damage,
            bool melee,
            const std::string& projectileTexture,
            float projectileSpeed,
            float projectileCooldown,
            uint32_t useCount,
            const std::string& texturePath
    ) {

        std::cout << "weapon cerated" << std::endl;

        entities::components::WeaponAnimationComponent::WeaponAnimationStateDefinition idle{
            .offsetX = 0.0f,
            .offsetY = 0.0f,
            .tileSize = 64.f,
            .tileCount = 6,
            .duration = 1.0f,
            .looped = true
        };

        entities::components::WeaponAnimationComponent::WeaponAnimationStateDefinition fire{
            .offsetX = 0.0f,
            .offsetY = 64.0f,
            .tileSize = 64.f,
            .tileCount = 6,
            .duration = 1.0f,
            .looped = false
        };

        entities::components::WeaponAnimationComponent::WeaponAnimationStateDefinition destroy{
            .offsetX = 0.0f,
            .offsetY = 128.0f,
            .tileSize = 64.f,
            .tileCount = 6,
            .duration = 1.0f,
            .looped = false
        };

        entities::components::WeaponAnimationComponent::WeaponAnimationDefinition animations = {
            {entities::components::WeaponAnimationComponent::WeaponAnimationTypes::IDLE, idle},
            {entities::components::WeaponAnimationComponent::WeaponAnimationTypes::FIRE, fire},
            {entities::components::WeaponAnimationComponent::WeaponAnimationTypes::DESTROY, destroy},
        };

        auto texture = _availableTexturesMap[texturePath];
        auto entity = std::make_unique<entities::Entity>(id, entities::EntityType::WEAPON);
        entity->emplaceComponent<entities::components::WeaponAnimationComponent>(animations, _eventReactor, *entity);
        entity->emplaceComponent<entities::components::RenderComponent>(_animatedTexturedGeometryId, texture.id);
        entity->emplaceComponent<entities::components::WeaponStateComponent>(
            damage,
            melee,
            projectileTexture,
            projectileSpeed,
            projectileCooldown,
            useCount
        );
        auto& inputHandler = entity->emplaceComponent<entities::components::WeaponInputHandlerComponent>(*entity, _eventReactor);
        inputHandler.subscribe(_eventReactor, _onTurn);
        entity->emplaceComponent<entities::components::RigidBodyComponent>(entities::systems::CircleShape(0.5f));
        auto& transformComponent = entity->emplaceComponent<entities::components::TransformComponent>();
        transformComponent.setPosition(position);

        _entities.emplace(id, std::move(entity));
    }


    void GameModel::createBarrierEntity(const glm::vec2& pos, const std::vector<glm::vec2>& points) {
        auto barrier = std::make_unique<entities::Entity>(++_nextEntityId, entities::EntityType::BARRIER);
        auto &BarrierTransform = barrier->emplaceComponent<entities::components::TransformComponent>();
        BarrierTransform.setPosition(pos);
        barrier->emplaceComponent<entities::components::RigidBodyComponent>(entities::systems::PolylineShape(points));
        _entities.emplace(_nextEntityId, std::move(barrier));
    }

    camera::Camera &GameModel::getCamera() {
        return *_camera;
    }


    //Setup from controller thread(Demo, needs repository for backend)
    std::vector<std::variant<dto::GeometryDTO, dto::TextureDTO> > GameModel::init() {

        auto mapLoaded = _httpRepository.LoadMap(_mapId);
        if (!mapLoaded.success) {
            throw std::runtime_error(mapLoaded.error);
        }

        auto dto = std::get<dto::MapDTO>(mapLoaded.data.value());

        _terrainPoints = alg::chaikin::chaikinSmooth(dto.controlPoints, 3);
        _width = static_cast<float>(dto.width);
        _height = static_cast<float>(dto.height);

        _camera = std::make_unique<camera::Camera>(_width, _height);

        preloadAllTexturesAndCommonGeometries();
        createBackgroundEntity();
        createTerrainEntity();
        createBarrierEntity({-_width/ 2, 0.f}, leftBarrierPoints);
        createBarrierEntity({_width/ 2, 0.f}, rightBarrierPoints);

        return _initDtos;
    }

    void GameModel::updateEntityPositions(float dt) {
        for (auto& entity : _entities | std::views::values) {
            if (auto* physicsComponent = entity->getComponent<entities::components::PhysicsComponent>()) {
                physicsComponent->update(dt);
            }
        }
    }

    void GameModel::handleCollisions() {
        std::vector<entities::systems::CollisionResult> collisions;
        for (const auto& entityA : _entities) {
            for (const auto& entityB : _entities) {
                if (entityA.first != entityB.first) {
                    if (auto collision = entities::systems::CollisionDetector::detectCollision(
                        *entityA.second, *entityB.second)
                    ) {
                        collisions.emplace_back(*collision);
                    }
                }
            }
        }

        std::set<std::pair<uint64_t, uint64_t>> seen;

        std::erase_if(collisions, [&](const entities::systems::CollisionResult& collision) {
            auto idA = collision.entityA->getId();
            auto idB = collision.entityB->getId();

            auto key = std::minmax(idA, idB);

            return !seen.emplace(key.first, key.second).second;
        });

        for (const auto& collision : collisions) {
            _collisionHandler->handleCollision(collision, _eventReactor);
        }
    }

    void GameModel::updateJumpStates(float dt) {
        for (auto& entity : _entities | std::views::values) {
            if (auto playerPhysics = entity->getComponent<entities::components::PlayerPhysicsComponent>()) {
                playerPhysics->updateAirState(dt);
            }
        }
    }

    void GameModel::updateAnimations(float dt) {
        for (auto& entity : _entities | std::views::values) {
            if (auto animationComponent = entity->getComponent<entities::components::AnimationComponent>()) {
                animationComponent->setAnimationState(*entity);
                animationComponent->update(dt);
            }
        }
    }

    void GameModel::updateWeaponStates(float dt) {
        for (auto& entity : _entities | std::views::values) {
            if (auto weaponStateComponent = entity->getComponent<entities::components::WeaponStateComponent>()) {
                weaponStateComponent->update(dt);
            }
        }
    }


    void GameModel::updateRenderState() {
        auto state = std::make_shared<dto::RenderStateDTO>();

        state->projection = _camera->getP();
        state->view = _camera->getV();

        std::vector<entities::Entity*> sortedEntities;
        sortedEntities.reserve(_entities.size());

        for (const auto& [id, entity] : _entities) {
            sortedEntities.push_back(entity.get());
        }

        std::ranges::sort(
            sortedEntities,
            {},
            [](const entities::Entity* entity) {
                return static_cast<int>(entity->getType());
            }
        );

        for (const auto& entity : sortedEntities) {
            auto* renderComponent = entity->getComponent<entities::components::RenderComponent>();
            auto* transformComponent = entity->getComponent<entities::components::TransformComponent>();
            auto* animationComponent = entity->getComponent<entities::components::AnimationComponent>();
            if (renderComponent && transformComponent && !animationComponent) {
                dto::StaticRenderInstanceDTO dto{
                    .geometryId = renderComponent->getGeometryId(),
                    .textureId = renderComponent->getTextureId(),
                    .transform = transformComponent->getTransform(),
                };
                if (entity->getId() == backgroundId) {
                    state->background=dto;
                }
                else if (entity->getId() == mapId) {
                    state->map = dto;
                }
                else {
                    state->entities.push_back(dto);
                }
            }
            else if (renderComponent && transformComponent && animationComponent) {
                dto::AnimatedRenderInstanceDTO dto {
                    .geometryId = renderComponent->getGeometryId(),
                    .textureId = renderComponent->getTextureId(),
                    .transform = transformComponent->getTransform(),
                    .animOffsetX = animationComponent->getOffsetX(),
                    .animOffsetY = animationComponent->getOffsetY(),
                    .animSpriteSize = animationComponent->getSpriteSize(),
                    .facingRight = static_cast<uint32_t>(animationComponent->isFacingRight())
                };

                state->animated.push_back(dto);
            }
            else if (animationComponent && renderComponent && entity->hasOwner()) {
                auto& owner = entity->getOwner();
                auto ownerTransform = owner.getComponent<entities::components::TransformComponent>();
                auto ownerAnimationComponent = owner.getComponent<entities::components::AnimationComponent>();
                if (ownerTransform && ownerAnimationComponent) {
                    dto::AnimatedRenderInstanceDTO dto {
                        .geometryId = renderComponent->getGeometryId(),
                        .textureId = renderComponent->getTextureId(),
                        .transform = glm::scale(
                            ownerTransform->getTransform(),
                            glm::vec3(0.55f, 0.55f, 1.0f)
                        ),
                        .animOffsetX = animationComponent->getOffsetX(),
                        .animOffsetY = animationComponent->getOffsetY(),
                        .animSpriteSize = animationComponent->getSpriteSize(),
                        .facingRight = static_cast<uint32_t>(ownerAnimationComponent->isFacingRight())
                    };

                    state->animated.push_back(dto);
                }
            }
        }


        if (auto playerIt = _entities.find(_playerEntityId); playerIt != _entities.end()) {
            if (auto* dataComponent = playerIt->second->getComponent<entities::components::PlayerDataComponent>()) {
                state->playerHealth = dataComponent->getHealth();
                state->playerMaxHealth = dataComponent->getMaxHealth();
            }
        }

        if (auto opponentIt = _entities.find(_opponentEntityId); opponentIt != _entities.end()) {
            if (auto* dataComponent = opponentIt->second->getComponent<entities::components::PlayerDataComponent>()) {
                state->opponentHealth = dataComponent->getHealth();
                state->opponentMaxHealth = dataComponent->getMaxHealth();
            }
        }

        state->remainingSecond = _currentRoundDuration.count();
        state->finished = _gameFinished;
        state->won = _won;

        _renderState->store(
            std::move(state),
            std::memory_order::release
        );
    }


    void GameModel::emitPlayerEntitySnapshot() {
        if (_playerEntityId != entities::Entity::INVALID_ENTITY_ID) {
            auto entityIt = _entities.find(_playerEntityId);
            if (entityIt == _entities.end()) {
                return;
            }

            const auto& entity = entityIt->second;

            auto* transformComponent = entity->getComponent<entities::components::TransformComponent>();
            auto* animationComponent = entity->getComponent<entities::components::PlayerAnimationComponent>();
            auto* dataComponent = entity->getComponent<entities::components::PlayerDataComponent>();

            events::PlayerEntitySnapshotEvent event{};
            event.entityId = _playerEntityId;
            event.position = transformComponent->getPosition();
            event.animationType = animationComponent->getAnimationType();
            event.currentAnimationTime = animationComponent->getAnimationTime();
            event.health = dataComponent->getHealth();
            event.facingRight = animationComponent->isFacingRight();

            auto childEntityIt = std::ranges::find_if(
                _entities.begin(), _entities.end(),
                [&](const auto& item) {
                    if (item.second->hasOwner())
                        return item.second->getOwner().getId() == _playerEntityId;
                    return false;
                }
            );
            if (childEntityIt != _entities.end()) {
                auto childAnimComponent = childEntityIt->second->getComponent<entities::components::WeaponAnimationComponent>();
                event.weaponAnimationType = childAnimComponent->getAnimationType();
                event.weaponAnimationTime = childAnimComponent->getAnimationTime();
            }

            auto sender = _eventReactor.sender();
            sender.post(event);
        }
    }

    void GameModel::handleTurnTime(float dt) {
        if (!_onTurn)
            return;


        _currentRoundDuration -= std::chrono::duration<float>(dt);
        if (_currentRoundDuration.count() <= 0.0f) {
            _onTurn = false;
            auto playerEntityIt = _entities.find(_playerEntityId);
            if (playerEntityIt != _entities.end()) {
                auto* movementComp = playerEntityIt->second->getComponent<entities::components::MovementComponent>();
                movementComp->setDirection({0, 0});
            }
            _currentRoundDuration = std::chrono::duration<float>(0);
            auto sender = _eventReactor.sender();
            sender.post(
                events::EndRoundEvent(_playerEntityId)
            );
        }
    }


    dto::TextureDTO GameModel::loadTextureFromResource(uint64_t id, const std::string &path, bool repeat) {
        //TODO: DEBUG fgv, később törölni.
        QImage image(path.c_str());
        image = image.convertToFormat(QImage::Format_RGBA8888);
        image = image.flipped();

        dto::TextureDTO result;
        result.id = id;
        result.width = image.width();
        result.height = image.height();
        result.format = dto::TextureFormat::RGBA;
        result.repeat = repeat;

        const size_t rowBytes = static_cast<size_t>(result.width) * 4;
        result.data.resize(rowBytes * static_cast<size_t>(result.height));

        for (int y = 0; y < result.height; ++y) {
            std::memcpy(
                result.data.data() + y * rowBytes,
                image.constScanLine(y),
                rowBytes
            );
        }

        return result;
    }
}
