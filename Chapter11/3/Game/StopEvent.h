#pragma once
#include "EventActor.h"

class GameScene;
class EventController;

class StopEvent : public EventActor
{
	std::weak_ptr<GameScene> gameScene_;
	std::weak_ptr<EventController> controller_;

public:
	StopEvent(const Position2& pos, std::weak_ptr<GameScene> gs,
				std::weak_ptr<EventController> controller);
	void Update()override;
};
