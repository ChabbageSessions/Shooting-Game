#include "Player.h"
#include "DxLib.h"
#include "grobals.h"
#include "Input.h"
#include "Bullet.h"
#include "Effect.h"

namespace
{
	const float PLAYER_INIT_SPEED = 200.0f;	// プレイヤーの初期速度
	const int PLAYER_IMAGE_WIDTH = 48;	// プレイヤーの画像の幅
	const int PLAYER_IMAGE_HEIDHT = 48;	// プレイヤーの画像の高さ
	const int PLAYER_BASE_MARGIN = 32;	// プレイヤーの基準マージン

	const float PLAYER_INIT_X = WIN_WIDTH / 2 - PLAYER_IMAGE_WIDTH / 2;	// プレイヤーの初期X座標
	const float PLAYER_INIT_Y = WIN_HEIGHT - PLAYER_IMAGE_HEIDHT - PLAYER_BASE_MARGIN;	// プレイヤーの初期Y座標
	const int BULLET_IMAGE_MARGIN = 17;	// 弾の画像マージン
	const float BULLET_INTERVAL = 0.2f;	// 弾の発射間隔
	const int PLAYER_BULLET_NUM = 8;	// プレイヤーが同時に発射できる玉の数
}

Player::Player()
	:GameObject(), hImage_(-1), x_(0), y_(0), speed_(0), imageSize_({ PLAYER_IMAGE_WIDTH, PLAYER_IMAGE_HEIDHT })
{
	hImage_ = LoadGraph("Asset\\tiny_ship5.png");	// プレイヤーの画像を読み込む
	if (hImage_ == -1)
	{
		// 画像読み込み失敗時のエラーハンドリング
		// エラーを返して終了
	}
	x_ = PLAYER_INIT_X;	// 初期座標
	y_ = PLAYER_INIT_Y;	// 初期座標
	speed_ = PLAYER_INIT_SPEED;

	for (int i = 0; i < PLAYER_BULLET_NUM; i++)
	{
		bullets_.push_back(new Bullet());	// 弾のベクターを初期化
	}

	AddGameObject(this);	// プレイヤーオブジェクトをゲームオブジェクトのベクターに追加
}

Player::~Player()
{
	// 画像サイズを開放(あとで書く)
	new Effect({ x_, y_ });
	if (hImage_ != -1)
	{
		DeleteGraph(hImage_); // 画像のハンドルを解放
	}
}

void Player::Update()
{
	Point nextP = { x_, y_ };
	float dt = GetDeltaTime();
	if (Input::IsKeepKeyDown(KEY_INPUT_LEFT))	// 左に
	{
		nextP.x = x_ - speed_ * dt;
	}

	if (Input::IsKeepKeyDown(KEY_INPUT_RIGHT))	// 右に
	{
		nextP.x = x_ + speed_ * dt;
	}

	if (nextP.x > 0 && nextP.x + PLAYER_IMAGE_WIDTH <= WIN_WIDTH)
	{
		x_ = nextP.x;
		y_ = nextP.y;
	}

	static float bulletTimer = 0.0f;	// 弾の発射タイマー
	
	if (bulletTimer > 0.0f)
	{
		bulletTimer -= dt;	// タイマーを減少
	}

	if (Input::IsKeyDown(KEY_INPUT_SPACE))
	{
		if (bulletTimer <= 0.0f)
		{
			Shoot();	// 弾を発射
			bulletTimer = BULLET_INTERVAL;	// 発射間隔のリセット
		}
	}
}

void Player::Draw()
{
	// プレイヤーの画像を描画
	DrawExtendGraphF(x_, y_, x_ + PLAYER_IMAGE_WIDTH, y_ + PLAYER_IMAGE_HEIDHT, hImage_, TRUE);
}

// 弾を撃つ関数
void Player::Shoot()
{
	Bullet* blt = GetActiveBullet();
	if (blt != nullptr)
	{
		blt->SetPos(x_ + BULLET_IMAGE_MARGIN, y_);
		blt->SetFired(true);
	}
}

Bullet* Player::GetActiveBullet()
{
	for (auto& itr : bullets_)
	{
		if (!itr->IsFired())
		{
			return itr;	// 発射されていない弾を返す
		}
	}
	return nullptr;
}