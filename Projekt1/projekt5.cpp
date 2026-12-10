#include <iostream>
#include <optional>
#include <SFML/Graphics.hpp>
#include <SFML/Window.hpp>
#include <array>
#include <vector>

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
    void rysuj(sf::RenderWindow& okno);
};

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

void Paletka::rysuj(sf::RenderWindow& okno)
{
    okno.draw(paletka);
}



class Blok : public sf::RectangleShape
{
private:
    int m_HP;
    bool m_czyZniszczony;
    static const std::array<sf::Color, 4>m_colorLUT;

public:
    Blok(sf::Vector2f startPos, sf::Vector2f rozmiar, int L);

    void trafienie();
    void zmianaKoloru();
    bool czyZniszczony() const;
    void rysuj(sf::RenderTarget &target) const;
};

const std::array<sf::Color, 4> Blok::m_colorLUT = 
{
    sf::Color::Transparent, // L = 0
    sf::Color::Red,         // L = 1
    sf::Color::Yellow,      // L = 2
    sf::Color::Blue         // L = 2
    
};

Blok::Blok(sf::Vector2f startPos, sf::Vector2f rozmiar, int L)
{
    this->setPosition(startPos);
    this->setSize(rozmiar);
    this->setOutlineThickness(2.f);

    m_HP = L;
    m_czyZniszczony = false;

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
    void rysuj(sf::RenderWindow& okno);
    void odbijX();
    void odbijY();
    void granice();

    bool kolizjaPaletka(const Paletka& p);
    // bool kolizjaBlok(const Blok& b);
};

bool Pilka::kolizjaPaletka(const Paletka& p)
{
    float palX = p.getX();
    float palY = p.getY();
    float palS = p.getS();
    float palH = p.getH();

    if(x >= palX - palS/2 && x <= palX + palS/2 && y + r >= palY - palH/2 && y - r < palY - palH/2)
    {
        vy = -std::abs(vy);
        y = (palY - palH/2) - r;
        pilka.setPosition({x,y});
        return true;
    }

    return false;

}


/* bool Pilka::kolizjaBlok(const Blok& b)
{
    if(m_czyZniszczony == true)
    {
        return;
    }

}
*/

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

void Pilka::rysuj(sf::RenderWindow& okno)
{
    okno.draw(pilka);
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

    /*
    if(y + r >= 600)
    {
        y = 600 - r;
        odbijY();
    }
    */
}




int main()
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

    while (okno.isOpen())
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

        okno.clear();

        for(int i = 0; i < bloki.size(); i++)
        {
            bloki[i].rysuj(okno);
        }

        paletka.rysuj(okno);
        pilka.rysuj(okno);
        okno.display();
    }

    return 0;
}
