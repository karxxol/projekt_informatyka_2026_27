#pragma once
#include <SFML/Graphics.hpp>

class Paletka
{
private:
    float x;
    float y;
    float s; //szerokosc paletki
    float vx; // predkosc
    float h; //wysokosc paletki

    sf::RectangleShape paletka;
    
public:
    Paletka(float sx, float sy, float ss, float svx, float sh);

    float getX() const;
    float getY() const;
    float getS() const;
    float getH() const;

    void przesunLewo();
    void przesunPrawo();
    void granice();
    void rysuj(sf::RenderTarget &target);
    void update();
    void setPosition(sf::Vector2f pos);
};

