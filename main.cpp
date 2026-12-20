#include <SFML/Graphics.hpp>
#include <iostream>
#include <optional>
#include "menu.h"
#include "game.h"

enum class ScreenState { Menu, LevelSelect, Playing, Scores, Exiting };

int main()
{
    sf::RenderWindow window(sf::VideoMode({800, 600}), "Arkanoid");
    window.setFramerateLimit(60);

    float w = static_cast<float>(window.getSize().x);
    float h = static_cast<float>(window.getSize().y);

    Menu mainMenu(w, h, {"Nowa gra", "Wczytaj gre", "Ostatnie wyniki", "Wyjscie"});
    Menu levelMenu(w, h, {"Poziom 1 (1 rzad)", "Poziom 2 (2 rzedy)", "Poziom 3 (3 rzedy)", "Powrot"});

    Game game;
    ScreenState currentState = ScreenState::Menu;

    sf::Clock deltaClock;

    while (window.isOpen())
    {
        sf::Time dt = deltaClock.restart();

        // 1. Obsługa zdarzeń
        while (const std::optional event = window.pollEvent())
        {
            if (event->is<sf::Event::Closed>())
            {
                window.close();
            }

            if (const auto* keyPressed = event->getIf<sf::Event::KeyPressed>())
            {
                if (currentState == ScreenState::Menu)
                {
                    if (keyPressed->scancode == sf::Keyboard::Scancode::Up)
                    {
                        mainMenu.przesunG();
                    }
                    else if (keyPressed->scancode == sf::Keyboard::Scancode::Down)
                    {
                        mainMenu.przesunD();
                    }
                    else if (keyPressed->scancode == sf::Keyboard::Scancode::Enter)
                    {
                        if (mainMenu.getSelectedItem() == 0)
                        {
                            currentState = ScreenState::LevelSelect;
                        }
                        else if (mainMenu.getSelectedItem() == 1)
                        {
                            if (game.loadGame("zapis.txt"))
                            {
                                std::cout << "Gra wczytana pomyslnie!\n";
                                currentState = ScreenState::Playing;
                            }
                            else
                            {
                                std::cout << "Blad: Nie udalo sie wczytac pliku zapis.txt!\n";
                            }
                        }
                        else if (mainMenu.getSelectedItem() == 2)
                        {
                            std::cout << "Najlepsze wyniki...\n";
                            currentState = ScreenState::Scores;
                        }
                        else if (mainMenu.getSelectedItem() == 3)
                        {
                            currentState = ScreenState::Exiting;
                        }
                    }
                }
                else if (currentState == ScreenState::LevelSelect)
                {
                    if (keyPressed->scancode == sf::Keyboard::Scancode::Up)
                    {
                        levelMenu.przesunG();
                    }
                    else if (keyPressed->scancode == sf::Keyboard::Scancode::Down)
                    {
                        levelMenu.przesunD();
                    }
                    else if (keyPressed->scancode == sf::Keyboard::Scancode::Escape)
                    {
                        currentState = ScreenState::Menu;
                    }
                    else if (keyPressed->scancode == sf::Keyboard::Scancode::Enter)
                    {
                        int wybor = levelMenu.getSelectedItem();
                        if (wybor == 0)
                        {
                            game.startLevel(1);
                            currentState = ScreenState::Playing;
                        }
                        else if (wybor == 1)
                        {
                            game.startLevel(2);
                            currentState = ScreenState::Playing;
                        }
                        else if (wybor == 2)
                        {
                            game.startLevel(3);
                            currentState = ScreenState::Playing;
                        }
                        else if (wybor == 3)
                        {
                            currentState = ScreenState::Menu;
                        }
                    }
                }
                else if (currentState == ScreenState::Playing)
                {
                    if (keyPressed->scancode == sf::Keyboard::Scancode::Escape)
                    {
                        currentState = ScreenState::Menu;
                    }
                    else if (keyPressed->scancode == sf::Keyboard::Scancode::F5)
                    {
                        game.saveGame("zapis.txt");
                    }
                    else if (keyPressed->scancode == sf::Keyboard::Scancode::A ||
                             keyPressed->scancode == sf::Keyboard::Scancode::Left)
                    {
                        game.setMoveLeft(true);
                    }
                    else if (keyPressed->scancode == sf::Keyboard::Scancode::D ||
                             keyPressed->scancode == sf::Keyboard::Scancode::Right)
                    {
                        game.setMoveRight(true);
                    }
                }
                else if (currentState == ScreenState::Scores)
                {
                    if (keyPressed->scancode == sf::Keyboard::Scancode::Escape ||
                        keyPressed->scancode == sf::Keyboard::Scancode::Enter)
                    {
                        currentState = ScreenState::Menu;
                    }
                }
            }

            if (const auto* keyReleased = event->getIf<sf::Event::KeyReleased>())
            {
                if (currentState == ScreenState::Playing)
                {
                    if (keyReleased->scancode == sf::Keyboard::Scancode::A ||
                        keyReleased->scancode == sf::Keyboard::Scancode::Left)
                    {
                        game.setMoveLeft(false);
                    }
                    else if (keyReleased->scancode == sf::Keyboard::Scancode::D ||
                             keyReleased->scancode == sf::Keyboard::Scancode::Right)
                    {
                        game.setMoveRight(false);
                    }
                }
            }
        }

        // 2. Aktualizacja logiki
        if (currentState == ScreenState::Playing)
        {
            game.update(dt);
            if (game.isGameOver())
            {
                currentState = ScreenState::Menu;
            }
        }
        else if (currentState == ScreenState::Exiting)
        {
            window.close();
        }

        // 3. Rysowanie
        window.clear(sf::Color(20, 20, 30));

        if (currentState == ScreenState::Menu)
        {
            mainMenu.draw(window);
        }
        else if (currentState == ScreenState::LevelSelect)
        {
            levelMenu.draw(window);
        }
        else if (currentState == ScreenState::Playing)
        {
            game.render(window);
        }

        window.display();
    }

    return 0;
}
