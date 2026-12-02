#include "GameScene.h"
#include "MapChipField.h"

using namespace KamataEngine;

GameScene::~GameScene() {


	delete player_;
	delete blockModel_;
	for (NormalEnemy* enemy : enemies_) {
		delete enemy;
	}
	delete enemyModel_;
	delete playerModel_;
	delete cameraController_;
	// マップチップフィールド
	delete mapChipField_;
}

void GameScene::CheckAllCollitions() {}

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

void GameScene::PlayPhase() {}

void GameScene::Initialize() {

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

	//player_ = new Player();
	//player_->Initialize(playerModel_, cameraController_->GetCameraPtr(), playerInitialPosition_);

	enemyModel_ = Model::CreateFromOBJ("enemy", true);
	// 雑魚敵の生成と初期化
	//enemy_ = new NormalEnemy();
	//enemy_->Initialize(enemyModel_, cameraController_->GetCameraPtr(), {0.0f, 0.0f, 15.0f});
	//for (NormalEnemy* enemy : enemies_) {
	//	enemy->Initialize(enemyModel_, cameraController_->GetCameraPtr(), {0.0f, 0.0f, 15.0f});
	//}

	// 追尾対象としてプレイヤーをセット
	//enemy_->SetTarget(player_);
	
	GenerateFieldObjects();

		std::random_device seedGenerator;
	randomEngine_.seed(seedGenerator());

	// カメラに追従対象（プレイヤー）をセットして初期位置へ合わせる
	cameraController_->SetTarget(player_);
	cameraController_->Reset();


}

void GameScene::Update() {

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
			Matrix4x4 scale =	worldTransformF_.MakeScaleMatrix(worldTransformBlock->scale_);
			Matrix4x4 rotation = matrix4x4_.GetRotateXYZMatrix();
			Matrix4x4 translation = worldTransformF_.MakeTranslateMatrix(worldTransformBlock->translation_);

			worldTransformBlock->matWorld_ = matrix4x4_.Multiply(scale, matrix4x4_.Multiply(rotation, translation));

			// 定数バッファに転送する
			worldTransformBlock->TransferMatrix();
		}
	}

	// プレイヤーの更新

	//GenerateFieldObjects();

	player_->Update();

	if (enemy_) {
		enemy_->Update();
	}
		for (NormalEnemy* enemy : enemies_) {
			enemy->Update();
		}

	// カメラの更新（プレイヤーの位置に追従して行列を更新）
	cameraController_->Update();
}

void GameScene::Draw() {
	Model::PreDraw();

	for (std::vector<WorldTransform*>& worldTransformBlockLine : worldTransformBlocks_) {
		for (WorldTransform* worldTransformBlock : worldTransformBlockLine) {
			if (!worldTransformBlock)
				continue;
			blockModel_->Draw(*worldTransformBlock, *cameraController_->GetCameraPtr());
		}
	}

	// 3Dモデルを描画
	//blockModel_->Draw(worldTransform_, *cameraController_->GetCameraPtr());
	player_->Draw();

	if (enemy_) {
		enemy_->Draw();
	}
		for (NormalEnemy* enemy : enemies_) {
			enemy->Draw();
		}	

	Model::PostDraw();
}
