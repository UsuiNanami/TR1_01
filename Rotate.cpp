#define _USE_MATH_DEFINES
#include "Rotate.h"
#include "Easing.h"
#include <cmath>

Rotate::Rotate()
    : baseAngle_(0.0f), angle_(0.0f), speedOrAngle_(0.0f), targetAngle_(0.0f), timer_(0), counter_(0), selectEasing_(0), type_(RotateType::Loop), dir_(RotateDirection::Clockwise), isFinished_(true) {}

void Rotate::Start(float speedOrAngle, float duration, RotateType type, RotateDirection dir, int32_t selectEasing) {
	baseAngle_ = angle_; // 現在の角度を起点にする
	speedOrAngle_ = speedOrAngle;
	timer_ = static_cast<int32_t>(duration);
	counter_ = timer_;
	type_ = type;
	dir_ = dir;
	selectEasing_ = selectEasing;
	isFinished_ = false;

	// 指定された度数法をラジアンに変換
	float radAmount = speedOrAngle * (static_cast<float>(M_PI) / 180.0f);

	// StayAndStop の場合は目標の最終角度を計算
	if (type_ == RotateType::StayAndStop) {
		if (dir_ == RotateDirection::Clockwise) {
			targetAngle_ = baseAngle_ + radAmount;
		} else {
			targetAngle_ = baseAngle_ - radAmount;
		}
	}
}

void Rotate::Update() {
	if (isFinished_)
		return; 

	if (type_ != RotateType::Loop) {
		counter_--;
		if (counter_ <= 0) {
			counter_ = 0;
			isFinished_ = true;
			angle_ = targetAngle_;
			return;
		}
	}

	switch (type_) {
	case RotateType::Loop: {
		float radSpeed = speedOrAngle_ * (static_cast<float>(M_PI) / 180.0f);

		// 一定速度で回り続ける
		if (dir_ == RotateDirection::Clockwise) {
			angle_ += radSpeed;
		} else {
			angle_ -= radSpeed;
		}
		break;
	}

	case RotateType::StayAndStop: {
		float rate = 1.0f - (static_cast<float>(counter_) / static_cast<float>(timer_));

		float eased = Easing::GetValue(selectEasing_, rate);

		angle_ = baseAngle_ + (targetAngle_ - baseAngle_) * eased;
		break;
	}
	}
}