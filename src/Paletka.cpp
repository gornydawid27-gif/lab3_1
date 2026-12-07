//
// Created by gorny on 07.12.2026.
//

#include "Paletka.h"


void Paletka::moveLeft()
{
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Left) || sf::Keyboard::isKeyPressed(sf::Keyboard::Key::A))
    {
        x = x - predkosc;
        shape.setPosition({x,y});
    }

}

void Paletka::moveRight()
{
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Right) || sf::Keyboard::isKeyPressed(sf::Keyboard::Key::D))
    {
        x = x + predkosc;
        shape.setPosition({x,y});
    }

}

void Paletka::clampToBounds(float width)
{
    if (x - szerokosc/2 >= width)
    {
        x = x - szerokosc/2;
    };

    if (x + szerokosc/2 <= width)
    {
        x = x + szerokosc/2;
    }
}

void Paletka::draw(sf::RenderTarget& target)
{
    target.draw(shape);
}
