#pragma once
#include "KamataEngine.h"
#include <stdint.h>
using namespace KamataEngine;


class ColorEffect { // 不透明度,カラーオーバーレイ
public:
	ColorEffect();
	~ColorEffect() = default;
	void Update() {}

	void SetColor(const KamataEngine::Vector4& color) { color_ = color; }
	Vector4 GetColor() const { return color_; }

private:
	Vector4 color_;       // 現在の色（RGBA）
};
