#include "Shake.h"
#include "Easing.h"
#include <stdlib.h>

Shake::Shake() : amplitude_(0), shakeTimer_(0), shakeCounter_(0), selectEasing_(0), mode_(SHAKE_FULL), shakeX_(0), shakeY_(0) {}

void Shake::Start(int32_t amplitude, int32_t shakeTimer, int32_t selectEasing, int32_t mode) {
	amplitude_ = amplitude;       // 振幅をセット
	shakeTimer_ = shakeTimer;     // タイマーをセット
	shakeCounter_ = shakeTimer;   // カウンターも同じ値でセット
	selectEasing_ = selectEasing; // イージングの種類をセット
	mode_ = mode;                 // モードをセット
}

void Shake::Update() {
	if (shakeCounter_ > 0) {
		// 経過率を計算
		float rate = static_cast<float>(shakeCounter_) / static_cast<float>(shakeTimer_);

		// イージング適用
		float easedRate = Easing::GetValue(selectEasing_, rate);

		// 今の振幅を計算
		int32_t currentAmplitude = static_cast<int32_t>(amplitude_ * easedRate);

		// 乱数生成
		int32_t randX = rand() % (currentAmplitude * 2 + 1) - currentAmplitude;
		int32_t randY = rand() % (currentAmplitude * 2 + 1) - currentAmplitude;

		// モードによってズレを振り分ける
		if (mode_ == SHAKE_HORIZONTAL) {
			shakeX_ = randX;
			shakeY_ = 0;
		} else if (mode_ == SHAKE_VERTICAL) {
			shakeX_ = 0;
			shakeY_ = randY;
		} else { // SHAKE_FULL
			shakeX_ = randX;
			shakeY_ = randY;
		}

		shakeCounter_--;
	} else {
		// 終わったら 0 に戻す
		shakeX_ = 0;
		shakeY_ = 0;
	}
}