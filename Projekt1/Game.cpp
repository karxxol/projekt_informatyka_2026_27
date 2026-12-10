#include "Game.h"
#include <iostream>

Game::Game()
{
    const float WIDTH = 800.f;
    const float HEIGHT = 600.f;
    sf::RenderWindow okno(sf::VideoMode({(unsigned)WIDTH, (unsigned)HEIGHT}), "okno");
    okno.setFramerateLimit(60);

    Paletka paletka(400.f, 550.f, 100.f, 15.f, 20.f);
    Pilka pilka(400.f, 300.f, 3.f, 3.f, 10.f);

    std::vector<Blok>bloki;
    const int ILOSC_KOLUMN = 6;
    const int ILOSC_WIERSZY = 7;
    const float ROZMIAR_BLOKU_Y = 25.f;
    const float ROZMIAR_BLOKU_X = (WIDTH - (ILOSC_KOLUMN + 1) * 2.f)/ILOSC_KOLUMN;

    for(int x = 0; x < ILOSC_KOLUMN; x++)
    {
        float posX = 2.f + x * (ROZMIAR_BLOKU_X + 2.f);

        for(int y = 0; y < ILOSC_WIERSZY; y++)
        {
            float posY = 50.f + y * (ROZMIAR_BLOKU_Y + 2.f);
            int L = (y < 1) ? 3:(y<3) ? 2:1;
            bloki.emplace_back(sf::Vector2f{posX, posY}, sf::Vector2f{ROZMIAR_BLOKU_X, ROZMIAR_BLOKU_Y}, L);
        }
    }

    bool idzLewo = false; // sterowanie klawiszami
    bool idzPrawo = false; // sterowanie klawiszami
}

void Game::run()
{
    while (okno.isOpen())
    {
        void processEvents()
    }
}

void Game::processEvents()
{
    while (const std::optional event = okno.pollEvent())
        {
            if (event->is<sf::Event::Closed>())
            {
                okno.close();
            }
        

            if (const auto* keyPressed = event->getIf<sf::Event::KeyPressed>()) // rozwiazanie  poruszanie sie z Gemini
            {
                if (keyPressed->code == sf::Keyboard::Key::A || keyPressed->code == sf::Keyboard::Key::Left)
                    idzLewo = true;
                if (keyPressed->code == sf::Keyboard::Key::D || keyPressed->code == sf::Keyboard::Key::Right)
                    idzPrawo = true;
            }

            if (const auto* keyReleased = event->getIf<sf::Event::KeyReleased>())
            {
                if (keyReleased->code == sf::Keyboard::Key::A || keyReleased->code == sf::Keyboard::Key::Left)
                    idzLewo = false;
                if (keyReleased->code == sf::Keyboard::Key::D || keyReleased->code == sf::Keyboard::Key::Right)
                    idzPrawo = false;
            }
        }

        if (idzLewo)
            paletka.przesunLewo();
        if (idzPrawo)
            paletka.przesunPrawo();


/*
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Scan::A))
        {
        paletka.przesunLewo();
        }

        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Scan::D))
        {
        paletka.przesunPrawo();
        }

nie dziala poruszanie sie przyciskami
*/

        
        pilka.przesun();
        pilka.granice();

        if(pilka.kolizjaPaletka(paletka))
        {
            std::cout<<"Odbicie od paletki\n";
        }

        if(pilka.getY() - pilka.getR() > HEIGHT)
        {
            std::cout<<"PRZEGRALES\n";
            okno.close();
        }

        void render()
    
}


void update(sf:: Time dt)
{

}

void render()
{
    okno.clear();

        for(int i = 0; i < bloki.size(); i++)
        {
            bloki[i].rysuj(okno);
        }

    paletka.rysuj(okno);
    pilka.rysuj(okno);
    okno.display();

}

