#include "SceneChange.h"
SceneChange::~SceneChange() {
	delete titleScene;
	delete gameScene;
}
void SceneChange::ChangeScene() {
	switch (scene) {

	case Scene::kTitle:
		if (titleScene->IsFinshed()) {

			scene = Scene::kGame;
			// delete stageSelect;
			// stageSelect = nullptr;

			gameScene = new GameScene();
			gameScene->Initialize();
			// シーン変更
			// scene = Scene::kStageSelect;
			//// 旧シーンの解放
			// delete titleScene;
			// titleScene = nullptr;
			//// 新しいシーンの初期化
			// stageSelect = new StageSelect();
			// stageSelect->Initialize(stageManager);
		}

		break;

	case Scene::kGame:
		if (gameScene->IsFinshed()) {
			// シーン変更
			scene = Scene::kTitle;
			// 旧シーンの解放
			delete gameScene;
			gameScene = nullptr;
			// 新しいシーンの初期化
			titleScene = new TitleScene;
			titleScene->Initialize();
		} 
		break;
	}
}

void SceneChange::Initialize() {
	scene = Scene::kTitle;

	// ゲームシーンのインスタンス生成
	titleScene = new TitleScene();
	// ゲームシーンの初期化
	titleScene->Initialize();
}

void SceneChange::Update() {
	ChangeScene();

	switch (scene) {

	case Scene::kTitle:
		titleScene->Update();

		break;
	case Scene::kGame:
		gameScene->Update();

		break;
	}
}

void SceneChange::Draw() {
	switch (scene) {

	case Scene::kTitle:
		titleScene->Draw();
		break;
	
	case Scene::kGame:
		gameScene->Draw();
		break;
	}
}
