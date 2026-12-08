#include "Bullet.h"
#include <cmath>

//void Bullet::Initialize(KamataEngine::Model* model, KamataEngine::Camera* camera, const KamataEngine::Vector3& position) {}

void Bullet::Initialize(KamataEngine::Model* model, KamataEngine::Camera* camera, const KamataEngine::Vector3& position, float angleY) {

#ifdef _DEBUG
	assert(model);
	assert(camera);
#endif
	model_ = model;
	camera_ = camera;

	worldTransformF_.WorldTransformInitialize(worldTransform_);
	worldTransform_.Initialize();
	worldTransform_.translation_ = position;

	worldTransform_.rotation_.y = angleY;

	float dirX = std::sin(angleY);
	float dirZ = std::cos(angleY);

	velocity_ = {dirX * kBulletSpeed_, 0.0f, dirZ * kBulletSpeed_};

	kWidth_ = 0.4f;
	kHeight_ = 0.4f;
	kDepth_ = 0.4f;
}

void Bullet::Update() {
	if (isDead_) {
		return;
	}

	// 座標に速度を加算
	worldTransform_.translation_.x += velocity_.x;
	worldTransform_.translation_.y += velocity_.y;
	worldTransform_.translation_.z += velocity_.z;

	lifeTimer_--;
	if (lifeTimer_ <= 0) {
		isDead_ = true;
	}

	worldTransformF_.WorldTransformUpdate(worldTransform_);
}

void Bullet::Draw() {
	if (!isDead_ && model_ && camera_) {
		model_->Draw(worldTransform_, *camera_);
	}
}
