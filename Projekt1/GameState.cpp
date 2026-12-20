#include "GameState.h"
#pragma once

void GameState::capture(const Paletka& p, const Pilka& b, const std::vector<Blok>& s)
{
    float palX = p.getX();
    float palY = p.getY();
    float pilX = b.getX();
    float pilY = b.getY();
    float pilVX = b.getVX();
    float pilVY = b.getVY();
    float blokX = s.getPosition().x;
    float blokY = s.getPosition().y;
    int HP = s.getHP();

    paddlePosition = {palX, palY};
    ballPosition = {pilX, pilY};
    ballVelocity = {pilVX, pilVY};

    for
        blocks.emplace_back(blokX, blokY, HP);
    
}

bool saveToFIle(const std::string& savegame.txt)
{
    std::ofstream file(savegame.txt)
    

}