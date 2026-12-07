//
// Created by gorny on 07.12.2026.
//

#ifndef CMAKESFMLPROJECT_PILKA_H
#define CMAKESFMLPROJECT_PILKA_H
#include "SFML/Graphics.hpp"
#include "Paletka.h"

class Pilka
{
private:
    float x{};
    float y{};
    float vx{};
    float vy{};
    float radius{};
    sf::CircleShape shape{};
public:
    Pilka(float sx, float sy, float svx, float svy, float sr)
    : x{sx},
    y{sy},
    vx{svx},
    vy{svy},
    radius{sr}
    {
        shape.setRadius(radius),
        shape.setOrigin({radius, radius}),
        shape.setPosition({x,y}),
        shape.setFillColor(sf::Color::White);
    };
    void move() {
        x = x + vx;
        y = y + vy;
        shape.setPosition({x,y});
    };
    void bounceX();
    void bounceY();
    void collideWalls(float width, float height);
    bool collidePaddle(const Paletka& p);
    void draw(sf::RenderTarget& target) {target.draw(shape);};
    //getter
    float getX() const {return x;}
    float getY() const {return y;}
    float getVx() const {return vx;}
    float getVy() const {return vy;}
    float getRadius() const {return radius;}
    sf::FloatRect getGlobalBounds() const {return shape.getGlobalBounds();}
};



#endif //CMAKESFMLPROJECT_PILKA_H
