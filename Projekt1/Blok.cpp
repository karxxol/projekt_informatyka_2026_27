#include "Blok.h"
#pragma once

const std::array<sf::Color, 4> Blok::m_colorLUT = 
{
    sf::Color::Transparent, // L = 0
    sf::Color::Red,         // L = 1
    sf::Color::Yellow,      // L = 2
    sf::Color::Blue         // L = 3
    
};

Blok::Blok(sf::Vector2f startPos, sf::Vector2f rozmiar, int L):
m_HP(L),
m_czyZniszczony(false)
{
    this->setPosition(startPos);
    this->setSize(rozmiar);
    this->setOutlineThickness(2.f);
    this->setOutlineColor(sf::Color::Black);
    this->zmianaKoloru();
}

void Blok::trafienie()
{
    if(m_czyZniszczony == true)
    {
        return;
    }

    if(m_czyZniszczony == false)
    {
        m_HP = m_HP - 1;
        this->zmianaKoloru();
    }

    if(m_HP <= 0)
    {
        m_czyZniszczony = true;
    }
}

void Blok::zmianaKoloru()
{
    if(m_HP >= 0 && m_HP <= 3)
    {
        this->setFillColor(m_colorLUT[m_HP]);
    }
}

bool Blok::czyZniszczony() const
{
    return m_czyZniszczony;
}

void Blok::rysuj(sf::RenderTarget &target) const
{
    if(m_czyZniszczony == false)
    {
        target.draw(*this);
    }
}

int Blok::getHP() const
{
    return m_HP;
}