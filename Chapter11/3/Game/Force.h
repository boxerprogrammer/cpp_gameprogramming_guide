#pragma once
#include "Actor.h"
class Player;

// フォース(プレイヤーの前方もしくは後方でガードする)
class Force : public Actor
{
	int handle_;
	std::weak_ptr<Player> player_;
	int frame_ = 0;
	Vector2 attachedOffset_ = {};
	Vector2 vel_ = {};

	using Update_t = void (Force::*)();
	Update_t update_ = &Force::AttachedUpdate;
	void AttachedUpdate();
	void SeparatedUpdate();
	void ComingUpdate();
	void KickingUpdate();
	void AttachForce();

public:
	Force(int handle, std::weak_ptr<Player> player);
	void Update()override;
	void Draw()override;
	void OnHit(const std::shared_ptr<Actor> actor)override;
	void Run();
	void Action();
	bool IsBackAttached()const;
};
