#include "Game.h"
#include <iostream>

Game::Game():

    m_window(sf::VideoMode({(unsigned)WIDTH, (unsigned)HEIGHT}), "okno"),
    m_paletka(400.f, 550.f, 100.f, 15.f, 20.f),
    m_pilka(400.f, 300.f, 3.f, 3.f, 10.f)

{
    m_window.setFramerateLimit(60);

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
            m_bloki.emplace_back(sf::Vector2f{posX, posY}, sf::Vector2f{ROZMIAR_BLOKU_X, ROZMIAR_BLOKU_Y}, L);
        }
    }

}

void Game::run()
{
    while (m_window.isOpen())
    {
        sf::Time dt = m_deltaClock.restart();
        processEvents();
        update(dt);
        render();
    }
}

void Game::processEvents()
{
    while (const std::optional event = m_window.pollEvent())
    {
        if (event->is<sf::Event::Closed>())
        {    
            m_window.close();
        }

        if (const auto* keyPressed = event->getIf<sf::Event::KeyPressed>()) // rozwiazanie  poruszanie sie z Gemini
        {
            if (keyPressed->code == sf::Keyboard::Key::A || keyPressed->code == sf::Keyboard::Key::Left)
                    m_paletka.idzLewo = true;
            if (keyPressed->code == sf::Keyboard::Key::D || keyPressed->code == sf::Keyboard::Key::Right)
                    m_paletka.idzPrawo = true;
        }

        if (const auto* keyReleased = event->getIf<sf::Event::KeyReleased>())
        {
            if (keyReleased->code == sf::Keyboard::Key::A || keyReleased->code == sf::Keyboard::Key::Left)
                    m_paletka.idzLewo = false;
            if (keyReleased->code == sf::Keyboard::Key::D || keyReleased->code == sf::Keyboard::Key::Right)
                    m_paletka.idzPrawo = false;
        }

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
    }
}

void Game::update(sf::Time dt)
{
    m_paletka.update();
    m_pilka.update();

    for(int i = 0; i < m_bloki.size(); i++)
    {
        if(m_pilka.kolizjaBlok(m_bloki[i]) == true)
        {
            m_bloki[i].trafienie();

            if(m_bloki[i].czyZniszczony() == true)
            {
                m_bloki.erase(m_bloki.begin() + i);
            }
        break;
        }
    }

    if(m_pilka.kolizjaPaletka(m_paletka))
    {
        std::cout<<"Odbicie od paletki\n";
    }

    if(m_pilka.getY() - m_pilka.getR() > HEIGHT)
    {
        std::cout<<"PRZEGRALES\n";
        m_window.close();
    }
}


void Game::render()
{
    m_window.clear();

    for(int i = 0; i < m_bloki.size(); i++)
    {
        m_bloki[i].rysuj(m_window);
    }

    m_paletka.rysuj(m_window);
    m_pilka.rysuj(m_window);
    m_window.display();

}

