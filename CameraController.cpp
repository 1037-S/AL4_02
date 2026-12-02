 #include "CameraController.h"
#include "Player.h"
using namespace KamataEngine;

void CameraController::Initialize() {
	camera_.Initialize();
	// x軸周りに調整
	camera_.rotation_ = {std::atan2(targetOffset_.y,-targetOffset_.z), 0.0f, 0.0f};

}

void CameraController::Update() { 
	const WorldTransform& targetWT = target_->GetWorldTransform();
	destination_ = targetOffset_ + targetWT.translation_;
	camera_.translation_ = lerpF_.Lerp(camera_.translation_,destination_,
		kInterpoolationRate);
	camera_.UpdateMatrix();
}

void CameraController::Reset() {
	const WorldTransform& targetWT = target_->GetWorldTransform();
	destination_ = targetOffset_ + targetWT.translation_;
	camera_.translation_ = destination_;
	

}

bool CameraController::IsInsideScreen(const Vector3& position ,const Matrix4x4& viewProjection) {
	
	//Matrix4x4 viewProjection = matrix4x4_.Multiply(camera_.matView, camera_.matProjection);

	float w = position.x * viewProjection.m[0][3] 
		+ position.y * viewProjection.m[1][3]
		+ position.z * viewProjection.m[2][3] 
		+ viewProjection.m[3][3];

	if (w<= 0.000001f) {
		return false;
	}

	Vector3 ndc = worldTransformF_.Transform(position, viewProjection);

	return ndc.x >= -1.0f && ndc.x <= 1.0f 
		&& ndc.y >= -1.0f && ndc.y <= 1.0f
		&& ndc.z >= -1.0f && ndc.z <= 1.0f;
}
