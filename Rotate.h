#pragma once
#include "KamataEngine.h"
#include <stdint.h>
using namespace KamataEngine;

// 回転の動きのタイプ
enum class RotateType {
	Loop,        // 一定速度でずっと回り続ける
	StayAndStop, // 時間が来たらピタッと回転を止める
};

// 方向
enum class RotateDirection {
	Clockwise,       // 右回り
	CounterClockwise // 左回り
};

class Rotate { // 回転
public:
	Rotate();
	~Rotate() = default;

	void Start(float speedOrAngle, float duration, RotateType type, RotateDirection dir, int32_t selectEasing = 0);

	// 更新処理
	void Update();

	// 現在の回転角度を取得する 
	float GetAngle() const { return angle_; }

	// 回転演出が終了したかどうか
	bool IsFinished() const { return isFinished_; }

private:
	float baseAngle_;      // 開始時の基準角度
	float angle_;          // 現在の回転角度
	float speedOrAngle_;   // Loop: 1フレーム毎の加算角度 / StayAndStop: 目標回転量（度）
	float targetAngle_;    // StayAndStop用の最終角度
	int32_t timer_;        // 全体の時間
	int32_t counter_;      // カウントダウン用
	int32_t selectEasing_; // イージング番号
	RotateType type_;      // 回転タイプ
	RotateDirection dir_;  // 回転方向
	bool isFinished_;      // 終了フラグ
};
