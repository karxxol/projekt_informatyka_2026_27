#include "Game.h"
#include <iostream>

Game::Game():
    m_czyPrzegrana(false),
    m_paletka(400.f, 550.f, 100.f, 15.f, 20.f),
    m_pilka(400.f, 300.f, 3.f, 3.f, 10.f)

{
    const int ILOSC_KOLUMN = 6;
    const int ILOSC_WIERSZY = 7;
    const float ROZMIAR_BLOKU_Y = 25.f;
    const float ROZMIAR_BLOKU_X = (WIDTH - (ILOSC_KOLUMN + 1) * 2.f)/ILOSC_KOLUMN;

    for(int y = 0; y < ILOSC_WIERSZY; y++)
    {
        float posY = 50.f + y * (ROZMIAR_BLOKU_Y + 2.f);
        int L = (y < 1) ? 3:(y<3) ? 2:1;
        for(int x = 0; x < ILOSC_KOLUMN; x++)
        {
            float posX = 2.f + x * (ROZMIAR_BLOKU_X + 2.f);
            m_bloki.emplace_back(sf::Vector2f{posX, posY}, sf::Vector2f{ROZMIAR_BLOKU_X, ROZMIAR_BLOKU_Y}, L);
        }
    }

}

bool Game::czyPrzegrana() const
{
    return m_czyPrzegrana;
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
        m_czyPrzegrana = true;
    }
}


void Game::render(sf::RenderTarget& target)
{
    for(int i = 0; i < m_bloki.size(); i++)
    {
        m_bloki[i].rysuj(target);
    }

    m_paletka.rysuj(target);
    m_pilka.rysuj(target);
}

Paletka& Game::getPaletka()
{
    return m_paletka;
}
Pilka& Game::getPilka()

{
    return m_pilka;
}
std::vector<Blok>& Game::getBloki()

{
    return m_bloki;
}

