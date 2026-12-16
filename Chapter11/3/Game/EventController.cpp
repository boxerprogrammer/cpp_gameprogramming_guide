#include "EventController.h"
#include "StopEvent.h"
#include "VolcanoEvent.h"
#include "RoboEvent.h"
#include "../Scene/GameScene.h"
#include<algorithm>

EventController::EventController(std::weak_ptr<GameScene> gs) : gameScene_(gs)
{
}

void EventController::Create(const Position2& pos, EventType type)
{
	auto scene = gameScene_.lock();
	if (!scene)return;

	switch (type) {
	case EventType::stop:
		scene->PauseScroll();
		for (const auto& event : events_) {
			event->Activate();
		}
		events_.push_back(std::make_shared<StopEvent>(pos, scene, shared_from_this()));
		break;
	case EventType::volcano:
		events_.push_back(std::make_shared<VolcanoEvent>(pos, scene));
		break;
	case EventType::robo:
		events_.push_back(std::make_shared<RoboEvent>(pos, *scene->GetEnemyFactory()));
		break;
	default:
		break;
	}
}

void EventController::Update()
{
	for (const auto& event : events_) {
		event->Update();
	}
	std::erase_if(events_, [](const auto& event) { return event->IsDead(); });
}

bool EventController::HasActiveEvents() const
{
	return std::any_of(events_.begin(), events_.end(), [](const auto& event) {
		return event->IsActivated() && !event->IsDead();
	});
}
