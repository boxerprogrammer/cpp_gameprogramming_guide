#pragma once
#include "Actor.h"

enum class EventType {
	none,
	stop,
	volcano,
	robo,
	boss
};

class EventActor : public Actor
{
protected:
	bool isActivated_ = true;

public:
	explicit EventActor(const Position2& pos);
	void Draw()override {}
	void OnHit(std::shared_ptr<Actor>)override {}
	void Activate();
	bool IsActivated()const;
};
