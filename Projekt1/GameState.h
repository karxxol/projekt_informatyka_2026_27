#include <SFML/Window.hpp>
#include <vector>
#include "Game.h"
#pragma once

struct BlockData
{
    float x, y;
    int hp;
};

class GameState
{
    private:
    sf::Vector2f paddlePosition;
    sf::Vector2f ballPosition;
    sf::Vector2f ballVelocity;
    std::vector<BlockData> blocks;

    public:
    void capture(const Paletka& p, const Pilka& b, const std::vector<Blok>& s);
};