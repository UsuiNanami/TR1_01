#pragma once
#include "KamataEngine.h"
#include "Scale.h" // スケールクラス
#include "Shake.h" // シェイククラス
#include "Swing.h"
#include "Rotate.h"
#include "Template.h"

class Player {
public:
	Player() = default;
	~Player();

	void Initialize();
	void Update();
	void Draw();

	// テンプレート演出の発火用関数
	void StartTemplate(EffectTemplateType type) { template_.Start(type); }

	// Swing発火用関数
	void StartSwing(float maxAngleDeg, float cycleFrames, int32_t duration, SwingType type, int32_t selectEasingForward = 0, int32_t selectEasingBackward = 0) {
		swing_.Start(maxAngleDeg, cycleFrames, duration, type, selectEasingForward, selectEasingBackward);
	}
	// Rotate発火用
	void StartRotate(float speedOrAngle, float duration, RotateType type, RotateDirection dir, int32_t selectEasing = 0) { rotate_.Start(speedOrAngle, duration, type, dir, selectEasing); }

	// 現在のSwing参照取得
	Swing& GetSwing() { return swing_; }
	int32_t scaleSelectEasing_ = 0; // イージングの種類

private:
	uint32_t textureHandle_ = 0;
	KamataEngine::Sprite* sprite_ = nullptr;

	// スプライトの基準座標
	float posX_ = 640.0f;
	float posY_ = 360.0f;

	// スプライトのサイズ
	float width_ = 250.0f;
	float height_ = 250.0f;

	// 演出クラス
	Swing swing_;
	Rotate rotate_;

	// 新演出テンプレート
	Template template_;
};
