#pragma once
#include <SFML/Graphics.hpp>
#include "Paletka.h"
#include "Blok.h"

class Pilka
{
private:
    float x;
    float y;
    float vx;
    float vy;
    float r; // promien

    sf::CircleShape pilka;

public:
    Pilka(float sx, float sy, float svx, float svy, float sr);

    float getX() const;
    float getY() const;
    float getVX() const;
    float getVY() const;
    float getR() const;

    void przesun();
    void rysuj(sf::RenderTarget &target);
    void odbijX();
    void odbijY();
    void granice();
    void update();
    void reset(sf::Vector2f pos, sf::Vector2f vel);

    bool kolizjaPaletka(const Paletka& p);
    bool kolizjaBlok(const Blok& b);
};


