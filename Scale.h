#pragma once
#include <stdint.h>

class Scale {
public:
	Scale();
	~Scale() = default;

	         // 開始倍率      目標倍率      時間       イージング番号
	void Start(float start, float target, int32_t timer, int32_t selectEasing, bool isLoop = false);

	// 更新処理
	void Update();

	// 現在のスケール値を取得
	float GetScale() const { return currentScale_; }

	// アニメーションが終了したか
	bool IsFinished() const { return isFinished_; }

private:
	float startScale_; // 開始倍率
	float targetScale_; // 目標倍率
	float currentScale_; 

	int32_t timer_; // イージングの時間
	int32_t counter_; // カウントダウン用
	int32_t selectEasing_; // どのイージングを使うか
	bool isLoop_ = false;
	bool isFinished_ = true;
};