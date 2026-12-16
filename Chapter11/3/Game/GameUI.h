#pragma once

#include<memory>
class Player;
/// <summary>
/// ゲーム中のUI
/// </summary>
class GameUI
{
private:
	int heart_;
	int heartBG_;
	int heartBorder_;
	std::weak_ptr<Player> player_;
	void DrawChargeGauge();
	void DrawScore();
	void DrawPlayerCount();
public:
	GameUI(std::weak_ptr<Player> player);
	void Draw();
};

