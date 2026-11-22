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
		explicit GameModel(networking::NetworkClient& networkClient, uint32_t playerId);
		~GameModel() = default;

		event::EventReactor::Sender getEventSender() const;
		void setRenderState(std::shared_ptr<dto::RenderState> renderState);
		std::vector<std::variant<dto::GeometryDTO, dto::TextureDTO>> init();

		camera::Camera& getCamera();

		void start();
		void stop();

	private:
		// GameModel.h (private szekció):
		std::vector<decltype(_eventReactor.subscribe<events::ReadyEvent>([](const auto&) {})) > _outgoingSubscriptions;
		bool _isProcessingNetworkEvent = false;


		uint32_t _playerId;
		networking::NetworkClient& _networkClient;
		std::thread _gameThread;
		std::atomic<bool> _running = true;
		float _width;
		float _height;
		bool _initDone = false;
		std::unique_ptr<camera::Camera> _camera = nullptr;
		std::vector<glm::vec2> _terrainPoints;
		event::EventReactor _eventReactor;
		std::map<entities::Entity::EntityId, std::unique_ptr<entities::Entity>> _entities;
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


		void preloadAllTexturesAndCommonGeometries();

		void createBackgroundEntity();
		void createTerrainEntity();
		void createBarrierEntity(const glm::vec2& pos, const std::vector<glm::vec2>& points);
		// void createPlayerEntity(bool opponent);
		entities::components::PlayerAnimationComponent::PlayerAnimationDefinition createPlayerAnimationDefinition();
		nlohmann::json loadWormConfig();

		void createWeaponEntity(
			float damage,
			bool melee,
			const std::string& projectileTexture,
			float projectileSpeed,
			float projectileCooldown,
			uint32_t useCount,
			const std::string& texture,
			entities::Entity& owner,
			bool opponent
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

		void updateEntityPositions(float dt);
		void handleCollisions();
		void updateJumpStates(float dt);
		void updateAnimations(float dt);
		void updateWeaponStates(float dt);
		void updateRenderState();
		void run();
		dto::TextureDTO loadTextureFromResource(uint64_t id, const std::string& path, bool repeat);
	};
}
