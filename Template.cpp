#include "Template.h"

Template::Template() : currentType_(TEMPLATE_IDLE), isFinished_(false) {}

Template::~Template() {}

//====================================
// 演出開始
//====================================
void Template::Start(EffectTemplateType type) {
	currentType_ = type;
	isFinished_ = false;

	switch (currentType_) {
	// ------------------------------------
	// 待機：Scale
	// ------------------------------------
	case TEMPLATE_IDLE:
		// Scaleクラス内で往復ループ
		scale_.Start(1.0f, 1.08f, 60, 0, true);
		break;

	// ------------------------------------
	//  ジャンプ：Scale (ループなし)
	// ------------------------------------
	case TEMPLATE_JUMP:
		scale_.Start(1.0f, 1.3f, 15, 2, false);
		break;

	// ------------------------------------
	// 回転攻撃：Rotate × Scale
	// ------------------------------------
	case TEMPLATE_SPIN:
		// 360度くるっと一回転して止まる (20フレーム)
		rotate_.Start(
			360.0f, 20.0f,
			RotateType::StayAndStop, 
			RotateDirection::Clockwise,
			22
		);
		// 同時にすこし大きくなる
		scale_.Start(1.0f, 1.2f, 20, 2);
		break;

	// ------------------------------------
	// 被弾：Shake × ColorEffect
	// ------------------------------------
	case TEMPLATE_DAMAGE:
		// 15フレーム間、ガタガタ揺らす
		shake_.Start(10, 15, 0, SHAKE_FULL);
		// 被弾時だけ赤色・半透明に
		color_.SetColor({1.0f, 0.2f, 0.2f, 0.5f});
		break;

	default:
		break;
	}
}

//====================================
// 更新処理
//====================================
void Template::Update() {
	// 各演出パーツの更新
	position_.Update();
	rotate_.Update();
	scale_.Update();
	color_.Update();
	shake_.Update();
	swing_.Update();

	// ------------------------------------
	// 個別の終了判定・後処理
	// ------------------------------------
	switch (currentType_) {
	case TEMPLATE_JUMP:
		// 伸び切ったら 10フレームかけて元の大きさに戻す
		if (scale_.IsFinished() && !isFinished_) {
			// 1.01より大きかったらもどす
			if (scale_.GetScale() > 1.01f) {
				scale_.Start(1.3f, 1.0f, 10, 2, false); 
			} else {
				isFinished_ = true;
			}
		}
		break;

	case TEMPLATE_SPIN:
		// 回転が終わったら元に戻す
		if (rotate_.IsFinished() && !isFinished_) {
			//  1.01より大きかったらもどす
			if (scale_.GetScale() > 1.01f && scale_.IsFinished()) {
				scale_.Start(1.2f, 1.0f, 10, 0, false); // 戻す
			} else if (scale_.GetScale() <= 1.01f) {
				isFinished_ = true;
			}
		}
		break;

	case TEMPLATE_DAMAGE:
		// シェイクが終わったら色を白に戻して終了
		if (shake_.GetShakeX() == 0 && shake_.GetShakeY() == 0) {
			color_.SetColor({1.0f, 1.0f, 1.0f, 1.0f}); // 通常の白不透明へ
			isFinished_ = true;
		}
		break;

	case TEMPLATE_IDLE:
		// 待機は常にループし続けるので isFinished_ は false のまま
		break;
	}
}