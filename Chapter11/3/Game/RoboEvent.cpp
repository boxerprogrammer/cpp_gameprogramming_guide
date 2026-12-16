#include "RoboEvent.h"
#include "EnemyFactory.h"
#include "RoboPart.h"

constexpr float body_length = 300.0f;
constexpr float body_radius = 50.0f;
constexpr float leg_length = 100.0f;
constexpr float leg_radius = 20.0f;
constexpr float leg_bias = 20.0f;

RoboEvent::RoboEvent(const Position2& pos, EnemyFactory& enemies) : EventActor(pos)
{
	const Vector2 bodyVector = {body_length, 0.0f};
	body_ = std::static_pointer_cast<RoboPart>(enemies.CreateEnemy(pos, EnemyType::robo_parts));
	body_->SetCapsule({pos, bodyVector, body_radius});

	const Position2 thighPos = pos + bodyVector;
	rightThigh_ = std::static_pointer_cast<RoboPart>(enemies.CreateEnemy(thighPos, EnemyType::robo_parts));
	const Vector2 thighVector = Vector2(leg_bias, leg_length).Normalized() * leg_length;
	rightThigh_->SetCapsule({thighPos, thighVector, leg_radius});
}

void RoboEvent::Update()
{
	isDead_ = body_->IsDead() && rightThigh_->IsDead();
}
