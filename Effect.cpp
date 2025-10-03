#include "Effect.h"
#include <DxLib.h>
#include <string>

namespace
{
	float ANIME_TIME = { 1.0f };	// アニメの総時間の初期値
	const int EFFECT_IMAGE_SIZE = 48;	// 画像サイズ
	const std::string EIMG_PATH = "Asset\\explosion.png";	// 画像パス
	const int MAX_FRAME = 9;	// 画像の分割数
	const int DIV_NUM = 3;	// 画像の分割数（割り算用）
	const float FRAME_TIME = ANIME_TIME / MAX_FRAME;	// 1コマの時間の初期値
}

Effect::Effect(Point _pos)
	:GameObject(), pos_({ _pos.x, _pos.y }), animeTimer_(ANIME_TIME), hImage_(std::vector<int>(MAX_FRAME, -1)), frameTimer_(FRAME_TIME), frame_(0)
{
	LoadDivGraph(EIMG_PATH.c_str(), MAX_FRAME, DIV_NUM, DIV_NUM, EFFECT_IMAGE_SIZE, EFFECT_IMAGE_SIZE, hImage_.data());
	AddGameObject(this);
}

Effect::~Effect()
{
	for (auto& itr : hImage_)
	{
		DeleteGraph(itr);
	}
	hImage_.clear();
}

void Effect::Update()
{
	float dt = GetDeltaTime();
	animeTimer_ = animeTimer_ - dt;
	if (animeTimer_ < 0)
	{
		this->isAlive_ = false;
	}

	frameTimer_ = frameTimer_ - dt;
	if (frameTimer_ < 0)
	{
		frame_++;	// フレームを1増やす
		frameTimer_ = FRAME_TIME - frameTimer_;	// リセット
	}
}

void Effect::Draw()
{
	DrawExtendGraphF(pos_.x, pos_.y, pos_.x + EFFECT_IMAGE_SIZE, pos_.y + EFFECT_IMAGE_SIZE, hImage_[frame_], TRUE);
}