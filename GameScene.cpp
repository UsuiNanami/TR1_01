#include "GameScene.h"

using namespace KamataEngine;

//====================================
// デストラクタ
//====================================
GameScene::~GameScene() {
	if (player_) {
		delete player_;
	}
}

//====================================
// 初期化処理
//====================================
void GameScene::Initialize() {
	player_ = new Player();
	player_->Initialize();
}

//====================================
// 更新処理
//====================================
void GameScene::Update() {
	// ------------------------------------------
	// ImGui デバッグウィンドウ
	// ------------------------------------------
	ImGui::Begin("Effect Test Window");

	// Swing用変数
	static float maxAngleDeg = 30.0f;
	static float cycleFrames = 60.0f;
	static int swingDuration = 120;
	static int swingType = 0;
	static int easingForward = 0;
	static int easingBackward = 0;

	// Rotate用変数
	static float rotateSpeedOrAngle = 360.0f;
	static float rotateDuration = 120.0f;
	static int rotateType = 1;
	static int rotateDir = 0;
	static int rotateEasing = 0;

	// タブバー開始
	if (ImGui::BeginTabBar("EffectTabs")) {

		// --------------------------------------
		// Templates
		// --------------------------------------
		if (ImGui::BeginTabItem("Templates")) {
			ImGui::Text("--- Select Action ---");

			if (ImGui::Button("1. IDLE", ImVec2(200, 30))) {
				player_->StartTemplate(TEMPLATE_IDLE);
			}
			if (ImGui::Button("2. JUMP", ImVec2(200, 30))) {
				player_->StartTemplate(TEMPLATE_JUMP);
			}
			if (ImGui::Button("3. SPIN", ImVec2(200, 30))) {
				player_->StartTemplate(TEMPLATE_SPIN);
			}
			if (ImGui::Button("4. DAMAGE", ImVec2(200, 30))) {
				player_->StartTemplate(TEMPLATE_DAMAGE);
			}

			ImGui::EndTabItem();
		}

		// --------------------------------------
		// Swing タブ
		// --------------------------------------
		if (ImGui::BeginTabItem("Swing")) {
			ImGui::Text("--- Swing Settings ---");
			ImGui::SliderFloat("Max Angle (Deg)", &maxAngleDeg, 0.0f, 90.0f);
			ImGui::SliderFloat("Cycle Frames", &cycleFrames, 1.0f, 120.0f);
			ImGui::SliderInt("Duration (Frames)", &swingDuration, 10, 300);

			ImGui::SliderInt("Easing (Forward)", &easingForward, 0, 29);
			ImGui::SliderInt("Easing (Backward)", &easingBackward, 0, 29);

			const char* swingTypeNames[] = {"Loop", "FadeOut", "OneShot"};
			ImGui::Combo("Swing Type", &swingType, swingTypeNames, IM_ARRAYSIZE(swingTypeNames));

			ImGui::Separator();

			if (ImGui::Button("Apply / Restart Swing", ImVec2(200, 30))) {
				player_->StartSwing(maxAngleDeg, cycleFrames, swingDuration, static_cast<SwingType>(swingType), easingForward, easingBackward);
			}
			ImGui::EndTabItem();
		}

		// --------------------------------------
		// Rotate タブ
		// --------------------------------------
		if (ImGui::BeginTabItem("Rotate")) {
			ImGui::Text("--- Rotate Settings ---");
			ImGui::SliderFloat("Target Angle (Deg)", &rotateSpeedOrAngle, 0.0f, 720.0f);
			ImGui::SliderFloat("Duration (Frames)", &rotateDuration, 1.0f, 300.0f);

			const char* rotateTypeNames[] = {"Loop", "StayAndStop"};
			ImGui::Combo("Rotate Type", &rotateType, rotateTypeNames, IM_ARRAYSIZE(rotateTypeNames));

			const char* dirNames[] = {"Clockwise (Right)", "CounterClockwise (Left)"};
			ImGui::Combo("Direction", &rotateDir, dirNames, IM_ARRAYSIZE(dirNames));

			ImGui::SliderInt("Easing", &rotateEasing, 0, 29);

			ImGui::Separator();

			if (ImGui::Button("Apply / Restart Rotate", ImVec2(200, 30))) {
				player_->StartRotate(rotateSpeedOrAngle, rotateDuration, static_cast<RotateType>(rotateType), static_cast<RotateDirection>(rotateDir), rotateEasing);
			}
			ImGui::EndTabItem();
		}

		ImGui::EndTabBar(); // タブバーの終了
	}

	ImGui::End(); // ImGuiウィンドウの終了

	// ------------------------------------------
	// 2. キー入力によるテスト発火
	// ------------------------------------------
	// スペースキーでジャンプ演出
	if (Input::GetInstance()->PushKey(DIK_SPACE)) {
		player_->StartTemplate(TEMPLATE_JUMP);
	}

	// Dキーでダメージ演出！
	if (Input::GetInstance()->PushKey(DIK_D)) {
		player_->StartTemplate(TEMPLATE_DAMAGE);
	}

	// ------------------------------------------
	// 3. プレイヤー更新
	// ------------------------------------------
	player_->Update();
}

//====================================
// 描画処理
//====================================
void GameScene::Draw() {
	Sprite::PreDraw();
	player_->Draw();
	Sprite::PostDraw();
}