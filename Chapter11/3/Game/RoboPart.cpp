#include "RoboPart.h"
#include<algorithm>

RoboPart::RoboPart(int handle, const Position2& pos, std::weak_ptr<Player> player,
		std::shared_ptr<EffectFactory> ef, std::shared_ptr<BulletFactory> bf) :
	Enemy(handle, pos, 32.0f, player, ef, bf)
{
}

void RoboPart::Update()
{
	auto& capsule = coll_->GetCapsule();
	capsule.pos.x -= 2.0f;
	if (std::max(capsule.pos.x, capsule.pos.x + capsule.vec.x) + capsule.radius < 0.0f) {
		isDead_ = true;
	}
}

void RoboPart::Draw()
{
	coll_->GetCapsule().Draw(0xff0000);
}

void RoboPart::SetCapsule(const Capsule& capsule)
{
	coll_->SetCapsule(capsule.pos, capsule.vec, capsule.radius);
}
