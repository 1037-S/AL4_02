#pragma once
#include "Weapon.h"

class Bullet : public Weapon {
public:

	//void Initialize(KamataEngine::Model* model, KamataEngine::Camera* camera, const KamataEngine::Vector3& position) override;
	void Initialize(KamataEngine::Model* model, KamataEngine::Camera* camera, const KamataEngine::Vector3& position, float angleY);
	void Update() override;
	void Draw() override;
private:
	static inline const float kBulletSpeed_ = 0.6f;

		uint32_t lifeTimer_ = 120;
};
