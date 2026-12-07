//
// Created by gorny on 07.12.2026.
//

#ifndef CMAKESFMLPROJECT_STONE_H
#define CMAKESFMLPROJECT_STONE_H
#include <array>
#include <SFML/Graphics.hpp>

class Stone : public sf::RectangleShape
{
private:
    int m_punktyZycia;

    bool m_jestZniszczony;

    static const std::array<sf::Color, 4> m_colorLUT;

public:
    Stone(sf::Vector2f startPos, sf::Vector2f rozmiar, int L)
    : m_punktyZycia{L},
    m_jestZniszczony{false}
    {
        this->setPosition(startPos);
        this->setSize(rozmiar);
        setOutlineThickness(2.f);
        aktualizujKolor();
    }

    void trafienie();
    void aktualizujKolor();
    bool isDestroyed() const {return m_jestZniszczony;}
    void draw(sf::RenderTarget &target) const;
};


#endif //CMAKESFMLPROJECT_STONE_H
