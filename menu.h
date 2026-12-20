#pragma once

#include <SFML/Graphics.hpp>
#include <iostream>
#include <vector>
#include <string>

class Menu
{
private:
    sf::Font font;
    std::vector<sf::Text> menu;
    int selectedItem = 0;

public:
    Menu(float width, float height, const std::vector<std::string>& options)
    {
        if (!font.openFromFile("arial.ttf"))
        {
            if (!font.openFromFile("/System/Library/Fonts/Supplemental/Arial.ttf"))
            {
                std::cout << "BLAD: Nie mozna zaladowac czcionki!\n";
                return;
            }
        }

        for (size_t i = 0; i < options.size(); ++i)
        {
            sf::Text t(font);
            t.setString(options[i]);
            t.setPosition(sf::Vector2f(width / 3.f, height / (options.size() + 1) * (i + 1)));

            if (i == 0)
            {
                t.setFillColor(sf::Color::Cyan);
                t.setStyle(sf::Text::Bold);
            }
            else
            {
                t.setFillColor(sf::Color::White);
                t.setStyle(sf::Text::Regular);
            }

            menu.push_back(t);
        }
    }

    ~Menu() {}

    void przesunG()
    {
        if (menu.empty()) return;

        menu[selectedItem].setFillColor(sf::Color::White);
        menu[selectedItem].setStyle(sf::Text::Regular);
        selectedItem--;
        if (selectedItem < 0)
            selectedItem = static_cast<int>(menu.size()) - 1;
        menu[selectedItem].setFillColor(sf::Color::Cyan);
        menu[selectedItem].setStyle(sf::Text::Bold);
    }

    void przesunD()
    {
        if (menu.empty()) return;

        menu[selectedItem].setFillColor(sf::Color::White);
        menu[selectedItem].setStyle(sf::Text::Regular);
        selectedItem++;
        if (selectedItem >= static_cast<int>(menu.size()))
            selectedItem = 0;
        menu[selectedItem].setFillColor(sf::Color::Cyan);
        menu[selectedItem].setStyle(sf::Text::Bold);
    }

    int getSelectedItem() const { return selectedItem; }

    void draw(sf::RenderWindow& window) const
    {
        for (const auto& item : menu)
        {
            window.draw(item);
        }
    }
};
