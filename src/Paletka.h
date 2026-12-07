//
// Created by gorny on 07.12.2026.
//

#ifndef CMAKESFMLPROJECT_PALETKA_H
#define CMAKESFMLPROJECT_PALETKA_H

#include <SFML/Graphics.hpp>



class Paletka
{
private:
    float x{};
    float y{450};
    float szerokosc{};
    float wysokosc{};
    float predkosc{};
    sf::RectangleShape shape{};
public:
    Paletka(float sx, float sy, float sszerokosc, float sh, float svx)
        :x{sx},
        y{sy},
        szerokosc{sszerokosc},
        wysokosc{sh},
        predkosc{svx}
    {
        shape.setSize({szerokosc,wysokosc}),
        shape.setOrigin({szerokosc/2,wysokosc/2}),
        shape.setPosition({x,y}),
        shape.setFillColor(sf::Color::Green);
    };
    void moveLeft();
    void moveRight();


    void clampToBounds(float width);
    void draw(sf::RenderTarget& target);
    //gettery
    float getX() const {return x;}
    float getY() const {return y;}
    float getSzerokosc() const {return szerokosc;}
    float getWysokosc() const {return wysokosc;}
};


#endif //CMAKESFMLPROJECT_PALETKA_H
