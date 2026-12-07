//
// Created by gorny on 07.12.2026.
//

#include "Menu.h"
#include <iostream>
#include <string>

Menu::Menu(float width, float height)
{
    if (!m_font.openFromFile("arial.ttf"))
    {
        if (!m_font.openFromFile("C:/Windows/Fonts/arial.ttf"))
        {
            std::cerr << "Nie udalo sie zaladowac czcionki arial.ttf\n";
        }
    }

    const std::vector<std::string> labels = {
        "Nowa gra",
        "Wyniki",
        "Wyjscie"
    };

    m_items.reserve(labels.size());
    for (std::size_t i = 0; i < labels.size(); ++i)
    {
        sf::Text item(m_font, labels[i], 40);
        const sf::FloatRect bounds = item.getLocalBounds();
        item.setOrigin({
            bounds.position.x + bounds.size.x / 2.f,
            bounds.position.y + bounds.size.y / 2.f
        });
        item.setPosition({
            width / 2.f,
            height / static_cast<float>(labels.size() + 1) * static_cast<float>(i + 1)
        });
        m_items.push_back(std::move(item));
    }

    updateColors();
}

void Menu::updateColors()
{
    for (std::size_t i = 0; i < m_items.size(); ++i)
    {
        m_items[i].setFillColor(
            static_cast<int>(i) == m_selectedItem ? sf::Color::Red : sf::Color::White
        );
    }
}

void Menu::moveUp()
{
    if (m_items.empty())
        return;

    m_selectedItem = (m_selectedItem - 1 + static_cast<int>(m_items.size())) % static_cast<int>(m_items.size());
    updateColors();
}

void Menu::moveDown()
{
    if (m_items.empty())
        return;

    m_selectedItem = (m_selectedItem + 1) % static_cast<int>(m_items.size());
    updateColors();
}

void Menu::draw(sf::RenderTarget& target) const
{
    for (const auto& item : m_items)
    {
        target.draw(item);
    }
}

void Menu::drawScores(sf::RenderTarget& target) const
{

}
