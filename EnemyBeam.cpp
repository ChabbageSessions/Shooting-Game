#include "EnemyBeam.h"
#include "Player.h"
#include "DxLib.h"

namespace
{
	const int ENEMY_BEAM_IMAGE_WIDTH = 11;	// 画像の幅
	const int ENEMY_BEAM_IMAGE_HEIGHT = 21;	// 画像の高さ
	const float ENEMY_BEAM_IMAGE_SPEED = 250.0f;	// 初期移動速度
}

EnemyBeam::EnemyBeam()
	: GameObject(), hImage_(-1), pos_({-10, -10}), speed_(0), isFired_(true),
	imageSize_({ ENEMY_BEAM_IMAGE_WIDTH, ENEMY_BEAM_IMAGE_HEIGHT })	// 初期サイズを設定
{
	hImage_ = LoadGraph("Asset\\rbeams.png");
	
	speed_ = ENEMY_BEAM_IMAGE_SPEED;
	AddGameObject(this);	// 弾オブジェクトをゲームオブジェクトのベクターに追加
}

EnemyBeam::EnemyBeam(float x, float y)
	: GameObject(), hImage_(-1), pos_({ x, y }), speed_(ENEMY_BEAM_IMAGE_SPEED), isFired_(true),
	imageSize_({ ENEMY_BEAM_IMAGE_WIDTH, ENEMY_BEAM_IMAGE_HEIGHT })	// 初期サイズを設定
{
	hImage_ = LoadGraph("Asset\\rbeams.png");

	AddGameObject(this);	// 弾オブジェクトをゲームオブジェクトのベクターに追加
}

EnemyBeam::EnemyBeam(Point pos_)
	: GameObject(), hImage_(-1), pos_({ pos_.x, pos_.y }), speed_(ENEMY_BEAM_IMAGE_SPEED), isFired_(true),
	imageSize_({ ENEMY_BEAM_IMAGE_WIDTH, ENEMY_BEAM_IMAGE_HEIGHT })	// 初期サイズを設定
{
	hImage_ = LoadGraph("Asset\\rbeams.png");

	AddGameObject(this);	// 弾オブジェクトをゲームオブジェクトのベクターに追加
}

EnemyBeam::~EnemyBeam()
{
	if (hImage_ != -1) {
		DeleteGraph(hImage_); // 画像の解放
	}
	hImage_ = -1; // 画像ハンドルを無効化
}

void EnemyBeam::Update()
{
	float dt = GetDeltaTime();
	
	pos_.y = pos_.y + speed_ * dt; // 弾の移動
	if (pos_.y > WIN_HEIGHT)
	{
		isFired_ = false; // 画面外に出たら準備状態に戻す
		SetAlive(false);	// ゲームオブジェクト
	}
}

void EnemyBeam::Draw()
{
	//発射されていたら描画
	if (isFired_)
	{
		DrawExtendGraphF(pos_.x, pos_.y, pos_.x + imageSize_.x, pos_.y + imageSize_.y, hImage_, TRUE); // 弾の描画
	}
}
