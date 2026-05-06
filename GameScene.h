#pragma once
#include "KamataEngine.h"
#include "Player.h"

//====================================
// ゲームシーン
//====================================
class GameScene {
public:
	GameScene() = default; // コンストクラタ
	~GameScene();          // デストラクタ

	// --- 初期化 ---
	void Initialize();

	// --- 更新処理 ---
	void Update();

	// --- 描画処理 ---
	void Draw();

private:
	int32_t selectEasing = 0; // 選択中の番号
	float duration = 1.0f; // 演出時間

	Player* player_ = nullptr;

};