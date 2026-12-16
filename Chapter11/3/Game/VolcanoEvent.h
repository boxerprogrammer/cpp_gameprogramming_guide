#pragma once
#include "EventActor.h"

class GameScene;

class VolcanoEvent : public EventActor
{
	std::weak_ptr<GameScene> gameScene_;
	float initialX_;
	int initialScroll_;
	int frame_ = 0;
	int se_ = -1;

public:
	VolcanoEvent(const Position2& pos, const std::shared_ptr<GameScene>& gs);
	void Update()override;
};
