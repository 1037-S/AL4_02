#define NOMINMAX
#include "Player.h"
#include "MapChipField.h"
#include <array>
#include <cmath>
#include <DirectXMath.h>

using namespace KamataEngine;

Player::~Player() {
	for (Bullet* bullet : bullets_) {
		delete bullet;
	}
	bullets_.clear();
}

void Player::PlayerMoveInput() {
	Vector3 move = {0.0f, 0.0f, 0.0f};
	Input* input = Input::GetInstance();
	if (input->PushKey(DIK_W) || input->PushKey(DIK_UP)) {
		move.z += 1.0f; // 奥へ
	}
	if (input->PushKey(DIK_S) || input->PushKey(DIK_DOWN)) {
		move.z -= 1.0f; // 手前へ
	}
	if (input->PushKey(DIK_A) || input->PushKey(DIK_LEFT)) {
		move.x -= 1.0f; // 左へ
	}
	if (input->PushKey(DIK_D) || input->PushKey(DIK_RIGHT)) {
		move.x += 1.0f; // 右へ
	}

	// 入力がある場合のみ計算する
	float length = std::sqrt(move.x * move.x + move.z * move.z);
	if (length > 0.0f) {

		move.x /= length;
		move.z /= length;

		
		velocity_.x = move.x * moveSpeed_;
		velocity_.z = move.z * moveSpeed_;

		
		//worldTransform_.rotation_.y = std::atan2(move.x, move.z);
	} else {
		// 入力がない場合は停止
		velocity_ = {0.0f, 0.0f, 0.0f};
	}
}

void Player::RotateToMouse() {
	if (!camera_) {
		return;
	}

	// マウスのスクリーン座標を取得
	Vector2 mousePos = Input::GetInstance()->GetMousePosition();
	const float kWindowWidth = 1280.0f;
	const float kWindowHeight = 720.0f;

	// スクリーン座標を正規化デバイス座標
	float ndcX = (mousePos.x / kWindowWidth) * 2.0f - 1.0f;
	float ndcY = 1.0f - (mousePos.y / kWindowHeight) * 2.0f; // Y軸は上下反転

	// カメラのビュー・プロジェクション行列の逆行列を作成
	DirectX::XMMATRIX matView = DirectX::XMLoadFloat4x4(reinterpret_cast<const DirectX::XMFLOAT4X4*>(&camera_->matView));
	DirectX::XMMATRIX matProj = DirectX::XMLoadFloat4x4(reinterpret_cast<const DirectX::XMFLOAT4X4*>(&camera_->matProjection));
	DirectX::XMMATRIX matInvVP = DirectX::XMMatrixInverse(nullptr, DirectX::XMMatrixMultiply(matView, matProj));

	// ニアクリップ面(z=0)とファークリップ面(z=1)の2点をワールド座標へ逆変換
	DirectX::XMVECTOR nearPoint = DirectX::XMVector3TransformCoord(DirectX::XMVectorSet(ndcX, ndcY, 0.0f, 1.0f), matInvVP);
	DirectX::XMVECTOR farPoint = DirectX::XMVector3TransformCoord(DirectX::XMVectorSet(ndcX, ndcY, 1.0f, 1.0f), matInvVP);

	// レイ（光線）がプレイヤーのY座標（地面の高さ）と交差する点を計算
	DirectX::XMVECTOR rayDir = DirectX::XMVectorSubtract(farPoint, nearPoint);
	float nearY = DirectX::XMVectorGetY(nearPoint);
	float dirY = DirectX::XMVectorGetY(rayDir);

	// ゼロ除算防止
	if (std::abs(dirY) > 0.0001f) {
		float targetY = worldTransform_.translation_.y;
		float t = (targetY - nearY) / dirY;

		// カメラより前方に交点がある場合のみ向きを更新
		if (t > 0.0f) {
			float hitX = nearY + DirectX::XMVectorGetX(rayDir) * t;
		
			hitX = DirectX::XMVectorGetX(nearPoint) + DirectX::XMVectorGetX(rayDir) * t;
			float hitZ = DirectX::XMVectorGetZ(nearPoint) + DirectX::XMVectorGetZ(rayDir) * t;

			//  プレイヤー座標からマウス交点へのベクトルでY軸回転を計算
			float diffX = hitX - worldTransform_.translation_.x;
			float diffZ = hitZ - worldTransform_.translation_.z;

			if (std::abs(diffX) > 0.001f || std::abs(diffZ) > 0.001f) {
				worldTransform_.rotation_.y = std::atan2(diffX, diffZ);
			}
		}
	}
}

void Player::Initialize(KamataEngine::Model* model, KamataEngine::Camera* camera, const KamataEngine::Vector3& position) { // NULLポインタチェック
#ifdef _DEBUG
	assert(model);
	assert(camera);
#endif // _DEBUG
	model_ = model;
	// playerModelAttack_ = modelAttack;
	camera_ = camera;
	// ワールド変換の初期化
	worldTransformF_.WorldTransformInitialize(worldTransform_);
	worldTransform_.Initialize();
	worldTransform_.translation_ = position;

	moveSpeed_ = kMoveSpeed_;
	kWidth_ = kWidth;
	kHeight_ = kHeight;
	kDepth_ = kDepth;
	MAXHP_ = 100;
	HP_ = MAXHP_;
	ATK_ = 20;
	DEF_ = 0;
}

