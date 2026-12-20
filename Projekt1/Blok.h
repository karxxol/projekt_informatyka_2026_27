#pragma once
#include <SFML/Graphics.hpp>
#include <array>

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
    int getHP() const;
};

