#pragma once
#include <SFML/Window.hpp>
#include <vector>
#include <string>
#include <fstream>
#include "Game.h"

struct BlockData
{
    float x, y;
    int hp;

    BlockData(float sx, float sy, int shp)
    {
        x = sx;
        y = sy;
        hp = shp;
    }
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
    bool saveToFile(const std::string& filename);
    bool loadFromFile(const std::string& filename);
    void apply(Paletka& p, Pilka& b, std::vector<Blok>& bloki);
};