#include "Player.h"

using namespace KamataEngine;

Player::~Player() {
	if (sprite_) {
		delete sprite_;
	}
}

void Player::Initialize() {
	textureHandle_ = TextureManager::Load("TR.png"); // 画像
	sprite_ = Sprite::Create(textureHandle_, {0, 0});

	// 回転の中心を中心軸にする
	sprite_->SetAnchorPoint({0.5f, 0.5f});
	sprite_->SetSize({200.0f, 200.0f});

	posX_ = 640.0f;
	posY_ = 360.0f;

	template_.Start(TEMPLATE_IDLE);

}

void Player::Update() {
	swing_.Update();
	rotate_.Update();

	template_.Update();

	// スケールの適用
	Vector3 scaleVal = template_.GetScale();
	sprite_->SetSize({width_ * scaleVal.x, height_ * scaleVal.y});

	// 座標 ＋ シェイクの適用
	Vector3 shakeOffset = template_.GetShake();
	sprite_->SetPosition({posX_ + shakeOffset.x, posY_ + shakeOffset.y});

	// 回転の適用
	float totalAngle = template_.GetRotateAngle() + template_.GetSwingAngle();
	sprite_->SetRotation(totalAngle);

	// カラーの適用
	sprite_->SetColor(template_.GetColor());

}

void Player::Draw() {
	Sprite::PreDraw();
	sprite_->Draw();
	Sprite::PostDraw();
}