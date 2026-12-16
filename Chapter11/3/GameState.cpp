#include "GameState.h"
#include<algorithm>

constexpr int default_player_count = 5;

void GameState::AddScore(int score)
{
    score_ += score;
    highScore_ = std::max(highScore_, score_);
}

void GameState::Reset()
{
    score_ = 0;
    playerCount_ = default_player_count;
}

void GameState::KillPlayer()
{
    playerCount_ = std::max(0, playerCount_ - 1);
}

int GameState::GetPlayerCount() const
{
    return playerCount_;
}

int GameState::GetScore() const
{
    return score_;
}

int GameState::GetHighScore() const
{
    return highScore_;
}
