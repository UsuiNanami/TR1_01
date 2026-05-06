#pragma once
#include "ColorEffect.h"
#include "KamataEngine.h"
#include "Position.h"
#include "Rotate.h"
#include "Scale.h"
#include "Shake.h"
#include "Swing.h"
#include <memory>
#include <stdint.h>
using namespace KamataEngine;
// テンプレートの種類
enum EffectTemplateType {
	// --- ゲーム演出 ---
	TEMPLATE_IDLE,  // 待機：Scale
	TEMPLATE_JUMP,  // ジャンプ：Scale
	TEMPLATE_SPIN,  // 回転攻撃：Rotate Scale
	TEMPLATE_DAMAGE // 被弾：Shake ColorEffect
};

class Template {
public:
	Template();
	~Template();

	void Start(EffectTemplateType type);

	void Update();

	bool IsFinished() const { return isFinished_; }

	// --- 演出結果の参照取得 ---
	Vector3 GetScale() const {
		float s = scale_.GetScale();
		return Vector3(s, s, s);
	}
	Vector3 GetShake() const { return Vector3(static_cast<float>(shake_.GetShakeX()), static_cast<float>(shake_.GetShakeY()), 0.0f); }
	float GetRotateAngle() const { return rotate_.GetAngle(); }
	float GetSwingAngle() const { return swing_.GetAngle(); }
	Vector4 GetColor() const { return color_.GetColor(); }

private:
	Position position_;
	Rotate rotate_;
	Scale scale_;
	ColorEffect color_;
	Shake shake_;
	Swing swing_;

	EffectTemplateType currentType_;
	bool isFinished_ = false;

};
