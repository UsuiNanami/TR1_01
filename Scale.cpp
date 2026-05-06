#include "Scale.h"
#include "Easing.h"

// 最初は等倍で初期化
Scale::Scale() : startScale_(1.0f), targetScale_(1.0f), currentScale_(1.0f), timer_(0), counter_(0), selectEasing_(0), isLoop_(false), isFinished_(true) {}

void Scale::Start(float start, float target, int32_t timer, int32_t selectEasing, bool isLoop) {
	startScale_ = start;
	targetScale_ = target;
	timer_ = timer;
	counter_ = timer;
	selectEasing_ = selectEasing;
	isLoop_ = isLoop;
	isFinished_ = false;

	currentScale_ = start;
}

void Scale::Update() {
	if (isFinished_)
		return;

	if (counter_ > 0) {
		float rate = 1.0f - (static_cast<float>(counter_) / static_cast<float>(timer_));
		float easedRate = Easing::GetValue(selectEasing_, rate);

		currentScale_ = startScale_ + (targetScale_ - startScale_) * easedRate;

		counter_--;
	} else {
		if (isLoop_) {
			float oldStart = startScale_;
			startScale_ = targetScale_;
			targetScale_ = oldStart;

			counter_ = timer_;
		} else {
			currentScale_ = targetScale_;
			isFinished_ = true;
		}
	}
}