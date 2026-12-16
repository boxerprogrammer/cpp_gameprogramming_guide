#include "GameUI.h"
#include<DxLib.h>
#include"Player.h"
#include"../Application.h"
#include"../FileLoader.h"
#include"../GameState.h"

constexpr int gui_margin = 20;
constexpr int max_player_count = 8;
constexpr int heart_width = 17;
constexpr int heart_height = 17;
constexpr float heart_img_scale = 1.5f;
GameUI::GameUI(std::weak_ptr<Player> player):player_(player)
{
	auto loader = Application::GetInstance().GetLoader();
	heart_=loader->LoadGraph(L"img/Common/heart.png");
	heartBG_ = loader->LoadGraph(L"img/Common/heart_bg.png");
	heartBorder_ = loader->LoadGraph(L"img/Common/heart_bd.png");
}

void GameUI::DrawChargeGauge()
{
	const auto& wsize = Application::GetInstance().GetWindowSize();
	//簡易版のゲージを表示
	constexpr int charge_gauge_left = 300;
	constexpr int charge_gauge_width = 300;
	constexpr int charge_gauge_height = 20;
	if (player_.expired())return;
	const float chargeRate = player_.lock()->GetChargingRate();
	//チャージゲージ本体
	DrawBox(gui_margin+ charge_gauge_left, wsize.h - gui_margin - charge_gauge_height,
		gui_margin + charge_gauge_left+ charge_gauge_width * chargeRate, wsize.h - gui_margin,
		0xaaaaff, true);

	//チャージゲージ枠
	DrawBox(gui_margin+ charge_gauge_left, wsize.h - gui_margin - charge_gauge_height,
		gui_margin + charge_gauge_left+charge_gauge_width, wsize.h - gui_margin,
		0xffffff, false, 2);

}

void GameUI::DrawScore()
{
	auto& app = Application::GetInstance();
	auto gameState = app.GetGameState();
	constexpr int highscore_offset_left = 300;
	DrawFormatString(gui_margin+1, gui_margin+1, 0x000000, L"SCORE:%d", gameState->GetScore());
	DrawFormatString(gui_margin, gui_margin, 0xffffff, L"SCORE:%d", gameState->GetScore());


	DrawFormatString(gui_margin + highscore_offset_left + 1, gui_margin + 1, 0x000000, L"HISCORE:%d", gameState->GetHighScore());
	DrawFormatString(gui_margin + highscore_offset_left, gui_margin, 0xffffff, L"HISCORE:%d", gameState->GetHighScore());
}

void GameUI::DrawPlayerCount()
{
	auto& app = Application::GetInstance();
	const auto& wsize = app.GetWindowSize();
	auto gameState = app.GetGameState();
	int x = gui_margin + heart_width / 2 * heart_img_scale;
	int y = wsize.h - gui_margin-heart_height/2*heart_img_scale;
	for (int i = 0;i < max_player_count;++i) {
		if (i >= gameState->GetPlayerCount()) {
			DrawRotaGraph(x, y, heart_img_scale, 0.0f, heartBG_, true);
		}
		else {
			DrawRotaGraph(x, y, heart_img_scale, 0.0f, heart_, true);
		}

		DrawRotaGraph(x, y, heart_img_scale, 0.0f, heartBorder_, true);
		x += heart_width * heart_img_scale;
	}
}


void GameUI::Draw()
{
	DrawScore();
	DrawPlayerCount();
	DrawChargeGauge();
}
