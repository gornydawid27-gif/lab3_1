//
// Created by gorny on 07.12.2026.
//

#ifndef CMAKESFMLPROJECT_GAME_H
#define CMAKESFMLPROJECT_GAME_H

#include <vector>
#include <SFML/Graphics.hpp>
#include "Paletka.h"
#include "Pilka.h"
#include "Stone.h"

class Game
{
private:
    const float WIDTH = 800.f;
    const float HEIGHT = 600.f;
    const int ILOSC_KOLUMN = 6;
    const int ILOSC_WIERSZY = 7;
    const float ROZMIAR_BLOKU_Y = 25.f;
    const float ROZMIAR_BLOKU_X = (WIDTH - (ILOSC_KOLUMN - 1) * 2.f) / ILOSC_KOLUMN;

    Paletka m_pal{400.f, 550.f, 100.f, 20.f, 8.f};
    Pilka pilka{400.f, 350.f, 4.f, 3.f, 8.f};
    std::vector<Stone> bloki;
    bool m_gameOver = false;

public:
    Game();

    int getIloscKolumn() const { return ILOSC_KOLUMN; }
    int getIloscWierszy() const { return ILOSC_WIERSZY; }
    float getROZMIAR_Y() const { return ROZMIAR_BLOKU_Y; }
    float getROZMIAR_X() const { return ROZMIAR_BLOKU_X; }
    bool isGameOver() const { return m_gameOver; }

    void reset();
    void stworzBloki();
    void sprawdzKolizjeZBlokami();
    void render(sf::RenderTarget& target);
    void update(sf::Time dt);
};

#endif //CMAKESFMLPROJECT_GAME_H
