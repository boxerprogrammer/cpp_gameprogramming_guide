#include "VolcanoEvent.h"
#include "EnemyFactory.h"
#include "Stage.h"
#include "../Application.h"
#include "../FileLoader.h"
#include "../Scene/GameScene.h"
#include<DxLib.h>

constexpr int volcano_event_interval = 600;

VolcanoEvent::VolcanoEvent(const Position2& pos, const std::shared_ptr<GameScene>& gs) :
	EventActor(pos), gameScene_(gs), initialX_(pos.x),
	initialScroll_(gs->GetStage()->GetCurrentScroll())
{
	isActivated_ = false;
	se_ = Application::GetInstance().GetLoader()->LoadSound(L"sound/se/chiiwa.wav");
}

void VolcanoEvent::Update()
{
	if (!isActivated_)return;
	auto scene = gameScene_.lock();
	if (!scene)return;

	auto& pos = GetPosition();
	pos.x = initialX_ + initialScroll_ - scene->GetStage()->GetCurrentScroll();
	if (frame_ % 10 == 0) {
		scene->GetEnemyFactory()->CreateEnemy(pos, EnemyType::rock);
	}
	if (frame_ % 30 == 0) {
		PlaySoundMem(se_, DX_PLAYTYPE_BACK);
	}
	if (++frame_ >= volcano_event_interval) {
		isDead_ = true;
	}
}
