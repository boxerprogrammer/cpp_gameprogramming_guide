#include "Force.h"
#include"Player.h"
#include"../Application.h"
#include<algorithm>
#include<cmath>
#include<DxLib.h>

constexpr float force_radius = 16.0f;
constexpr int force_img_width = 64;
constexpr int force_img_height = 64;
constexpr int force_img_scale = 1.0f;
constexpr int force_anim_num = 3;
constexpr int force_anim_interval = 5;

constexpr float player_scale = 2.0f;
constexpr int player_img_width = 26;


constexpr float force_coming_speed = 2.5f;
constexpr float force_kick_speed = 8.0f;
constexpr float force_separate_distance = 250.0f;
constexpr float force_vacuum_radius = 50.0f;
constexpr float attach_distance = (player_img_width * player_scale + force_radius) / 2.0f;

Force::Force(int handle, std::weak_ptr<Player> player) :
	Actor({}, force_radius),
	handle_(handle),
	player_(player),
	attachedOffset_{attach_distance, 0.0f}
{
	isDead_ = true;
	type_ = ActorType::force;
}

void Force::Update()
{
	if (isDead_ || player_.expired())return;
	(this->*update_)();
	++frame_;
}

void Force::AttachedUpdate()
{
	GetPosition() = player_.lock()->GetPosition() + attachedOffset_;
}

void Force::SeparatedUpdate()
{
	auto& pos = GetPosition();
	const auto& playerPos = player_.lock()->GetPosition();
	const auto diff = playerPos - pos;
	Vector2 movement = {0.0f, std::clamp(diff.y, -force_coming_speed, force_coming_speed)};
	if (std::abs(diff.x) > force_separate_distance) {
		movement.x = std::copysign(force_coming_speed, diff.x);
	}
	pos += movement.Normalized() * std::min(movement.Length(), force_coming_speed);
	if (GetDistance(pos, playerPos) <= force_vacuum_radius) {
		AttachForce();
	}
}

void Force::ComingUpdate()
{
	auto& pos = GetPosition();
	const auto& playerPos = player_.lock()->GetPosition();
	pos += (playerPos - pos).Normalized() * force_coming_speed;
	if (GetDistance(pos, playerPos) <= force_vacuum_radius) {
		AttachForce();
	}
}

void Force::KickingUpdate()
{
	auto& pos = GetPosition();
	const auto& size = Application::GetInstance().GetWindowSize();
	pos += vel_;
	vel_ *= 0.97f;
	const float maxX = size.w - force_radius;
	if (pos.x <= force_radius || pos.x >= maxX || vel_.Length() < 0.1f) {
		pos.x = std::clamp(pos.x, force_radius, maxX);
		update_ = &Force::SeparatedUpdate;
	}
}

void Force::AttachForce()
{
	const auto& playerPos = player_.lock()->GetPosition();
	attachedOffset_.x = GetPosition().x < playerPos.x ? -attach_distance : attach_distance;
	update_ = &Force::AttachedUpdate;
	AttachedUpdate();
}

void Force::Draw()
{
	if (isDead_)return;
	auto& pos = GetPosition();
	int idx = (frame_ / force_anim_interval) % force_anim_num;
	DrawRectRotaGraph(pos.x, pos.y,
		idx * force_img_width, 0,
		force_img_width, force_img_height,
		force_img_scale, 0.0f,
		handle_, true);
	GetCollision()->Draw();
}

void Force::OnHit(const std::shared_ptr<Actor> actor)
{

}

void Force::Run()
{
	if (!isDead_)return;
	isDead_ = false;
	Update();
}

void Force::Action()
{
	if (isDead_)return;
	if (update_ == &Force::AttachedUpdate) {
		vel_ = attachedOffset_.Normalized() * force_kick_speed;
		update_ = &Force::KickingUpdate;
	}
	else if (update_ == &Force::SeparatedUpdate) {
		update_ = &Force::ComingUpdate;
	}
}

bool Force::IsBackAttached() const
{
	return !isDead_ && update_ == &Force::AttachedUpdate && attachedOffset_.x < 0.0f;
}
