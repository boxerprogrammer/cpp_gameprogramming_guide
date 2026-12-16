#include "EventActor.h"

EventActor::EventActor(const Position2& pos) : Actor(pos, 0.0f)
{
	type_ = ActorType::event;
}

void EventActor::Activate()
{
	isActivated_ = true;
}

bool EventActor::IsActivated() const
{
	return isActivated_;
}
