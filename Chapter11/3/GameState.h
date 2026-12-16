#pragma once
class GameState
{
private:
	int score_=0;
	int highScore_ = 0;
	int playerCount_ = 5;
public:
	void AddScore(int score);
	void Reset();
	void KillPlayer();
	int GetPlayerCount()const;
	int GetScore()const;
	int GetHighScore()const;
};

