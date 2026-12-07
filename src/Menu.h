//
// Created by gorny on 07.12.2026.
//

#ifndef CMAKESFMLPROJECT_MENU_H
#define CMAKESFMLPROJECT_MENU_H

#include <vector>
#include <SFML/Graphics.hpp>

class Menu
{
private:
    sf::Font m_font;
    std::vector<sf::Text> m_items;
    int m_selectedItem = 0;

    void updateColors();

public:
    Menu(float width, float height);

    void moveUp();
    void moveDown();
    int getSelectedItem() const { return m_selectedItem; }

    void draw(sf::RenderTarget& target) const;
    void drawScores(sf::RenderTarget& target) const;
};

#endif //CMAKESFMLPROJECT_MENU_H
