#pragma once
#include "Enemy.h"
/// <summary>
/// 岩オブジェクト(破壊不能)
/// </summary>
class RockActor :
    public Enemy
{
private:
    Vector2 vel_;//岩の速度
    float angle_ = 0.0f;//回転角度
public:
    RockActor(int handle, const Position2& pos, std::weak_ptr<Player> player, std::shared_ptr<EffectFactory> ef, std::shared_ptr<BulletFactory> bf);
    void Update()override;
    void Draw()override;
    void OnHit(std::shared_ptr<Actor> actor)override;
};

