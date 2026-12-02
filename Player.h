#pragma once
#include "KamataEngine.h"
#include "Matrix4x4Function.h"
#include "Vector3Function.h"
#include "WorldTransformFunction.h"
#include "AABBFunction.h"
#include "Character.h"
#include <numbers>
#include <algorithm>


// 前方宣言
class MapChipField;

// マップとの当たり判定情報
struct CollisionMapInfo {
	bool landingFlag = false;       // 着地フラグ
	//bool cellCollisionFlag = false; // 天井衝突フラグ
	bool widthWallHit = false;      // 横壁衝突フラグ
	bool heightWallHit = false;     // 縦壁衝突フラグ
	KamataEngine::Vector3 moveAmo;  // 移動量
};

class Player : public Character {
public:
	// 移動入力
	void PlayerMoveInput();		

	// マップ衝突
	//KamataEngine::Vector3 CornerPosition(const KamataEngine::Vector3& center, Corner corner);

	// ワールド座標を取得
	
	KamataEngine::WorldTransform& GetWorldTransform() { return worldTransform_; }
	const KamataEngine::Vector3& GetVelocity() { return velocity_; }
	void Initialize(KamataEngine::Model* model, KamataEngine::Camera* camera, const KamataEngine::Vector3& position)override;
	void Update()override;
	// 描画
	void Draw()override;

private:
	static inline const float kMoveSpeed_ = 0.3f;
	// 天井と床
	static inline const float kAttenuationLanding_ = 0.1f;

		// キャラクターの当たり判定のサイズ
	static inline const float kWidth = 0.8f;
	static inline const float kHeight = 0.8f;

	static inline const float kBlank = 0.01f;

	std::random_device seedGen_;
	std::mt19937 randomEngine_{seedGen_()};

	std::uniform_real_distribution<float> dist_{10.0f, 20.0f};
	float radius_ = dist_(randomEngine_);
};
