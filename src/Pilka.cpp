//
// Created by gorny on 07.12.2026.
//

#include "Pilka.h"
#include <math.h>
#include <SFML/Graphics.hpp>
#include "Paletka.h"


void Pilka::bounceX()
{
    vx = -vx;

}

void Pilka::bounceY()
{
    vy = -vy;
}

void Pilka::collideWalls(float width, float height)
{
    if (x - radius <= 0)
    {
        bounceX();
        x = x + radius;
    }

    if (x + radius >= width)
    {
        bounceX();
        x = x - radius;
    }

    if (y - radius <= 0)
    {
        bounceY();
        y = y + radius;
    }

}

bool Pilka::collidePaddle(const Paletka& p)
{
    if (((y + radius) >= (p.getY() - p.getWysokosc()/2) && (y - radius) < (p.getY() + p.getWysokosc()/2)) && ((x - radius < p.getX() + p.getSzerokosc()/2) && (x + radius > p.getX() - p.getSzerokosc()/2)) )
    {
        vy = -std::abs(vy);
        y = (p.getY() - p.getWysokosc()) - radius;
        shape.setPosition({x,y});
        return true;
    }

    return false;
}
