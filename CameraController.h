#pragma once
#include "KamataEngine.h"
#include "LerpFunction.h"
#include "Matrix4x4Function.h"
#include "WorldTransformFunction.h"
#include <numbers>

class Player;

class CameraController {
public:
	void Initialize();
	void Update();
	void Reset();

	void SetTarget(Player* target) { target_ = target; }
	bool IsInsideScreen(
		const KamataEngine::Vector3& position,
		const KamataEngine::Matrix4x4& viewProjection
	);

	const KamataEngine::Camera& GetCamera() const { return camera_; }
	KamataEngine::Camera* GetCameraPtr() { return &camera_; }

private:
	Matrix4x4Function matrix4x4_;
	WorldTransformFunction worldTransformF_;
	LerpFunction lerpF_;
	KamataEngine::Camera camera_ ;
	Player* target_ = nullptr;
	KamataEngine::Vector3 targetOffset_ = {0.0f, 20.0f, -15.0f};
	KamataEngine::Vector3 destination_{};
	static inline const float kInterpoolationRate = 0.1f;

};
