#include "Swing.h"
#include "Easing.h"
#include <cmath>
#define _USE_MATH_DEFINES
#include <math.h>

Swing::Swing() : 
	maxAngleRad_(0.0f),
	speed_(1.0f), 
	currentAngleRad_(0.0f),
	timer_(0), counter_(0),
	type_(SwingType::Loop), 
	isFinished_(true), 
	frameCounter_(0) {}

void Swing::Start(
	float maxAngleDeg, 
	float cycleFrames, 
	int32_t duration, 
	SwingType type,
	int32_t selectEasingForward,
	int32_t selectEasingBackward) 
{
	// 度数法をラジアンに変換
	maxAngleRad_ = maxAngleDeg * (static_cast<float>(M_PI) / 180.0f);
	speed_ = (cycleFrames < 1.0f) ? 1.0f : cycleFrames;
	timer_ = duration;
	counter_ = duration;
	type_ = type;
	currentAngleRad_ = 0.0f;
	isFinished_ = false;
	frameCounter_ = 0;

	selectEasingForward_ = selectEasingForward;
	selectEasingBackward_ = selectEasingBackward;
}

void Swing::Update() {
	if (isFinished_) {
		currentAngleRad_ = 0.0f;
		return;
	}

	frameCounter_++;

	if (type_ != SwingType::Loop) {
		counter_--;
		if (counter_ <= 0) {
			counter_ = 0;
			isFinished_ = true;
		}
	}

	// 1周期（0.0～1.0）の進行率
	float raw = std::fmod(static_cast<float>(frameCounter_) / speed_, 1.0f);
	float t = 0.0f;

	// 行きと帰りで個別のイージングを適用してメリハリを出す
	if (raw < 0.5f) {
		float forward = raw * 2.0f; // 0.0 ～ 1.0
		t = Easing::GetValue(selectEasingForward_, forward);
	} else {
		float backward = (raw - 0.5f) * 2.0f; // 0.0 ～ 1.0
		float easedBack = Easing::GetValue(selectEasingBackward_, backward);
		t = 1.0f - easedBack; // 1.0 ～ 0.0 に反転
	}

	// t (0.0 ～ 1.0) を (-1.0 ～ +1.0) に変換
	float swingFactor = t * 2.0f - 1.0f;

	switch (type_) {
	case SwingType::Loop:
		currentAngleRad_ = maxAngleRad_ * swingFactor;
		break;

	case SwingType::FadeOut: {
		// 時間の経過とともに減衰
		float rate = static_cast<float>(counter_) / static_cast<float>(timer_);
		currentAngleRad_ = maxAngleRad_ * swingFactor * rate;
		break;
	}

	case SwingType::OneShot: {
		// 片方に振れて戻る
		float rate = 1.0f - (static_cast<float>(counter_) / static_cast<float>(timer_));
		float easedRate = Easing::GetValue(selectEasingForward_, rate);
		float oneShotSin = std::sin(easedRate * static_cast<float>(M_PI));
		currentAngleRad_ = maxAngleRad_ * oneShotSin;
		break;
	}
	}
}