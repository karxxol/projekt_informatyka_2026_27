#include "GameState.h"

void GameState::capture(const Paletka& p, const Pilka& b, const std::vector<Blok>& s)
{
    float palX = p.getX();
    float palY = p.getY();
    float pilX = b.getX();
    float pilY = b.getY();
    float pilVX = b.getVX();
    float pilVY = b.getVY();

    paddlePosition = {palX, palY};
    ballPosition = {pilX, pilY};
    ballVelocity = {pilVX, pilVY};

    blocks.clear();

    for(int i = 0; i < s.size(), )i++
    {
        Blok.getPosition().x;
        Blok.getPosition().y;
        Blok.getHP();
        blocks.emplace_back();
    }
    
}

bool saveToFIle(const std::string& savegame.txt)
{
    std::ofstream file(savegame.txt)
    

}