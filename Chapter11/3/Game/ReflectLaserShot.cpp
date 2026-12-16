#include "ReflectLaserShot.h"
#include"../Scene/GameScene.h"
#include"ShotFactory.h"
#include<algorithm>
#include<DxLib.h>
#include"Collision.h"
constexpr float grow_per_frame = 8.0f;
constexpr float hit_radius = 3.0f;
constexpr float max_length = 100.0f;
constexpr float shot_speed = 8.0f;
void ReflectLaserShot::NormalUpdate()
{
	auto& pos = GetPosition();
	pos += vel_;
	length_ = std::min(length_+grow_per_frame, max_length);
	coll_->SetCapsule(pos, -vel_.Normalized() * length_, hit_radius);
	if (IsOutScreen(pos)) {
		isDead_ = true;
	}
}
void ReflectLaserShot::ReflectUpdate()
{
	length_ = std::max(0.0f, length_ - grow_per_frame);
	coll_->SetCapsule(GetPosition(), -vel_.Normalized() * length_, hit_radius);
	if (length_ == 0.0f) {
		isDead_ = true;
	}
}
ReflectLaserShot::ReflectLaserShot(int handle, const Position2& pos, const Vector2& vec,std::weak_ptr<GameScene> gs,
	int reflectionsLeft) :
	Shot(handle,pos,hit_radius),
	reflectionsLeft_(reflectionsLeft),
	gameScene_(gs)
{
	coll_->SetCapsule(pos, -vec * length_, hit_radius);
	vel_ = vec * shot_speed;
}

void ReflectLaserShot::Update()
{
	(this->*update_)();
}

void ReflectLaserShot::Draw()
{
	auto& cap = GetCollision()->GetCapsule();
	const auto& posA = cap.pos;
	const auto posB = posA + cap.vec;
	DrawLineAA(posA.x, posA.y, posB.x, posB.y, 0x88ff88, hit_radius);
}

void ReflectLaserShot::OnHit(std::shared_ptr<Actor> actor)
{
	if (!actor) {
		return;
	}
	if (actor->GetActorType() == ActorType::enemy) {
		--life_;
	}
	if (life_ < 0) {
		isDead_=true;
	}
}
void ReflectLaserShot::OnHit(std::shared_ptr<Collision> collision)
{
	if (!collision || collision->GetType() != CollisionType::circle ||
		update_ == &ReflectLaserShot::ReflectUpdate || length_ == 0.0f) {
		return;
	}

	auto& capsule = coll_->GetCapsule();
	const auto lineStart = capsule.pos + capsule.vec;
	const auto lineVec = -capsule.vec;
	auto circle = collision->GetCircle();
	if (Dot(vel_, circle.pos - capsule.pos) <= 0.0f)return;

	// レーザーの半径を加え、カプセルの衝突判定と交点を合わせる
	circle.radius += hit_radius;
	Vector2 normal = {};
	const float distance = GetIntersectionDistance(lineStart, lineVec, circle, normal);
	if (distance < 0.0f)return;

	capsule.pos = lineStart + lineVec.Normalized() * distance;
	length_ = distance;
	capsule.vec = lineStart - capsule.pos;
	update_ = &ReflectLaserShot::ReflectUpdate;
	if (reflectionsLeft_ > 0) {
		if (auto scene = gameScene_.lock()) {
			const auto direction = GetReflectionVector(lineVec, normal).Normalized();
			scene->GetShotFactory()->Fire(capsule.pos, ShotType::re_reflect_laser, direction, reflectionsLeft_ - 1);
		}
	}
}
