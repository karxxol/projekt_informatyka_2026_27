#include "Paletka.h"

float Paletka::getH() const
{
    return h;
}

float Paletka::getS() const
{
    return s;
}

float Paletka::getX() const
{
    return x;
}

float Paletka::getY() const
{
    return y;
}

Paletka::Paletka(float sx, float sy, float ss, float svx, float sh)
{
    if (sx >= 0)
        x = sx;
    else
        x = 320;

    y = sy;
    s = ss;
    vx = svx;
    h = sh;

    paletka.setSize({s, h});
    paletka.setOrigin({s / 2.f, h / 2.f});
    paletka.setPosition({x, y});
    paletka.setFillColor(sf::Color::Green);
}

void Paletka::przesunLewo()
{
    x = x - vx;
    granice();
    paletka.setPosition({x, y});
}

void Paletka::przesunPrawo()
{
    x = x + vx;
    granice();
    paletka.setPosition({x, y});
}

void Paletka::granice()
{
    if (x - s / 2.f < 0.f)
        x = s / 2.f;

    if (x + s / 2.f > 800.f)
        x = 800.f - s / 2.f;
}

void Paletka::rysuj(sf::RenderTarget &target)
{
    target.draw(paletka);
}

void Paletka::update()
{
    if(sf::Keyboard::isKeyPressed(sf::Keyboard::Scan::A) || sf::Keyboard::isKeyPressed(sf::Keyboard::Scan::Left))
    {
        przesunLewo();
    }

    if(sf::Keyboard::isKeyPressed(sf::Keyboard::Scan::D) || sf::Keyboard::isKeyPressed(sf::Keyboard::Scan::Right))
    {
        przesunPrawo();
    }
}

void Paletka::setPosition(sf::Vector2f pos)
{
    x = pos.x;
    y = pos.y;
    paletka.setPosition({x, y});
}
