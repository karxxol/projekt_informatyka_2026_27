#include "Pilka.h"

bool Pilka::kolizjaPaletka(const Paletka& p)
{
    float palX = p.getX();
    float palY = p.getY();
    float palS = p.getS();
    float palH = p.getH();

    if(x + r >= palX - palS/2 && x - r <= palX + palS/2 && y + r >= palY - palH/2 && y - r < palY + palH/2)
    {
        vy = -std::abs(vy);
        y = (palY - palH/2) - r;
        pilka.setPosition({x,y});
        return true;
    }

    return false;

}


bool Pilka::kolizjaBlok(const Blok& b)
{
    if(b.czyZniszczony() == true)
    {
        return false;
    }

    float blokX = b.getPosition().x;
    float blokY = b.getPosition().y;
    float blokS = b.getSize().x;
    float blokH = b.getSize().y;

    if(x + r >= blokX && x -r <= blokX + blokS && y + r >= blokY && y - r <= blokY + blokH)
    {
       float Lewa = (x + r) - blokX;
       float Prawa = (blokX + blokS) - (x -r);
       float Gora = (y + r) - blokY;
       float Dol = (blokY + blokH) - (y -r);
       
       float minX = std::min(Lewa, Prawa);
       float minY = std::min(Gora, Dol);

       if(minX <= minY)
       {
        odbijX();
       }

       if(minX >= minY)
       {
        odbijY();
       }

       return true;
    }

    return false;
}


float Pilka::getX() const
{
    return x;
}

float Pilka::getY() const
{
    return y;
}

float Pilka::getVY() const
{
    return vy;
}

float Pilka::getVX() const
{
    return vx;
}

float Pilka::getR() const
{
    return r;
}

Pilka::Pilka(float sx, float sy, float svx, float svy, float sr)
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

void Pilka::przesun()
{
    x = x + vx;
    y = y + vy;
    pilka.setPosition({x, y});
}

void Pilka::rysuj(sf::RenderTarget &target)
{
    target.draw(pilka);
}

void Pilka::odbijX()
{
    vx = -vx;
}

void Pilka::odbijY()
{
    vy = -vy;
}

void Pilka::granice()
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
}

void Pilka::update()
{
    przesun();
    granice();
}

void Pilka::reset(sf::Vector2f pos, sf::Vector2f vel)
{
    x = pos.x;
    y = pos.y;
    vx = vel.x;
    vy = vel.y;
    pilka.setPosition({x, y});
}