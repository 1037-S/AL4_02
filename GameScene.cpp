#define NOMINMAX

#include "GameScene.h"
#include "MapChipField.h"

using namespace KamataEngine;

GameScene::~GameScene() {
	delete fieldModel_;
	delete skydome_;
	delete skydomeModel_;
	delete fade_;
	delete bulletModel_;
	delete player_;
	delete blockModel_;
	delete hpBarBgSprite_;
	delete hpBarSprite_;
	for (NormalEnemy* enemy : enemies_) {
		delete enemy;
	}
	delete enemyModel_;
	delete playerModel_;
	delete cameraController_;
	// マップチップフィールド
	delete mapChipField_;
}

void GameScene::NormalEnemyCollisions() {
	if (enemies_.size() < 2) {
		return;
	}
	for (size_t i = 0; i < enemies_.size(); ++i) {
		NormalEnemy* enemyA = enemies_[i];
		if (!enemyA || enemyA->GetIsDead())
			continue;

		for (size_t j = i + 1; j < enemies_.size(); ++j) {
			NormalEnemy* enemyB = enemies_[j];
			if (!enemyB || enemyB->GetIsDead())
				continue;

			// それぞれの最新AABBを取得
			AABBBoxToBox aabbA = enemyA->GetAABB();
			AABBBoxToBox aabbB = enemyB->GetAABB();

			// AABB同士の交差判定
			bool isHit =
			    (aabbA.min.x <= aabbB.max.x && aabbA.max.x >= aabbB.min.x) && (aabbA.min.y <= aabbB.max.y && aabbA.max.y >= aabbB.min.y) && (aabbA.min.z <= aabbB.max.z && aabbA.max.z >= aabbB.min.z);

			if (!isHit) {
				continue;
			}

			// めり込み量
			float overlapX = std::min(aabbA.max.x, aabbB.max.x) - std::max(aabbA.min.x, aabbB.min.x);
			float overlapZ = std::min(aabbA.max.z, aabbB.max.z) - std::max(aabbA.min.z, aabbB.min.z);

			KamataEngine::Vector3 posA = enemyA->GetPosition();
			KamataEngine::Vector3 posB = enemyB->GetPosition();

			if (overlapX < overlapZ) {
				float pushX = overlapX * 0.5f;
				if (posA.x < posB.x) {
					// Aが左、Bが右にいる場合
					enemyA->AddPosition({-pushX, 0.0f, 0.0f});
					enemyB->AddPosition({+pushX, 0.0f, 0.0f});
				} else {
					// Aが右、Bが左にいる場合
					enemyA->AddPosition({+pushX, 0.0f, 0.0f});
					enemyB->AddPosition({-pushX, 0.0f, 0.0f});
				}
			} else {
				float pushZ = overlapZ * 0.5f;
				if (posA.z < posB.z) {
					// Aが手前、Bが奥にいる場合
					enemyA->AddPosition({0.0f, 0.0f, -pushZ});
					enemyB->AddPosition({0.0f, 0.0f, +pushZ});
				} else {
					// Aが奥、Bが手前にいる場合
					enemyA->AddPosition({0.0f, 0.0f, +pushZ});
					enemyB->AddPosition({0.0f, 0.0f, -pushZ});
				}
			}
		}
	}
}

void GameScene::PlayerEnemyCollisions() {
	if (!player_ || player_->GetIsDead() || player_->IsInvincible()) {
		return;
	}

	AABBBoxToBox playerAABB = player_->GetAABB();

	for (NormalEnemy* enemy : enemies_) {
		if (!enemy || enemy->GetIsDead()) {
			continue;
		}

		AABBBoxToBox enemyAABB = enemy->GetAABB();

		// AABB同士の交差判定
		bool isHit = (playerAABB.min.x <= enemyAABB.max.x && playerAABB.max.x >= enemyAABB.min.x) && (playerAABB.min.y <= enemyAABB.max.y && playerAABB.max.y >= enemyAABB.min.y) &&
		             (playerAABB.min.z <= enemyAABB.max.z && playerAABB.max.z >= enemyAABB.min.z);

		if (isHit) {

			player_->TakeDamage(enemy->GetATK());
			break; // 1フレームに複数の敵から同時ダメージを受けないように抜ける
		}
	}
}

