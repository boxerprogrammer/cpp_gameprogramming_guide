#pragma once
#include "EventActor.h"

class EnemyFactory;
class RoboPart;

class RoboEvent : public EventActor
{
	std::shared_ptr<RoboPart> body_;
	std::shared_ptr<RoboPart> rightThigh_;

public:
	RoboEvent(const Position2& pos, EnemyFactory& enemies);
	void Update()override;
};
