#include "StopEvent.h"
#include "EventController.h"
#include "../Scene/GameScene.h"

StopEvent::StopEvent(const Position2& pos, std::weak_ptr<GameScene> gs,
					std::weak_ptr<EventController> controller) :
	EventActor(pos), gameScene_(gs), controller_(controller)
{
	isActivated_ = false;
}

void StopEvent::Update()
{
	auto controller = controller_.lock();
	if (!controller || controller->HasActiveEvents())return;

	if (auto scene = gameScene_.lock()) {
		scene->ResumeScroll();
	}
	isDead_ = true;
}