void GameScene::BulletEnemyCollisions() {
	if (!player_) {
		return;
	}

	// プレイヤーが発射中の弾リストを取得
	const std::list<Bullet*>& bullets = player_->GetBullets();

	for (Bullet* bullet : bullets) {
		if (!bullet || bullet->IsDead()) {
			continue;
		}

		AABBBoxToBox bulletAABB = bullet->GetAABB();

		for (NormalEnemy* enemy : enemies_) {
			if (!enemy || enemy->GetIsDead()) {
				continue;
			}

			AABBBoxToBox enemyAABB = enemy->GetAABB();

			// AABB同士の交差判定
			bool isHit = (bulletAABB.min.x <= enemyAABB.max.x && bulletAABB.max.x >= enemyAABB.min.x) && (bulletAABB.min.y <= enemyAABB.max.y && bulletAABB.max.y >= enemyAABB.min.y) &&
			             (bulletAABB.min.z <= enemyAABB.max.z && bulletAABB.max.z >= enemyAABB.min.z);

			if (isHit) {
				// プレイヤーの攻撃力を渡してダメージ計算（TakeDamage内で敵のDEFを引く）
				enemy->TakeDamage(player_->GetATK());

				// 命中した弾を消滅させる（貫通弾にしたい場合はこの行を消す）
				bullet->SetDead(true);
				break; // 1発の弾が同時に複数の敵に当たらないように抜ける
			}
		}
	}
}

void GameScene::BulletBlockCollisions() {
	if (!player_ || !mapChipField_) {
		return;
	}

	// プレイヤーが発射中の弾リストを取得
	const std::list<Bullet*>& bullets = player_->GetBullets();

	for (Bullet* bullet : bullets) {
		if (!bullet || bullet->IsDead()) {
			continue;
		}

		// 弾のAABBを取得して四隅（XZ平面）の座標をチェック
		AABBBoxToBox bulletAABB = bullet->GetAABB();

		std::array<Vector3, 4> corners = {
		    Vector3{bulletAABB.min.x, 0.0f, bulletAABB.max.z}, // 左奥
		    Vector3{bulletAABB.max.x, 0.0f, bulletAABB.max.z}, // 右奥
		    Vector3{bulletAABB.min.x, 0.0f, bulletAABB.min.z}, // 左手前
		    Vector3{bulletAABB.max.x, 0.0f, bulletAABB.min.z}  // 右手前
		};

		for (const auto& corner : corners) {
			IndexSet indexSet = mapChipField_->GetMapchipIndexSetByPosition(corner);
			MapchipType type = mapChipField_->GetMapchipTypeByIndex(indexSet.xIndex, indexSet.zIndex);

			if (type == MapchipType::kBlock) {
				// ブロックに当たったら弾を消滅させる
				bullet->SetDead(true);
				break;
			}
		}
	}
}

void GameScene::CheckAllCollitions() {
	NormalEnemyCollisions();
	PlayerEnemyCollisions();
	BulletEnemyCollisions();
	BulletBlockCollisions();
}

