#include "EnemyFactory.h"
#include"Enemy.h"
#include"Zako.h"
#include"ItemBringer.h"
#include"Gunner.h"
#include"RockActor.h"
#include"RoboPart.h"
#include"../Application.h"
#include"../FileLoader.h"

#include<algorithm>

EnemyFactory::EnemyFactory(std::weak_ptr<Player> player,
                            std::shared_ptr<EffectFactory> effectFactory,
                            std::shared_ptr<BulletFactory> bulletFactory,
                            std::shared_ptr<ItemFactory> itemFactory,
                            std::weak_ptr<GameScene> gameScene):
    player_(player),
    effectFactory_(effectFactory),
    bulletFactory_(bulletFactory),
    itemFactory_(itemFactory),
    gameScene_(gameScene)
{
    auto loader = Application::GetInstance().GetLoader();
    enemyImgs_.push_back(-1);
    enemyImgs_.push_back(loader->LoadGraph(L"img/Actor/zako.png",AssetType::temporary));
    enemyImgs_.push_back(loader->LoadGraph(L"img/Actor/bringer.png", AssetType::temporary));
    enemyImgs_.push_back(loader->LoadGraph(L"img/Actor/gunner.png", AssetType::temporary));
    enemyImgs_.push_back(loader->LoadGraph(L"img/Actor/asteroid.png", AssetType::temporary));
    enemyImgs_.push_back(-1);//ロボパーツ

    createFuncs_.push_back([](int, const Position2&, EnemyType) {return std::shared_ptr<Enemy>();});
    createFuncs_.push_back([this](int handle,const Position2& pos, EnemyType type) {
        return std::make_shared<Zako>(handle, pos, player_, effectFactory_, bulletFactory_);
        });
    createFuncs_.push_back([this](int handle, const Position2& pos, EnemyType type) {
        return std::make_shared<ItemBringer>
            (handle, pos, player_, effectFactory_, bulletFactory_,gameScene_,itemFactory_);
        });
    createFuncs_.push_back([this](int handle, const Position2& pos, EnemyType type) {
        return std::make_shared<Gunner>(handle, pos, player_, effectFactory_, bulletFactory_,gameScene_);
        });
    createFuncs_.push_back([this](int handle, const Position2& pos, EnemyType type) {
        return std::make_shared<RockActor>(handle, pos, player_, effectFactory_, bulletFactory_);
        });
    createFuncs_.push_back([this](int handle, const Position2& pos, EnemyType type) {
        return std::make_shared<RoboPart>(handle, pos, player_, effectFactory_, bulletFactory_);
        });
}


void EnemyFactory::Update()
{
    for (auto& enemy : enemies_) {
        enemy->Update();
    }
    std::erase_if(enemies_,
        [](const auto& enemy) {
            return enemy->IsDead();
        });
}

void EnemyFactory::Draw()
{
    for (auto& enemy : enemies_) {
        enemy->Draw();
    }
}

std::shared_ptr<Enemy> EnemyFactory::CreateEnemy(const Position2& pos, EnemyType type)
{
    int enemyTypeIdx = static_cast<int>(type);
    if (type == EnemyType::none || enemyTypeIdx < 0 || enemyTypeIdx >= static_cast<int>(createFuncs_.size())) {
        return {};
    }
    auto enemy = createFuncs_[enemyTypeIdx](enemyImgs_[enemyTypeIdx], pos, type);
    enemy->Init();
    enemies_.push_back(enemy);
    return enemy;
}

EnemyFactory::Enemies_t& EnemyFactory::GetEnemies()
{
    return enemies_;
}
