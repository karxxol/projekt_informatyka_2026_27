#include <SFML/Graphics.hpp>
#include <vector>
#include "Pilka.h"

class Game
{
private:
    const float WIDTH = 800.f;
    const float HEIGHT = 600.f;

    sf::RenderWindow m_window;
    sf::Clock m_deltaClock;
    Paletka m_paletka;
    Pilka m_pilka;
    std::vector<Blok> m_bloki;

    void processEvents();
    void update(sf::Time dt);
    void render();

public:
    Game();
    void run();
};