void GameScene::GenerateFieldObjects() {
	// ブロック
	// 要素数
	uint32_t kNumBlockVirtical = mapChipField_->GetNumBlockVirtical();
	uint32_t kNumBlockHorizontal = mapChipField_->GetkNumBlockHorizontal();
	worldTransformBlocks_.resize(kNumBlockVirtical);
	for (uint32_t i = 0; i < kNumBlockVirtical; ++i) {
		// 1列の要素数を設定
		worldTransformBlocks_[i].resize(kNumBlockHorizontal);
	}
	// ブロックの生成
	for (uint32_t i = 0; i < kNumBlockVirtical; ++i) {
		for (uint32_t j = 0; j < kNumBlockHorizontal; ++j) {
			MapchipType mapchipType = mapChipField_->GetMapchipTypeByIndex(j, i);

			switch (mapchipType) {
			case MapchipType::kBlock: {
				// uint8_t subID = mapChipField_->GetMapchipSubIDByIndex(j, i);
				// switch (subID)
				//{
				// case 0:
				//	break;
				// case 1:
				//	break;
				// }

				WorldTransform* worldTransform = new WorldTransform();
				worldTransform->Initialize();
				worldTransformBlocks_[i][j] = worldTransform;

				worldTransformBlocks_[i][j]->translation_ = mapChipField_->GetMapchipPostionByIndex(j, i);
			} break;
			case MapchipType::kPlayer:
#ifdef _DEBUG
				assert(player_ == nullptr && "プレイヤーを二重に配置しようとしています");
#endif // _DEBUG
       // プレイヤーの生成
       // プレイヤーの座標をマップチップ番号で指定

				{
					player_ = new Player();
					playerInitialPosition_ = mapChipField_->GetMapchipPostionByIndex(j, i);
					player_->Initialize(playerModel_, cameraController_->GetCameraPtr(), playerInitialPosition_);
					player_->SetBulletModel(bulletModel_);
					player_->SetMapChipField(mapChipField_);
					// deathParticles_ = new DeathParticles;
					// deathParticles_->Initialize(deathParticleModels_, &camera_, playerInitialPosition_);
				}
				break;

				// case MapchipType::kDoor:
				//{
				//	Door* newDoor = new Door();
				//	Vector3 doorPos = mapChipField_->GetMapchipPostionByIndex(j, i);
				//	uint8_t subID = mapChipField_->GetMapchipSubIDByIndex(j, i); // サブIDを移動先のステージ番号にする

				//	newDoor->Initialize(doorModel_, doorPos, subID);
				//	doors_.push_back(newDoor);
				//	break;
				//}

			case MapchipType::kNormalEnemy: {
				NormalEnemy* newEnemy = new NormalEnemy();
				Vector3 enemyPos = mapChipField_->GetMapchipPostionByIndex(j, i);
				newEnemy->Initialize(enemyModel_, cameraController_->GetCameraPtr(), enemyPos);
				// newEnemy->SetTarget(player_);
				enemies_.push_back(newEnemy);
			} break;

			case MapchipType::kBlank:
			default:
				break;
			}
		}
	}
	for (NormalEnemy* enemy : enemies_) {
		enemy->SetTarget(player_);
		enemy->SetCameraController(cameraController_);
	}
}

void GameScene::ClearPhase() {Input* input = Input::GetInstance();
	if (input->TriggerKey(DIK_SPACE) || input->TriggerKey(DIK_RETURN)) {
		fade_->Start(Fade::Status::FadeOut, 1.0f);
		phase_ = Phase::kFadeOut;
	}
}

void GameScene::GameOverPhase() {
	Input* input = Input::GetInstance();
	if (input->TriggerKey(DIK_SPACE) || input->TriggerKey(DIK_RETURN)) {
		fade_->Start(Fade::Status::FadeOut, 1.0f);
		phase_ = Phase::kFadeOut;
	}
}

void GameScene::DeashPhase() {
	fade_->Start(Fade::Status::FadeOut, 1.0f);
	phase_ = Phase::kFadeOut;
}

void GameScene::PlayPhase() {
	if (player_ && player_->GetIsDead()) {
		phase_ = Phase::kGameOver;
		return;
	}

	// 敵を一定数倒したらクリアへ
	if (defeatedEnemyCount_ >= kClearDefeatCount) {
		phase_ = Phase::kClear;
		return;
	}
}

void GameScene::ChangePhase() {
	switch (phase_) {
	case GameScene::Phase::kFadeIn:
		fade_->Update();
		if (fade_->IsFinshed()) {
			phase_ = Phase::kPlay;
		}
		break;
	case GameScene::Phase::kPlay:
		PlayPhase();
		break;
	case GameScene::Phase::kClear:
		ClearPhase();
		break;
	case GameScene::Phase::kGameOver:
		GameOverPhase();
		break;
	case GameScene::Phase::kFadeOut:
		fade_->Update();
		if (fade_->IsFinshed()) {
			finished_ = true; // シーン終了
		}
		break;
	}
}

