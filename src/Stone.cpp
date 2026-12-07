//
// Created by gorny on 07.12.2026.
//

#include "Stone.h"

const std::array<sf::Color, 4> Stone::m_colorLUT = {
    sf::Color::Transparent, // L = 0
    sf::Color::Red,         // L = 1
    sf::Color::Yellow,      // L = 2
    sf::Color::Blue         // L = 3
};

void Stone::trafienie()
{
    if (!m_jestZniszczony)
    {
        m_punktyZycia --;
        aktualizujKolor();
        if (m_punktyZycia == 0)
        {
            m_jestZniszczony = true;
        }
    }

}

void Stone::aktualizujKolor()
{
    if (m_punktyZycia >= 0)
    {
        setFillColor(m_colorLUT[m_punktyZycia]);
    }
}

void Stone::draw(sf::RenderTarget &target) const
{
    if (!m_jestZniszczony)
    {
        target.draw(*this);
    }
}
