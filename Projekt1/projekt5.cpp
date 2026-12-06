#include <iostream>
#include <optional>
#include <SFML/Graphics.hpp>
#include <SFML/Window.hpp>
#include <array>

class Paletka1
{
private:
    float x;
    float y;
    float s;
    float vx;
    float h;

    sf::RectangleShape paletka;

public:
    Paletka1(float sx, float sy, float ss, float svx, float sh);

    void przesunLewo();
    void przesunPrawo();
    void granice();
    void rysuj(sf::RenderWindow& okno);
};

Paletka1::Paletka1(float sx, float sy, float ss, float svx, float sh)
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

void Paletka1::przesunLewo()
{
    x = x - vx;
    granice();
    paletka.setPosition({x, y});
}

void Paletka1::przesunPrawo()
{
    x = x + vx;
    granice();
    paletka.setPosition({x, y});
}

void Paletka1::granice()
{
    if (x - s / 2.f < 0.f)
        x = s / 2.f;

    if (x + s / 2.f > 800.f)
        x = 800.f - s / 2.f;
}

void Paletka1::rysuj(sf::RenderWindow& okno)
{
    okno.draw(paletka);
}

class Pilka1
{
private:
    float x;
    float y;
    float vx;
    float vy;
    float r;

    sf::CircleShape pilka;

public:
    Pilka1(float sx, float sy, float svx, float svy, float sr);

    void przesun();
    void rysuj(sf::RenderWindow& okno);
    void odbijX();
    void odbijY();
    void granice();
};

Pilka1::Pilka1(float sx, float sy, float svx, float svy, float sr)
{
    if (sx >= 0)
        x = sx;
    else
        x = 100;

    if (sy >= 0)
        y = sy;
    else
        y = 100;

    vx = svx;
    vy = svy;
    r = sr;

    pilka.setRadius(r);
    pilka.setOrigin({r, r});
    pilka.setFillColor(sf::Color::Yellow);
    pilka.setPosition({x, y});
}

void Pilka1::przesun()
{
    x = x + vx;
    y = y + vy;
    pilka.setPosition({x, y});
}

void Pilka1::rysuj(sf::RenderWindow& okno)
{
    okno.draw(pilka);
}

void Pilka1::odbijX()
{
    vx = -vx;
}

void Pilka1::odbijY()
{
    vy = -vy;
}

void Pilka1::granice()
{
    if(x - r <= 0.f)
    {
        x = r;
        odbijX();
    }

    if(x + r >= 800)
    {
        x = 800 - r;
        odbijX();
    }

    if(y - r <= 0.f)
    {
        y = r;
        odbijY();
    }

    if(y + r >= 600)
    {
        y = 600 - r;
        odbijY();
    }
}
/*
const std::array<sf::Color, 4> Stone::m_colorLUT = {
    sf::Color::Transparent, 
    sf::Color::Red,         
    sf::Color::Yellow,      
    sf::Color::Blue         
};

class Bloki : public sf::RectangleShape
{
    private:
        int m_HP;
        bool m_czyZniszczony;
        static const std::array<sf::Color, 4> m_colorLUT;

    public:

};

Bloki(sf::Vector2f startPos, sf::Vector2f rozmiar, int L)
{
    
    this->setPosition(startPos{20.f, 100.f});
    this->setSize(rozmiar{60.f, 10.f});


    Bloki.czyZniszczony();
    Bloki.zmianaKoloru();
    Bloki.trafienie();
    Bloki.zmianaKoloru();
}

void Bloki::trafienie()
{

    if(HP = 3)
    {
        HP = HP - 1;
    }
    if(HP = 2)
    {
        HP = HP - 1;
    }
    if(HP = 1)
    {
        HP = HP - 1;
    }
}

void Bloki::zmianaKoloru()
{

    if(HP = 3)
    {
        this->setFillColor(Blue)
    }

    if(HP =2)
    {
        this->setFillColor(Yellow)
    }

    if(HP = 1)
    {
        this->setFillColor(Red)
    }

    if(HP = 0)
    {
        this->setFillColor(Transparent)
    }
}

bool Bloki::czyZniszczony()
{
    if(HP > 0)
    {
        czyZniszczony = false;
    }

    if(HP <= 0)
    {
        czyZniczony = true;
    }
}

void rysuj(sf::RenderTarget &target) const
{
    if(czyZniszczony = false;)
    {

    }
}

*/

int main()
{
    sf::RenderWindow okno(sf::VideoMode({800, 600}), "okno");
    okno.setFramerateLimit(60);

    Paletka1 paletka(400.f, 550.f, 100.f, 15.f, 20.f);
    Pilka1 pilka(400.f, 300.f, 3.f, 3.f, 10.f);

    while (okno.isOpen())
    {
        while (const std::optional event = okno.pollEvent())
        {
            if (event->is<sf::Event::Closed>())
            {
                okno.close();
            }

        if (const sf::Event::KeyPressed* keyPressed = event->getIf<sf::Event::KeyPressed>())
        {
            if (keyPressed->code == sf::Keyboard::Key::A)
            paletka.przesunLewo();

            if (keyPressed->code == sf::Keyboard::Key::D)
            paletka.przesunPrawo();
        }

        }

        pilka.przesun();
        pilka.granice();
        okno.clear();
        paletka.rysuj(okno);
        pilka.rysuj(okno);
        okno.display();
    }

    return 0;
}
