#pragma once
#include "KamataEngine.h"
#include <stdint.h>

// 揺れ方のタイプ
enum class SwingType {
	Loop,    // 一定の揺れ幅でずっと揺れ続ける
	FadeOut, // 時間の経過とともにだんだん揺れが小さくなって止まる
	OneShot  // 一方向の揺れ
};

using namespace KamataEngine;
class Swing { // 揺れ
public:
	Swing();
	~Swing() = default;

	void Start(float maxAngleDeg, float cycleFrames, int32_t duration, SwingType type, int32_t selectEasingForward = 0, int32_t selectEasingBackward = 0);
	void Update();

	// 振り子の回転角度を取得する
	float GetAngle() const { return currentAngleRad_; }

private:
	float maxAngleRad_;     // 最大傾き角度
	float speed_;           // 1往復のフレーム数
	float currentAngleRad_; // 現在の角度
	int32_t timer_;         // 設定時間
	int32_t counter_;       // カウントダウン用
	SwingType type_;        // 揺れタイプ
	bool isFinished_;       // 終了フラグ
	int32_t frameCounter_ = 0;

	int32_t selectEasingForward_ = 0;  // 行きのイージング番号
	int32_t selectEasingBackward_ = 0; // 帰りのイージング番号
};