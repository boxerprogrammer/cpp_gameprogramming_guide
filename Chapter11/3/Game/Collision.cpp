#include "Collision.h"
#include"../Application.h"
#include<algorithm>

constexpr int out_screen_margin = 100;


namespace {
	float Cross(const Vector2& a, const Vector2& b)
	{
		return a.x * b.y - a.y * b.x;
	}

	bool IsHit(const Capsule& capsule, const Circle& circle)
	{
		const auto delta = circle.pos - capsule.pos;
		const auto projection = GetProjectionVector(delta, capsule.vec, true);
		return (delta - projection).Length() <= capsule.radius + circle.radius;
	}

	bool IsHit(const Capsule& a, const Capsule& b)
	{
		const auto delta = b.pos - a.pos;
		const float denominator = Cross(a.vec, b.vec);
		if (denominator != 0.0f) {
			const float t = Cross(delta, b.vec) / denominator;
			const float u = Cross(delta, a.vec) / denominator;
			if (t >= 0.0f && t <= 1.0f && u >= 0.0f && u <= 1.0f)return true;
		}

		// 線分が交差しない場合は、どちらかの端点が最短距離にある
		return IsHit(a, Circle{b.pos, b.radius}) ||
			IsHit(a, Circle{b.pos + b.vec, b.radius}) ||
			IsHit(b, Circle{a.pos, a.radius}) ||
			IsHit(b, Circle{a.pos + a.vec, a.radius});
	}

	bool IsHit(const Collision& a, const Collision& b, const Vector2& offsetA, const Vector2& offsetB)
	{
		if (a.GetType() == CollisionType::circle && b.GetType() == CollisionType::circle) {
			const auto& lhs = a.GetCircle();
			const auto& rhs = b.GetCircle();
			return GetDistance(lhs.pos + offsetA, rhs.pos + offsetB) <= lhs.radius + rhs.radius;
		}
		if (a.GetType() == CollisionType::circle) {
			return IsHit(b, a, offsetB, offsetA);
		}
		auto lhs = a.GetCapsule();
		lhs.pos += offsetA;
		if (b.GetType() == CollisionType::circle) {
			auto rhs = b.GetCircle();
			rhs.pos += offsetB;
			return IsHit(lhs, rhs);
		}
		auto rhs = b.GetCapsule();
		rhs.pos += offsetB;
		return IsHit(lhs, rhs);
	}
}

Collision::Collision(const Position2& pos, float radius)
{
	circle_.pos = pos;
	circle_.radius = radius;
}

Collision::Collision(const Position2& pos, const Vector2& vec, float radius):
	capsule_{pos,vec,radius},
	type_(CollisionType::capsule)
{

}

void Collision::SetOwner(std::shared_ptr<Actor> owner)
{
	owner_ = owner;
}

std::shared_ptr<Actor> Collision::GetOwner()
{
	if (owner_.expired()) {
		return nullptr;
	}
	return owner_.lock();
}

void Collision::SetCapsule(const Position2& pos, const Vector2& vec, float radius)
{
	type_ = CollisionType::capsule;
	capsule_.pos = pos;
	capsule_.vec = vec;
	capsule_.radius = radius;
}

Circle& Collision::GetCircle()
{
	return circle_;
}

const Circle& Collision::GetCircle() const
{
	return circle_;
}

Capsule& Collision::GetCapsule()
{
	return capsule_;
}

const Capsule& Collision::GetCapsule() const
{
	return capsule_;
}

CollisionType Collision::GetType() const
{
	return type_;
}

void Collision::Draw()
{
	if (type_ == CollisionType::circle) {
		circle_.Draw(0xaaffaa);
	}
	else {
		capsule_.Draw(0xaaffaa);
	}
	
}


bool IsHit(const Collision& colA, const Collision& colB)
{
	return IsHit(colA, colB, {}, {});
}

bool IsHit(const std::shared_ptr<Collision> colA, const std::shared_ptr<Collision> colB,
	const Vector2& offsetA, const Vector2& offsetB)
{
	return IsHit(*colA, *colB, offsetA, offsetB);
}

Vector2 GetOverlap(const std::shared_ptr<Collision> colA, const std::shared_ptr<Collision> colB)
{
	const auto& cA = colA->GetCircle();
	const auto& cB = colB->GetCircle();
	Vector2 BA = cA.pos - cB.pos;//B→Aのベクトル
	//めり込み量を計算
	float overlap=(cA.radius + cB.radius - BA.Length());
	return BA.Normalized() * overlap;
}

bool IsOutScreen(const Position2& pos)
{
	const auto& wsize = Application::GetInstance().GetWindowSize();
	return wsize.w + out_screen_margin < pos.x || //右の画面外
			pos.x < 0 - out_screen_margin || //左の画面外
			wsize.h + out_screen_margin < pos.y || //下の画面外
			pos.y < 0 - out_screen_margin; //上の画面外
	
}