void GameScene::Initialize() {

	phase_ = Phase::kFadeIn;

	fade_ = new Fade;
	fade_->Initialize();
	fade_->Start(Fade::Status::FadeIn, 1.0f);

	// カメラの生成と初期化
	cameraController_ = new CameraController();
	cameraController_->Initialize();

	// ファイル名を指定してテクスチャを読み込む(3Dモデル)
	blockModel_ = Model::CreateFromOBJ("block", true);
	worldTransform_.Initialize();
	worldTransform_.translation_ = {0.0f, -1.0f, 5.0f};

	// マップチップフィールドの生成
	mapChipField_ = new MapChipField;
	mapChipField_->LoadMapChipCsv("Resources/MapChip/MapChipBlock.csv");

	// プレイヤーの生成と初期化
	playerModel_ = Model::CreateFromOBJ("player", true);
	bulletModel_ = Model::CreateFromOBJ("bullet", true);

	// player_ = new Player();
	// player_->Initialize(playerModel_, cameraController_->GetCameraPtr(), playerInitialPosition_);

	enemyModel_ = Model::CreateFromOBJ("enemy", true);
	// 雑魚敵の生成と初期化
	// enemy_ = new NormalEnemy();
	// enemy_->Initialize(enemyModel_, cameraController_->GetCameraPtr(), {0.0f, 0.0f, 15.0f});
	// for (NormalEnemy* enemy : enemies_) {
	//	enemy->Initialize(enemyModel_, cameraController_->GetCameraPtr(), {0.0f, 0.0f, 15.0f});
	//}

	skydomeModel_ = Model::CreateFromOBJ("skyDome", true);
	skydome_ = new Skydome();
	skydome_->Initialize(skydomeModel_, cameraController_->GetCameraPtr());

	fieldModel_ = Model::CreateFromOBJ("field", true);
	worldTransformField_.Initialize();

	uint32_t numVertical = mapChipField_->GetNumBlockVirtical();
	uint32_t numHorizontal = mapChipField_->GetkNumBlockHorizontal();

	// 左上（0, 0）と右下（numHorizontal - 1, numVertical - 1）の座標を取得
	Vector3 minPos = mapChipField_->GetMapchipPostionByIndex(0, 0);
	Vector3 maxPos = mapChipField_->GetMapchipPostionByIndex(numHorizontal - 1, numVertical - 1);

	// 2点の中点（XとZの中心）の真下に配置
	worldTransformField_.translation_ = {
	    (minPos.x + maxPos.x) * 0.5f,
	    -0.5f, // プレイヤーやブロックにめり込まないようY座標を下げる（モデル厚みに合わせて調整）
	    (minPos.z + maxPos.z) * 0.5f};

	worldTransformField_.scale_ = {
	    1.2f, // X方向のスケールを調整
	    1.0f, // Y方向のスケールはそのまま
	    1.2f  // Z方向のスケールを調整
	};
	// 追尾対象としてプレイヤーをセット
	// enemy_->SetTarget(player_);

	GenerateFieldObjects();

	std::random_device seedGenerator;
	randomEngine_.seed(seedGenerator());

	// カメラに追従対象（プレイヤー）をセットして初期位置へ合わせる
	cameraController_->SetTarget(player_);
	cameraController_->Reset();

	hpBarTextureHandle_ = TextureManager::Load("white1x1.png");

	hpBarBgSprite_ = Sprite::Create(hpBarTextureHandle_, kHpBarPos);
	hpBarBgSprite_->SetSize(kHpBarSize);
	hpBarBgSprite_->SetColor({0.2f, 0.2f, 0.2f, 0.8f});

	hpBarSprite_ = Sprite::Create(hpBarTextureHandle_, kHpBarPos);
	hpBarSprite_->SetSize(kHpBarSize);
	hpBarSprite_->SetColor({0.2f, 0.9f, 0.3f, 1.0f});

	defeatedEnemyCount_ = 0;

	clearTextureHandle_ = TextureManager::Load("UI/Game_Clear.png");
	clearSprite_ = Sprite::Create(clearTextureHandle_, {640.0f, 300.0f}, {1.0f, 1.0f, 1.0f, 1.0f}, {0.5f, 0.5f});

	gameOverTextureHandle_ = TextureManager::Load("UI/Game_Over.png");
	gameOverSprite_ = Sprite::Create(gameOverTextureHandle_, {640.0f, 300.0f}, {1.0f, 1.0f, 1.0f, 1.0f}, {0.5f, 0.5f});
}

