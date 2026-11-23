#pragma once
#include <memory>
#include <string>
#include <variant>

#include "DTO/GeometryDTO.h"
#include "DTO/TextureDTO.h"
#include "Entities/Entity.h"
#include "Entities/Components/Render/RenderComponent.h"
#include <boost/lockfree/queue.hpp>
#include <nlohmann/json_fwd.hpp>
#include "Camera/Camera.h"
#include "DTO/RenderStateDTO.h"
#include "Entities/Components/Animation/PlayerAnimationComponent.h"
#include "Entities/Systems/Collision/CollisionDetector.h"
#include "Entities/Systems/Collision/CollisionHandler.h"
#include "Event/EventReactor.h"
#include "Event/EventTypes.h"
#include "Repositories/HttpRepository.h"


namespace client::networking {
	class NetworkClient;
}

namespace client::model {
	namespace events {
		struct SpawnProjectileEvent;
	}

	constexpr entities::Entity::EntityId backgroundId = 0;
	constexpr entities::Entity::EntityId mapId = 1;
	constexpr entities::Entity::EntityId leftBarrier = 2;
	constexpr entities::Entity::EntityId rightBarrier = 3;


	const std::vector<glm::vec2> leftBarrierPoints = {
		{0.f, 1000.f},
		{0.f, -1000.f}
	};

	const std::vector<glm::vec2> rightBarrierPoints = {
		{0.f, -1000.f},
		{0.f, 1000.f}
	};





	class GameModel {
	public:
		explicit GameModel(networking::NetworkClient& networkClient, uint32_t playerId, const std::string& mapId, float roundDuration, int weaponCount);
		~GameModel() = default;

		event::EventReactor::Sender getEventSender() const;
		void setRenderState(std::shared_ptr<dto::RenderState> renderState);
		std::vector<std::variant<dto::GeometryDTO, dto::TextureDTO>> init();

		camera::Camera& getCamera();

		void start();
		void stop();

	private:
		int _weaponCount;
		bool _gameFinished = false;
		bool _won = false;
		std::string _mapId;
		std::chrono::duration<float> _roundDuration;
		std::chrono::duration<float> _currentRoundDuration;
		bool _onTurn = false;
		event::EventReactor _eventReactor;
		std::vector<decltype(_eventReactor.subscribe<events::ReadyEvent>([](const auto&) {})) > _outgoingSubscriptions;
		uint32_t _playerId;
		networking::NetworkClient& _networkClient;
		std::thread _gameThread;
		std::atomic<bool> _running = true;
		float _width;
		float _height;
		bool _initDone = false;
		std::unique_ptr<camera::Camera> _camera = nullptr;
		std::vector<glm::vec2> _terrainPoints;
		std::unordered_map<entities::Entity::EntityId, std::unique_ptr<entities::Entity>> _entities;
		entities::Entity::EntityId _playerEntityId = entities::Entity::INVALID_ENTITY_ID;
		entities::Entity::EntityId _opponentEntityId = entities::Entity::INVALID_ENTITY_ID;
		uint64_t _nextItemid = 10;
		entities::Entity::EntityId _nextEntityId = 2;
		std::shared_ptr<dto::RenderState> _renderState = nullptr;
		std::unique_ptr<entities::components::RenderableComponentFactory> _renderableFactory = nullptr;
		std::unique_ptr<systems::CollisionHandler> _collisionHandler = nullptr;
		std::vector<std::variant<dto::GeometryDTO, dto::TextureDTO>> _initDtos;

		std::unordered_map<std::string, dto::TextureDTO> _availableTexturesMap;

		uint64_t _texturedSquareGeometryId = std::numeric_limits<uint64_t>::max();
		uint64_t _animatedTexturedGeometryId = std::numeric_limits<uint64_t>::max();
		uint64_t _texturedSplineGeometryId = std::numeric_limits<uint64_t>::max();
		repositories::HttpRepository _httpRepository;



		void preloadAllTexturesAndCommonGeometries();

		void createBackgroundEntity();
		void createTerrainEntity();
		void createBarrierEntity(const glm::vec2& pos, const std::vector<glm::vec2>& points);
		entities::components::PlayerAnimationComponent::PlayerAnimationDefinition createPlayerAnimationDefinition();
		nlohmann::json loadWormConfig();
		nlohmann::json loadWeaponConfig();

		void createWeaponEntity(
			entities::Entity::EntityId id,
			const glm::vec2& position,
			float damage,
			bool melee,
			const std::string& projectileTexture,
			float projectileSpeed,
			float projectileCooldown,
			uint32_t useCount,
			const std::string& texture
		);

		void initEventListeners();

		void spawnProjectile(const events::SpawnProjectileEvent& event);
		event::EventReactor::Subscription _spawnProjectileSubscription;

		void spawnHitField(const events::SpawnHitFieldEvent& event);
		event::EventReactor::Subscription _spawnHitFieldSubscription;

		void destroyEntity(const events::DestroyEntityEvent& event);
		event::EventReactor::Subscription _destroyEntitySubscription;

		void setUpInitialState(const events::InitEvent& event);
		event::EventReactor::Subscription _initialStateSubscription;

		void consolidateOpponentEntitySnapshot(const events::PlayerEntitySnapshotEvent& event);
		event::EventReactor::Subscription _consolidateOpponentEntitySnapshotSubscription;

		void handleTurnStart(const events::StartRoundEvent& event);
		event::EventReactor::Subscription _turnSubscription;

		void handleGameEnd(const events::EndGameEvent& event);
		event::EventReactor::Subscription _gameFinishedSubscription;

		void handleWeaponSpawnEvent(const events::SpawnWeaponEvent& event);
		event::EventReactor::Subscription _spawnWeaponSubscription;

		void handleWeaponPickUp(const events::WeaponPickupEvent& event);
		event::EventReactor::Subscription _weaponPickUpSubscription;

		void updateEntityPositions(float dt);
		void handleCollisions();
		void updateJumpStates(float dt);
		void updateAnimations(float dt);
		void updateWeaponStates(float dt);
		void updateRenderState();
		void emitPlayerEntitySnapshot();
		void handleTurnTime(float dt);

		void run();
		dto::TextureDTO loadTextureFromResource(uint64_t id, const std::string& path, bool repeat);
	};
}
