#pragma once
#include <SFML/Graphics.hpp>
#include <vector>
#include <iostream>
#include "Pilka.h"

class Game
{
private:
    const float WIDTH = 800.f;
    const float HEIGHT = 600.f;
    Paletka m_paletka;
    Pilka m_pilka;
    std::vector<Blok> m_bloki;
    bool m_czyPrzegrana;
public:
    Game();
    void update(sf::Time dt);
    void render(sf::RenderTarget& target);
    bool czyPrzegrana() const;
    Paletka& getPaletka();
    Pilka& getPilka();
    std::vector<Blok>& getBloki();
};

