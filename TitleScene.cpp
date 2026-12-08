#include "TitleScene.h"
using namespace KamataEngine;

TitleScene::~TitleScene() {}

void TitleScene::ChangePhase() {
	Input* input = Input::GetInstance();
	switch (phase_) {
	case TitleScene::Phase::kFadein:
	fade_->Update();
	if (fade_->IsFinshed()) {
		phase_ = Phase::kMain;
	}
	break;
case TitleScene::Phase::kMain:
	
	if (input->TriggerKey(DIK_SPACE) || input->TriggerKey(DIK_RETURN)) {
		isSelected_ = true; // 決定フラグを立てる
		fade_->Start(Fade::Status::FadeOut, 1.0f);
		phase_ = Phase::kFadeOut;
	}
	break;

case TitleScene::Phase::kFadeOut:
	fade_->Update();
	if (fade_->IsFinshed()) {
		finished_ = true;
	}
	break;
}
}

void TitleScene::Initialize() {

	fade_ = new Fade();
	fade_->Initialize();

	fade_->Start(Fade::Status::FadeIn, 2.0f);

	camera_.farZ = 1000.0f;
	camera_.Initialize();

	textureHandleTitle_ = TextureManager::Load("UI/Shoot_Survival.png");
	textureHandleStart_ = TextureManager::Load("UI/Push_Space.png");
	modelSkydome_ = Model::CreateFromOBJ("skyDome", true);
	skydome_ = new Skydome();
	skydome_->Initialize(modelSkydome_, &camera_);

	spriteTitle_ = Sprite::Create(textureHandleTitle_, {640.0f, 200.0f}, {1.0f, 1.0f, 1.0f, 1.0f}, {0.5f, 0.5f});

	spriteStart_ = Sprite::Create(textureHandleStart_, {640.0f, 450.0f}, {1.0f, 1.0f, 1.0f, 1.0f}, {0.5f, 0.5f});

}

void TitleScene::Update() {
	ChangePhase();


	// camera_.TransferMatrix();
	camera_.UpdateMatrix();
}

void TitleScene::Draw() {
	Model::PreDraw();
	
	if (skydome_) {
		skydome_->Draw();
	}

	Model::PostDraw();

	Sprite::PreDraw();

	if (spriteTitle_) {
		spriteTitle_->Draw();
	}

	if (spriteStart_) {
		spriteStart_->Draw();
	}
	Sprite::PostDraw();
	if (fade_) {
		fade_->Draw();
	}
}
