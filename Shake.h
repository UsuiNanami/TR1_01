#pragma once
#include <stdint.h>

// 揺れ方の種類
enum ShakeMode {
	SHAKE_FULL,       // 全方向
	SHAKE_HORIZONTAL, // 左右
	SHAKE_VERTICAL    // 上下
};

class Shake {
public:
	Shake();
	~Shake() = default;

	// シェイク開始  振幅      時間             イージング番号         モード
	void Start(int32_t amplitude, int32_t shakeTimer, int32_t selectEasing, int32_t mode);

	// 更新処理
	void Update();

	// 描画時に足すためのズレ量
	int32_t GetShakeX() const { return shakeX_; }
	int32_t GetShakeY() const { return shakeY_; }

private:
	int32_t amplitude_;    // 振幅
	int32_t shakeTimer_;   // ImGuiで調整する用
	int32_t shakeCounter_; // カウントダウンする用
	int32_t selectEasing_; // どのイージングを使うか
	int32_t mode_;         // どの方向に揺らすか

	int32_t shakeX_; // Xのズレ
	int32_t shakeY_; // Yのズレ
};
