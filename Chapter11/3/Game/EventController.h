#pragma once
#include<list>
#include<memory>
#include"EventActor.h"

class GameScene;

class EventController : public std::enable_shared_from_this<EventController>
{
	std::list<std::shared_ptr<EventActor>> events_;
	std::weak_ptr<GameScene> gameScene_;

public:
	explicit EventController(std::weak_ptr<GameScene> gs);
	void Create(const Position2& pos, EventType type);
	void Update();
	bool HasActiveEvents()const;
};
