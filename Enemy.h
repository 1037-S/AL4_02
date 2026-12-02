#pragma once
#include "Character.h"
#include "Vector2Function.h"
#include "CameraController.h"


class Player;

class Enemy : public Character {
public:
	virtual void SetTarget(Player* target) { target_ = target; }
	//virtual bool IsPlayerInSight() const;
	virtual bool CanDetectPlayer(const KamataEngine::Vector3& enemyPos, const KamataEngine::Vector3& playerPos, float detectRange) ;
	
	virtual KamataEngine::Vector3 GenerateSpawnPosition(const KamataEngine::Vector3& playerPos, std::mt19937& randomEngine);

	virtual std::optional<KamataEngine::Vector3> FindSpawnPosition(
		const KamataEngine::Vector3& playerPos,
		const KamataEngine::Matrix4x4& viewProjection,
		std::mt19937& randomEngine);

	virtual void SetCameraController( CameraController* cameraController) { cameraController_ = cameraController; }
	virtual KamataEngine::Vector3 GetPosition() { return worldTransform_.translation_; }

protected:
	 CameraController* cameraController_ = nullptr;
	Player* target_ = nullptr;
	Vector2Function Vector2F_;


};
