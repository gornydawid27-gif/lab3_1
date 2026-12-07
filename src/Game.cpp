//
// Created by gorny on 07.12.2026.
//

#include "Game.h"
#include <algorithm>

Game::Game()
{
    stworzBloki();
}

void Game::reset()
{
    m_pal = Paletka{WIDTH / 2.f, HEIGHT - 50.f, 100.f, 20.f, 8.f};
    pilka = Pilka{WIDTH / 2.f, 350.f, 4.f, 3.f, 8.f};
    m_gameOver = false;
    stworzBloki();
}

void Game::stworzBloki()
{
    bloki.clear();
    bloki.reserve(ILOSC_WIERSZY * ILOSC_KOLUMN);

    for (int i = 0; i < ILOSC_WIERSZY; ++i)
    {
        for (int j = 0; j < ILOSC_KOLUMN; ++j)
        {
            float posX = j * (ROZMIAR_BLOKU_X + 2.f);
            float posY = 50.f + i * (ROZMIAR_BLOKU_Y + 2.f);
            int L = (i < 1) ? 3 : (i < 3) ? 2 : 1;
            bloki.emplace_back(sf::Vector2f{posX, posY}, sf::Vector2f{ROZMIAR_BLOKU_X, ROZMIAR_BLOKU_Y}, L);
        }
    }
}

void Game::sprawdzKolizjeZBlokami()
{
    sf::FloatRect ballBounds = pilka.getGlobalBounds();

    for (auto& blok : bloki)
    {
        if (blok.isDestroyed())
            continue;

        if (const auto overlap = ballBounds.findIntersection(blok.getGlobalBounds()))
        {
            blok.trafienie();

            if (overlap->size.x < overlap->size.y)
                pilka.bounceX();
            else
                pilka.bounceY();

            break;
        }
    }

    bloki.erase(
        std::remove_if(bloki.begin(), bloki.end(),
            [](const Stone& b) { return b.isDestroyed(); }),
        bloki.end()
    );
}

void Game::render(sf::RenderTarget& target)
{
    m_pal.draw(target);
    pilka.draw(target);
    for (const auto& blok : bloki)
    {
        blok.draw(target);
    }
}

void Game::update(sf::Time dt)
{
    (void)dt;
    m_pal.moveLeft();
    m_pal.moveRight();
    pilka.move();
    pilka.collidePaddle(m_pal);
    pilka.collideWalls(WIDTH, HEIGHT);
    sprawdzKolizjeZBlokami();

    if (pilka.getY() - pilka.getRadius() > HEIGHT)
    {
        m_gameOver = true;
    }
}