void Player::ShootPlayerBullet() {
	if (!bulletModel_) {
		return;
	}

	// プレイヤーの向き（Y軸回転）と発射位置を取得
	float angleY = worldTransform_.rotation_.y;
	Vector3 spawnPos = worldTransform_.translation_;

	// プレイヤーの少し正面から発射する（+Z基準）
	spawnPos.x += std::sin(angleY) * 0.5f;
	spawnPos.z += std::cos(angleY) * 0.5f;

	// 弾を生成・初期化してリストに追加
	Bullet* newBullet = new Bullet();
	newBullet->Initialize(bulletModel_, camera_, spawnPos, angleY);
	bullets_.push_back(newBullet);
}

void Player::Update() {
	Input* input = Input::GetInstance();

	if (invincibleTimer_ > 0) {
		invincibleTimer_--;
	}
	PlayerMoveInput();

	worldTransform_.translation_.x += velocity_.x;
	CheckMapCollisionX();
	worldTransform_.translation_.y += velocity_.y;
	worldTransform_.translation_.z += velocity_.z;
	CheckMapCollisionZ();

	RotateToMouse();

	worldTransformF_.WorldTransformUpdate(worldTransform_);

	if (shootCooldown_ > 0) {
		shootCooldown_--;
	}
	if (input->PushKey(DIK_SPACE) || input->IsPressMouse(0) && shootCooldown_ == 0) {
		ShootPlayerBullet();
		shootCooldown_ = kShootInterval;
	}

	for (auto it = bullets_.begin(); it != bullets_.end();) {
		(*it)->Update();
		if ((*it)->IsDead()) {
			delete *it;
			it = bullets_.erase(it);
		} else {
			++it;
		}
	}
}

void Player::TakeDamage(uint32_t damage) {
	if (IsInvincible() || isDead_) {
		return;
	}

	uint32_t actualDamage = (damage > DEF_) ? (damage - DEF_) : 1;

	if (HP_ > actualDamage) {
		HP_ -= actualDamage;
	} else {
		HP_ = 0;
		isDead_ = true;
	}

	// 無敵時間をセット
	invincibleTimer_ = kInvincibleDuration;
}

void Player::Draw() {
	model_->Draw(worldTransform_, *camera_);
	
	for (Bullet* bullet : bullets_) {
		bullet->Draw();
	}

	if (invincibleTimer_ > 0 && (invincibleTimer_ / 2) % 2 == 0) {
		return;
	}

}

void Player::CheckMapCollisionX() {
	if (!mapChipField_) {
		return;
	}

	float halfW = kWidth / 2.0f;
	float halfD = kHeight / 2.0f;
	Vector3 pos = worldTransform_.translation_;

	// プレイヤーの四隅
	std::array<Vector3, 4> corners = {
	    Vector3{pos.x - halfW, 0.0f, pos.z + halfD}, // 左奥
	    Vector3{pos.x + halfW, 0.0f, pos.z + halfD}, // 右奥
	    Vector3{pos.x - halfW, 0.0f, pos.z - halfD}, // 左手前
	    Vector3{pos.x + halfW, 0.0f, pos.z - halfD}  // 右手前
	};

	for (const auto& corner : corners) {
		IndexSet indexSet = mapChipField_->GetMapchipIndexSetByPosition(corner);
		MapchipType type = mapChipField_->GetMapchipTypeByIndex(indexSet.xIndex, indexSet.zIndex);

		if (type == MapchipType::kBlock) {
			MapChipField::Rect rect = mapChipField_->GetRectByIndex(indexSet.xIndex, indexSet.zIndex);

			// 右へ移動中にブロック左端に接触
			if (velocity_.x > 0.0f) {
				worldTransform_.translation_.x = rect.left - halfW - kBlank;
				velocity_.x = 0.0f;
			}
			// 左へ移動中にブロック右端に接触
			else if (velocity_.x < 0.0f) {
				worldTransform_.translation_.x = rect.right + halfW + kBlank;
				velocity_.x = 0.0f;
			}
			break;
		}
	}
}

void Player::CheckMapCollisionZ() {
	if (!mapChipField_) {
		return;
	}

	float halfW = kWidth / 2.0f;
	float halfD = kHeight / 2.0f;
	Vector3 pos = worldTransform_.translation_;

	// プレイヤーの四隅（XZ平面）
	std::array<Vector3, 4> corners = {
	    Vector3{pos.x - halfW, 0.0f, pos.z + halfD}, // 左奥
	    Vector3{pos.x + halfW, 0.0f, pos.z + halfD}, // 右奥
	    Vector3{pos.x - halfW, 0.0f, pos.z - halfD}, // 左手前
	    Vector3{pos.x + halfW, 0.0f, pos.z - halfD}  // 右手前
	};

	for (const auto& corner : corners) {
		IndexSet indexSet = mapChipField_->GetMapchipIndexSetByPosition(corner);
		MapchipType type = mapChipField_->GetMapchipTypeByIndex(indexSet.xIndex, indexSet.zIndex);

		if (type == MapchipType::kBlock) {
			MapChipField::Rect rect = mapChipField_->GetRectByIndex(indexSet.xIndex, indexSet.zIndex);

			// 奥（+Z）へ移動中にブロック手前（back）に接触
			if (velocity_.z > 0.0f) {
				worldTransform_.translation_.z = rect.back - halfD - kBlank;
				velocity_.z = 0.0f;
			}
			// 手前（-Z）へ移動中にブロック奥（front）に接触
			else if (velocity_.z < 0.0f) {
				worldTransform_.translation_.z = rect.front + halfD + kBlank;
				velocity_.z = 0.0f;
			}
			break;
		}
	}
}
