#include <SFML/Graphics.hpp>
#include <vector>
#include "Pilka.h"
#pragma once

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
};

