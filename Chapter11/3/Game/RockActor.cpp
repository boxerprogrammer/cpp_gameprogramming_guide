#include "RockActor.h"
#include<random>
#include"Collision.h"
#include<DxLib.h>
#include"../Application.h"
#include<cmath>
constexpr float hit_radius = 16.0f;
constexpr float gravity = 0.15f;
constexpr float y_min_velocity = 3.0f;
constexpr float y_max_velocity = 9.0f;
constexpr float x_velocity_range = 4.0f;
constexpr float img_scale = 1.0f;

RockActor::RockActor(int handle, const Position2& pos, std::weak_ptr<Player> player, std::shared_ptr<EffectFactory> ef, std::shared_ptr<BulletFactory> bf):
	Enemy(handle,pos,hit_radius,player,ef,bf)
{
	auto& app = Application::GetInstance();
	auto& mt = app.GetMTObject();
	std::uniform_real_distribution<float> xurd(-x_velocity_range, +x_velocity_range);
	std::uniform_real_distribution<float> yurd(y_min_velocity, y_max_velocity);
	vel_ = {xurd(mt),-yurd(mt)};
	
}

void RockActor::Update()
{
	auto& pos = GetPosition();
	pos += vel_;
	vel_.y += gravity;
	angle_ = std::atan2(vel_.y, vel_.x);
	if (IsOutScreen(pos)) {
		isDead_ = true;
	}
}

void RockActor::Draw()
{
	//飛んでいる方向に合わせて回転させる
	auto& pos = GetPosition();
	DrawRotaGraph(pos.x, pos.y,
		img_scale, angle_,
		handle_, true);
}

void RockActor::OnHit(std::shared_ptr<Actor>)
{

}
