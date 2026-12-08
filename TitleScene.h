#pragma once
#include "KamataEngine.h"
#include "WorldTransformFunction.h"
#include "Fade.h"
#include "Skydome.h"
class TitleScene {
public:
	enum class MenuIndex {
		kStart,    // ゲームを始める
		kTutorial, // チュートリアル
		kCount
	};

	enum class Phase {
		kFadein,   // フェードイン
		kMain,     // メイン部
		kTutorial, // 操作説明表示中
		kFadeOut,  // フェードアウト
	};

	~TitleScene();

	// フェーズ切り替え
	void ChangePhase();

	void Initialize();
	void Update();
	void Draw();

	// デスフラグのヘッダー
	bool IsFinshed() const { return finished_; }

	// MenuIndex GetSelectIndex() const { return selectIndex_; }
	bool IsSelected() const { return isSelected_; }
	void ResetSelected() { isSelected_ = false; }

private:
	Fade* fade_ = nullptr;

	uint32_t textureHandleTitle_ = 0;
	KamataEngine::Sprite* spriteTitle_ = nullptr;
	uint32_t textureHandleStart_ = 0;
	KamataEngine::Sprite* spriteStart_ = nullptr;


	Phase phase_ = Phase::kFadein;
	WorldTransformFunction worldTransformF_;

	KamataEngine::Camera camera_;

	// 天球
	Skydome* skydome_ = nullptr;
	KamataEngine::Model* modelSkydome_ = nullptr;

	// 終了フラグ
	bool finished_ = false;

	bool isSelected_ = false;

	// 音声のデータ自体のハンドル
	uint32_t bgmDataHandle_ = 0;
	// 再生中トラックのハンドル
	uint32_t bgmVoiceHandle_ = 0;
};
