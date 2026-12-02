#include "Enemy.h"

using namespace KamataEngine;

bool Enemy::CanDetectPlayer(const KamataEngine::Vector3& enemyPos, const KamataEngine::Vector3& playerPos, float detectRange) {
	Vector2 diff{playerPos.x - enemyPos.x, playerPos.z - enemyPos.z};
	// ベクトルの長さを求めて比較
	float distance = Vector2F_.Length(diff);
	return distance <= detectRange;
}

Vector3 Enemy::GenerateSpawnPosition(const KamataEngine::Vector3& playerPos, std::mt19937& randomEngine) {

	constexpr float pi = 3.1415926535f;
	constexpr float minRadius = 10.0f;
	constexpr float maxRadius = 20.0f;

	std::uniform_real_distribution<float> angleDist(0.0f, 2.0f * pi);
	std::uniform_real_distribution<float> radiusDist(minRadius, maxRadius);

	float angle = angleDist(randomEngine);
	float radius = radiusDist(randomEngine);

	return Vector3{
	    playerPos.x + std::cos(angle) * radius,
	    playerPos.y,
	    playerPos.z + std::sin(angle) * radius,
	};
}

std::optional<KamataEngine::Vector3> Enemy::FindSpawnPosition(const KamataEngine::Vector3& playerPos, const KamataEngine::Matrix4x4& viewProjection, std::mt19937& randomEngine) {
	constexpr float pi = 3.1415926535f;
	constexpr float minRadius = 20.0f;
	constexpr float maxRadius = 40.0f;
	constexpr int maxAttempts = 50;

	std::uniform_real_distribution<float> angleDist(0.0f, 2.0f * pi);
	std::uniform_real_distribution<float> radiusDist(minRadius, maxRadius);

	for (int i = 0; i < maxAttempts; i++) {
		float angle = angleDist(randomEngine);
		float radius = radiusDist(randomEngine);

		Vector3 position{
		    playerPos.x + std::cos(angle) * radius,
		    playerPos.y,
		    playerPos.z + std::sin(angle) * radius,
		};

		if (!cameraController_->IsInsideScreen(position, viewProjection)) {
			return position;
		}
	}

	return std::nullopt;
}
