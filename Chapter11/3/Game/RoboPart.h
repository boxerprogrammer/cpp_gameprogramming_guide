#pragma once
#include "Enemy.h"

class RoboPart : public Enemy
{
public:
	RoboPart(int handle, const Position2& pos, std::weak_ptr<Player> player,
			std::shared_ptr<EffectFactory> ef, std::shared_ptr<BulletFactory> bf);
	void Update()override;
	void Draw()override;
	void SetCapsule(const Capsule& capsule);
};
