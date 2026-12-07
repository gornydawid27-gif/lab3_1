#include <SFML/Graphics.hpp>
#include "Game.h"
#include "Menu.h"

enum class GameState { Menu, Playing, Scores, Exiting };

int main()
{
    sf::RenderWindow window(sf::VideoMode({800, 600}), "Arkanoid");
    window.setFramerateLimit(60);

    Menu menu(static_cast<float>(window.getSize().x), static_cast<float>(window.getSize().y));
    Game game; // Zaladuje bloki, paletke itp.
    GameState currentState = GameState::Menu;

    sf::Clock clock;

    while (window.isOpen())
    {
        const sf::Time dt = clock.restart();

        // 1. Obsluga zdarzen
        while (const std::optional event = window.pollEvent())
        {
            if (event->is<sf::Event::Closed>())
            {
                window.close();
            }

            if (const auto* keyPressed = event->getIf<sf::Event::KeyPressed>())
            {
                switch (currentState)
                {
                case GameState::Menu:
                    if (keyPressed->scancode == sf::Keyboard::Scancode::Up ||
                        keyPressed->scancode == sf::Keyboard::Scancode::W)
                    {
                        menu.moveUp();
                    }
                    else if (keyPressed->scancode == sf::Keyboard::Scancode::Down ||
                             keyPressed->scancode == sf::Keyboard::Scancode::S)
                    {
                        menu.moveDown();
                    }
                    else if (keyPressed->scancode == sf::Keyboard::Scancode::Enter)
                    {
                        if (menu.getSelectedItem() == 0)
                        {
                            if (game.isGameOver())
                                game.reset();
                            currentState = GameState::Playing;
                        }
                        else if (menu.getSelectedItem() == 1)
                        {
                            currentState = GameState::Scores;
                        }
                        else if (menu.getSelectedItem() == 2)
                        {
                            currentState = GameState::Exiting;
                        }
                    }
                    break;

                case GameState::Playing:
                    if (keyPressed->scancode == sf::Keyboard::Scancode::Escape)
                    {
                        currentState = GameState::Menu;
                    }
                    break;

                case GameState::Scores:
                    if (keyPressed->scancode == sf::Keyboard::Scancode::Escape ||
                        keyPressed->scancode == sf::Keyboard::Scancode::Enter)
                    {
                        currentState = GameState::Menu;
                    }
                    break;

                case GameState::Exiting:
                    break;
                }
            }
        }

        if (currentState == GameState::Exiting)
        {
            window.close();
            break;
        }

        // 2. Logika (update)
        if (currentState == GameState::Playing)
        {
            game.update(dt);
            if (game.isGameOver())
            {
                game.reset();
                currentState = GameState::Menu;
            }
        }

        // 3. Renderowanie
        window.clear(sf::Color(20, 20, 30));

        switch (currentState)
        {
        case GameState::Menu:
            menu.draw(window);
            break;
        case GameState::Playing:
            game.render(window);
            break;
        case GameState::Scores:
            menu.drawScores(window);
            break;
        case GameState::Exiting:
            break;
        }

        window.display();
    }

    return 0;
}
