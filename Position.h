#pragma once
#include <stdint.h>
#include "KamataEngine.h"
using namespace KamataEngine;

class Position { // 座標移動
public:
	Position();
	~Position() = default;

	void Update() {}

	// 現在の移動量を設定する
	void SetOffset(const Vector2& offset) { offset_ = offset; }

	// 現在の移動量を取得する
	Vector2 GetOffset() const { return offset_; }

private:
	Vector2 offset_;
};

