#include <SFML/Graphics.hpp>
#include <vector>
#include "Pilka.h"

class Game
{
private:
    sf::RenderWindow m_window;
    // sf:Clock m_deltaClock;
    Paletka m_paletka;
    Pilka m_pilka;
    std::vector<Blok>bloki;

    void processEvents();
    void update();
    void render();

public:
    Game();
    void run();
};

