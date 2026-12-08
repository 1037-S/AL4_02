#pragma once
#include "KamataEngine.h"
#include "Fade.h"
#include "Matrix4x4Function.h"
#include "Vector3Function.h"
#include "WorldTransformFunction.h"
#include "AABBFunction.h"
#include "Player.h"
#include "NormalEnemy.h"
#include "Skydome.h"
#include "CameraController.h"
#include "Skydome.h"
#include <vector>
#include <random>
#include <algorithm>
#include <cmath>


class MapChipField;

class GameScene {
public:
	enum class Phase {
		kFadeIn,  // フェードイン
		kPlay,    // ゲームプレイ
		//kDeash,    // デス
		kClear,    // ゲームクリア
		kGameOver, // ゲームオーバー
		kFadeOut, // フェードアウト
	};
	~GameScene();

	// 通常敵同士の衝突判定
	void NormalEnemyCollisions();

	// プレイヤーと通常敵の衝突判定
	void PlayerEnemyCollisions();


	// プレイヤーの弾と通常敵の衝突判定
	void BulletEnemyCollisions();

	// プレイヤーの弾とブロックの衝突判定
	void BulletBlockCollisions();

	// すべての当たり判定
	void CheckAllCollitions();

	// 表示ブロック
	void GenerateFieldObjects();

	void ClearPhase();    
	void GameOverPhase(); 

	void DeashPhase();
	// プレイフェーズの処理
	void PlayPhase();

	void ChangePhase();



	// 初期化
	void Initialize();

	// 更新
	void Update();

	// 描画
	void Draw();

	bool IsFinshed() const { return finished_; }
	bool GetReturnToTitleRequest() const { return returnToTitleRequest_; }


private:
	Fade* fade_ = nullptr;
	Phase phase_;

	// 数学関数
	Matrix4x4Function matrix4x4_;
	Vector3Function vector3_;
	WorldTransformFunction worldTransformF_;
	AABBFunction aabb_;

	MapChipField* mapChipField_;

	
	// ワールドトランスフォーム
	KamataEngine::WorldTransform worldTransform_;
	KamataEngine::Camera camera_;

	// 自キャラ
	Player* player_ = nullptr;
	KamataEngine::Vector3 playerInitialPosition_;
	KamataEngine::Model* playerModel_ = nullptr;
	Skydome* skydome_ = nullptr;
	KamataEngine::Model* skydomeModel_ = nullptr;

	uint32_t hpBarTextureHandle_ = 0;
	KamataEngine::Sprite* hpBarBgSprite_ = nullptr; // 背景
	KamataEngine::Sprite* hpBarSprite_ = nullptr;   // 現在HP

	static inline const KamataEngine::Vector2 kHpBarPos = {30.0f, 30.0f};
	static inline const KamataEngine::Vector2 kHpBarSize = {200.0f, 20.0f};

	// 弾
	KamataEngine::Model* bulletModel_ = nullptr;

	// 敵キャラ
	NormalEnemy* enemy_ = nullptr;
	std::vector<NormalEnemy*> enemies_;
	KamataEngine::Model* enemyModel_ = nullptr;

	// カメラコントローラー
	CameraController* cameraController_ = nullptr;

	// ブロック用
	std::vector<std::vector<KamataEngine::WorldTransform*>> worldTransformBlocks_;

	// フィールド（床）用
	KamataEngine::Model* fieldModel_ = nullptr;
	KamataEngine::WorldTransform worldTransformField_;

	KamataEngine::Model* blockModel_ = nullptr;

		// テクスチャハンドル
	uint32_t textureHandle_ = 0;

	std::mt19937 randomEngine_;
	int spawnTimer_ = 0;
	static inline const int kSpawnInterval = 60; 


	uint32_t defeatedEnemyCount_ = 0;
	static inline const int kClearDefeatCount = 50;

	// クリア・ゲームオーバー表示用スプライト
	uint32_t clearTextureHandle_ = 0;
	KamataEngine::Sprite* clearSprite_ = nullptr;

	uint32_t gameOverTextureHandle_ = 0;
	KamataEngine::Sprite* gameOverSprite_ = nullptr;

	// ポーズ画面
	bool isPaused_ = false;
	//PauseScene* pauseScene_ = nullptr;
	bool returnToTitleRequest_ = false;
	bool finished_ = false;
};