void GameScene::Update() {
	ChangePhase();

	if (phase_ != Phase::kPlay) {
		return;
	}

	// フェードアウト中や死亡時はゲーム進行を止める場合
	
	spawnTimer_++;
	if (spawnTimer_ >= kSpawnInterval) {
		spawnTimer_ = 0;

		if (player_ && cameraController_) {
			// 仮のインスタンスまたは静的ヘルパーでスポーン位置を探す
			NormalEnemy* newEnemy = new NormalEnemy();
			newEnemy->SetCameraController(cameraController_);

			Matrix4x4 viewProj = matrix4x4_.Multiply(cameraController_->GetCamera().matView, cameraController_->GetCamera().matProjection);

			auto spawnPos = newEnemy->FindSpawnPosition(player_->GetWorldTransform().translation_, viewProj, randomEngine_);

			if (spawnPos.has_value()) {
				// 画面外の有効な座標が見つかったら初期化してリストに追加
				newEnemy->Initialize(enemyModel_, cameraController_->GetCameraPtr(), spawnPos.value());
				newEnemy->SetTarget(player_);
				enemies_.push_back(newEnemy);
			} else {
				// 50回試して見つからなかった場合はメモリを解放
				delete newEnemy;
			}
		}
	}

	// ブロックの更新
	for (std::vector<WorldTransform*>& worldTransformBlockLine : worldTransformBlocks_) {
		for (WorldTransform* worldTransformBlock : worldTransformBlockLine) {
			if (!worldTransformBlock)
				continue;

			matrix4x4_.SetRotate(worldTransformBlock->rotation_);
			matrix4x4_.GetRotateXYZMatrix();
			// アフィン変換行列
			Matrix4x4 scale = worldTransformF_.MakeScaleMatrix(worldTransformBlock->scale_);
			Matrix4x4 rotation = matrix4x4_.GetRotateXYZMatrix();
			Matrix4x4 translation = worldTransformF_.MakeTranslateMatrix(worldTransformBlock->translation_);

			worldTransformBlock->matWorld_ = matrix4x4_.Multiply(scale, matrix4x4_.Multiply(rotation, translation));

			// 定数バッファに転送する
			worldTransformBlock->TransferMatrix();

			worldTransformF_.WorldTransformUpdate(*worldTransformBlock);
		}
	}

	// プレイヤーの更新

	// GenerateFieldObjects();

	player_->Update();

	if (enemy_) {
		enemy_->Update();
	}
	for (NormalEnemy* enemy : enemies_) {
		enemy->Update();
	}

	CheckAllCollitions();

	for (auto it = enemies_.begin(); it != enemies_.end();) {
		if ((*it)->GetIsDead()) {
			delete *it;
			it = enemies_.erase(it);
			defeatedEnemyCount_++;
		} else {
			++it;
		}
	}

	worldTransformF_.WorldTransformUpdate(worldTransformField_);

	// カメラの更新（プレイヤーの位置に追従して行列を更新）
	cameraController_->Update();

	if (player_ && hpBarSprite_) {
		float hpRatio = 0.0f;
		if (player_->GetMAXHP() > 0) {
			hpRatio = static_cast<float>(player_->GetHP()) / static_cast<float>(player_->GetMAXHP());
		}
		// 0.0f ～ 1.0f の範囲に収める
		hpRatio = std::clamp(hpRatio, 0.0f, 1.0f);

		// 横幅だけ割合に応じて変更
		hpBarSprite_->SetSize({kHpBarSize.x * hpRatio, kHpBarSize.y});

		// おまけ：HPが30%以下になったら赤色にする
		if (hpRatio <= 0.3f) {
			hpBarSprite_->SetColor({0.95f, 0.2f, 0.2f, 1.0f});
		} else {
			hpBarSprite_->SetColor({0.2f, 0.9f, 0.3f, 1.0f});
		}
	}
}

void GameScene::Draw() {
	Model::PreDraw();
	skydome_->Draw();
	for (std::vector<WorldTransform*>& worldTransformBlockLine : worldTransformBlocks_) {
		for (WorldTransform* worldTransformBlock : worldTransformBlockLine) {
			if (!worldTransformBlock)
				continue;
			blockModel_->Draw(*worldTransformBlock, *cameraController_->GetCameraPtr());
		}
	}

	// 3Dモデルを描画
	// blockModel_->Draw(worldTransform_, *cameraController_->GetCameraPtr());
	player_->Draw();

	if (enemy_) {
		enemy_->Draw();
	}
	for (NormalEnemy* enemy : enemies_) {
		enemy->Draw();
	}

	if (fieldModel_) {
		fieldModel_->Draw(worldTransformField_, *cameraController_->GetCameraPtr());
	}

	Model::PostDraw();

	Sprite::PreDraw();
	if (hpBarBgSprite_) {
		hpBarBgSprite_->Draw();
	}
	if (hpBarSprite_) {
		hpBarSprite_->Draw();
	}

	if (phase_ == Phase::kClear && clearSprite_) {
		clearSprite_->Draw();
	} else if (phase_ == Phase::kGameOver && gameOverSprite_) {
		gameOverSprite_->Draw();
	}
	Sprite::PostDraw();

	if (fade_) {
		fade_->Draw();
	}
}
