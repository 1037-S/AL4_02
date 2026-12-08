#pragma once
#include "GameScene.h"
#include "TitleScene.h"
#include <fstream>
#include <sstream>
#ifdef _DEBUG
#include <imgui.h>
#endif // _DEBUG

enum class Scene {
	kUnknowm = 0,

	kTitle,
	kGame,
};

class SceneChange {
public:
	~SceneChange();

	//void LoadDebugSettings();
	void ChangeScene();
	void Initialize();
	void Update();
	void Draw();

private:
	TitleScene* titleScene = nullptr;
	GameScene* gameScene = nullptr;

	Scene scene = Scene::kUnknowm;
};
