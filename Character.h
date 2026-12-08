#pragma once
#include "AABBFunction.h"
#include "KamataEngine.h"
#include "Matrix4x4Function.h"
#include "Vector3Function.h"
#include "WorldTransformFunction.h"
#include "MapChipField.h"
#include <random>
#include <cmath>

// 角
enum Corner {
	kRightBottom, // 右下
	kLeftBottom,  // 左下
	kRightTop,    // 右上
	kLeftTop,     // 左上

	kNumCorner // 要素数
};

class Character {
public:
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
	virtual AABBFunction GetBoxtoSphere() { return aabbF_; };

	virtual void Initialize(KamataEngine::Model* model, KamataEngine::Camera* camera, const KamataEngine::Vector3& position) {
		(void)model;
		(void)camera;
		(void)position;
	};
	virtual void Update() {};
	virtual void Draw() {};

	// ゲッター
	virtual uint32_t GetMAXHP() const { return MAXHP_; }
	virtual uint32_t GetHP() const { return HP_; }
	virtual uint32_t GetATK() const { return ATK_; }
	virtual uint32_t GetDEF() const { return DEF_; }

	virtual void TakeDamage(uint32_t damage) { (void)damage; };
	virtual bool IsInvincible() const { return invincibleTimer_ > 0; }

	// ワールド座標を取得
	virtual KamataEngine::Vector3 GetWorldPosition() const {
		KamataEngine::Vector3 worldPos;
		worldPos.x = worldTransform_.matWorld_.m[3][0];
		worldPos.y = worldTransform_.matWorld_.m[3][1];
		worldPos.z = worldTransform_.matWorld_.m[3][2];
		return worldPos;
	};

	virtual void AddPosition(const KamataEngine::Vector3& offset) {
		worldTransform_.translation_.x += offset.x;
		worldTransform_.translation_.y += offset.y;
		worldTransform_.translation_.z += offset.z;
		worldTransformF_.WorldTransformUpdate(worldTransform_);
	}

	// マップ衝突
	virtual KamataEngine::Vector3 CornerPosition(const KamataEngine::Vector3& center, Corner corner) {
		KamataEngine::Vector3 offsetTable[kNumCorner] = {
		    {+kWidth_ / 2.0f, -kHeight_ / 2.0f, 0}, // kRightBottom(右下)
		    {-kWidth_ / 2.0f, -kHeight_ / 2.0f, 0}, // kLeftBottom(左下)
		    {+kWidth_ / 2.0f, +kHeight_ / 2.0f, 0}, // kRightTop(右上)
		    {-kWidth_ / 2.0f, +kHeight_ / 2.0f, 0}  // kLeftTop(左上)
		};
		KamataEngine::Vector3 result;

		result.x = center.x + offsetTable[static_cast<uint32_t>(corner)].x;
		result.y = center.y + offsetTable[static_cast<uint32_t>(corner)].y;
		result.z = center.z + offsetTable[static_cast<uint32_t>(corner)].z;

		return result;
	};
	virtual KamataEngine::Vector3 GetPosition() const { return worldTransform_.translation_; }
	virtual void SetPosition(const KamataEngine::Vector3& pos) { worldTransform_.translation_ = pos; }
	virtual void SetMapChipField(MapChipField* mapChipField) { mapChipField_ = mapChipField; }
	virtual const KamataEngine::Vector3& GetVelocity() { return velocity_; }
	virtual bool GetIsDead() const { return isDead_; }
	virtual float GetRadius() const { return radius_; }

protected:
	Matrix4x4Function matrix4x4F_;
	Vector3Function vector3F_;
	WorldTransformFunction worldTransformF_;
	AABBFunction aabbF_;
    MapChipField* mapChipField_ = nullptr;
	KamataEngine::Model* model_;
	KamataEngine::Camera* camera_;
	KamataEngine::WorldTransform worldTransform_;
	float moveSpeed_;
	KamataEngine::Vector3 velocity_ = {0.0f, 0.0f, 0.0f};
	KamataEngine::Vector3 position_ = {0.0f, 0.0f, 0.0f};
	uint32_t MAXHP_;
	uint32_t HP_;
	uint32_t ATK_;
	uint32_t DEF_;
	bool isAttack_ = false;
	float kWidth_;
	float kHeight_;
	float kDepth_;
	float radius_;
	static inline const float kBlank = 0.01f;
	uint32_t kDeathAnimationTimer_;
	uint32_t kDeathAnimationDuration_;
	// デスフラグ
	bool isDead_ = false;
	bool isCollisionDidabled_ = false;

	int invincibleTimer_ = 0;
	static inline const int kInvincibleDuration = 60;
};

