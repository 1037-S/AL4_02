#pragma once
#include "AABBFunction.h"
#include "KamataEngine.h"
#include "Matrix4x4Function.h"
#include "Vector3Function.h"
#include "WorldTransformFunction.h"

class Weapon {
public:
	virtual void Initialize(KamataEngine::Model* model, KamataEngine::Camera* camera, const KamataEngine::Vector3& position) {
		(void)model;
		(void)camera;
		(void)position;
	};
	virtual void Update() {};
	virtual void Draw() {};

	virtual bool IsDead() const { return isDead_; }
	virtual void SetDead(bool isDead) { isDead_ = isDead; }
	

	virtual AABBBoxToBox GetAABB() {
		KamataEngine::Vector3 pos = worldTransform_.translation_;
		float halfW = kWidth_ / 2.0f;
		float halfH = kHeight_ / 2.0f;
		float halfD = kDepth_ / 2.0f;

		AABBBoxToBox aabbBoxToBox_;

		aabbBoxToBox_.min = {pos.x - halfW, pos.y - halfH, pos.z - halfD};
		aabbBoxToBox_.max = {pos.x + halfW, pos.y + halfH, pos.z + halfD};

		return aabbBoxToBox_;
	};
	virtual KamataEngine::Vector3 GetWorldPosition() const {
		KamataEngine::Vector3 worldPos;
		worldPos.x = worldTransform_.matWorld_.m[3][0];
		worldPos.y = worldTransform_.matWorld_.m[3][1];
		worldPos.z = worldTransform_.matWorld_.m[3][2];
		return worldPos;
	};

	virtual KamataEngine::Vector3 GetPosition() const { return worldTransform_.translation_; }
	virtual void SetPosition(const KamataEngine::Vector3& pos) { worldTransform_.translation_ = pos; }

protected:
	KamataEngine::Vector3 velocity_ = {0.0f, 0.0f, 0.0f};
	bool isDead_ = false;

	KamataEngine::WorldTransform worldTransform_;
	KamataEngine::Model* model_ = nullptr;
	KamataEngine::Camera* camera_ = nullptr;

	float kWidth_;
	float kHeight_;
	float kDepth_;

	WorldTransformFunction worldTransformF_;

};

