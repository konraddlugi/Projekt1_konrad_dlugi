#pragma once

#include <SFML/Graphics.hpp>
#include <iostream>
#include <vector>
#include <algorithm>
#include <string>
#include <random>
#include "Paletka.h"
#include "pilka.h"
#include "stone.h"
#include "gamestate.h"

class Game {
private:
    static constexpr float WIDTH = 800.f;
    static constexpr float HEIGHT = 600.f;
    static constexpr int MAX_LEVEL = 3;

    static constexpr int KOLUMNY = 8;
    static constexpr float ODSTEP = 6.f;
    static constexpr float MARGINES_X = 20.f;
    static constexpr float MARGINES_Y = 40.f;
    static constexpr float WYSOKOSC_BLOKU = 22.f;
    static constexpr float SZEROKOSC_BLOKU = (WIDTH - 2.f * MARGINES_X - (KOLUMNY - 1) * ODSTEP) / KOLUMNY;

    static constexpr float BASE_PADDLE_WIDTH = 100.f;
    static constexpr float WIDE_PADDLE_WIDTH = 160.f;
    static constexpr float POWERUP_DURATION = 30.f; // 30 sekund

    Paletka m_paletka;
    std::vector<Pilka> m_pilki;
    std::vector<Stone> m_bloki;
    int m_currentLevel = 1;
    bool m_gameOver = false;

    bool m_moveLeft = false;
    bool m_moveRight = false;

    // Timery aktywnych mocy (0.f oznacza, że moc jest nieaktywna)
    float m_multiBallTimer = 0.f;
    float m_speedBoostTimer = 0.f;
    float m_widePaddleTimer = 0.f;

    std::mt19937 m_rng;

    void clearPowerUps() {
        m_multiBallTimer = 0.f;
        m_speedBoostTimer = 0.f;
        m_widePaddleTimer = 0.f;
        m_paletka.setWidth(BASE_PADDLE_WIDTH);
    }

    void activatePowerUp(PowerUpType type) {
        if (type == PowerUpType::MultiBall) {
            std::cout << "MOC: Pilka x3 (30s)!\n";
            m_multiBallTimer = POWERUP_DURATION;

            if (!m_pilki.empty() && m_pilki.size() < 3) {
                const Pilka& baza = m_pilki[0];
                m_pilki.emplace_back(baza.getX(), baza.getY(), -baza.getVx(), baza.getVy(), baza.getRadius());
                m_pilki.emplace_back(baza.getX(), baza.getY(), baza.getVx() * 0.7f, -std::abs(baza.getVy()), baza.getRadius());
            }
        }
        else if (type == PowerUpType::SpeedBoost) {
            std::cout << "MOC: Przyspieszenie pilki x2 (30s)!\n";
            if (m_speedBoostTimer <= 0.f) {
                for (auto& p : m_pilki) {
                    p.scaleVelocity(2.f);
                }
            }
            m_speedBoostTimer = POWERUP_DURATION;
        }
        else if (type == PowerUpType::WidePaddle) {
            std::cout << "MOC: Szersza paletka (30s)!\n";
            m_paletka.setWidth(WIDE_PADDLE_WIDTH);
            m_widePaddleTimer = POWERUP_DURATION;
        }
    }

    void updatePowerUps(float dtSeconds) {
        if (m_multiBallTimer > 0.f) {
            m_multiBallTimer -= dtSeconds;
            if (m_multiBallTimer <= 0.f) {
                m_multiBallTimer = 0.f;
                if (m_pilki.size() > 1) {
                    m_pilki.erase(m_pilki.begin() + 1, m_pilki.end());
                }
                std::cout << "Moc Pilka x3 wygasla.\n";
            }
        }

        if (m_speedBoostTimer > 0.f) {
            m_speedBoostTimer -= dtSeconds;
            if (m_speedBoostTimer <= 0.f) {
                m_speedBoostTimer = 0.f;
                for (auto& p : m_pilki) {
                    p.scaleVelocity(0.5f);
                }
                std::cout << "Moc Przyspieszenie wygasla.\n";
            }
        }

        if (m_widePaddleTimer > 0.f) {
            m_widePaddleTimer -= dtSeconds;
            if (m_widePaddleTimer <= 0.f) {
                m_widePaddleTimer = 0.f;
                m_paletka.setWidth(BASE_PADDLE_WIDTH);
                std::cout << "Moc Szersza paletka wygasla.\n";
            }
        }
    }

    void initLevel(int level) {
        m_currentLevel = level;
        m_bloki.clear();

        int wiersze = 1;
        if (level == 1) {
            wiersze = 1; // Poziom 1: 1 rząd, 1 HP
        } else if (level == 2) {
            wiersze = 2; // Poziom 2: 2 rzędy (2 HP na górze, 1 HP na dole)
        } else {
            wiersze = 3; // Poziom 3: 3 rzędy (3, 2, 1 HP)
        }

        std::uniform_int_distribution<int> powerDist(1, 3);

        for (int r = 0; r < wiersze; ++r) {
            int hp = wiersze - r;

            for (int c = 0; c < KOLUMNY; ++c) {
                float x = MARGINES_X + c * (SZEROKOSC_BLOKU + ODSTEP);
                float y = MARGINES_Y + r * (WYSOKOSC_BLOKU + ODSTEP);
                m_bloki.emplace_back(sf::Vector2f{x, y}, sf::Vector2f{SZEROKOSC_BLOKU, WYSOKOSC_BLOKU}, hp, PowerUpType::None);
            }
        }

        // Losowe ukrycie mocy w dokładnie 25% bloków na poziomie
        int liczbaMocy = std::max(1, static_cast<int>(m_bloki.size() * 0.25f));
        std::vector<int> indeksy(m_bloki.size());
        for (size_t i = 0; i < indeksy.size(); ++i) indeksy[i] = static_cast<int>(i);
        std::shuffle(indeksy.begin(), indeksy.end(), m_rng);

        for (int i = 0; i < liczbaMocy; ++i) {
            int idx = indeksy[i];
            PowerUpType losowaMoc = static_cast<PowerUpType>(powerDist(m_rng));
            sf::Vector2f pos = m_bloki[idx].getPosition();
            int hp = m_bloki[idx].getHP();
            m_bloki[idx] = Stone(pos, {SZEROKOSC_BLOKU, WYSOKOSC_BLOKU}, hp, losowaMoc);
        }
    }

public:
    Game()
        : m_paletka(400.f, 550.f, BASE_PADDLE_WIDTH, 20.f, 8.f),
          m_rng(std::random_device{}())
    {
        startLevel(1);
    }

    void startLevel(int level) {
        clearPowerUps();
        m_paletka = Paletka(400.f, 550.f, BASE_PADDLE_WIDTH, 20.f, 8.f);
        m_pilki.clear();
        m_pilki.emplace_back(400.f, 300.f, 4.f, 3.f, 8.f);
        m_gameOver = false;
        m_moveLeft = false;
        m_moveRight = false;
        initLevel(level);
        std::cout << "Start poziomu " << m_currentLevel << "!\n";
    }

    void reset() {
        startLevel(1);
    }

    void saveGame(const std::string& filename = "zapis.txt") const {
        GameState state;
        state.capture(m_currentLevel, m_paletka, m_pilki, m_bloki);
        if (state.saveToFile(filename)) {
            std::cout << "Gra zapisana!\n";
        } else {
            std::cout << "Blad zapisu gry!\n";
        }
    }

    bool loadGame(const std::string& filename = "zapis.txt") {
        GameState state;
        if (!state.loadFromFile(filename)) {
            return false;
        }

        clearPowerUps();
        state.apply(m_currentLevel, m_paletka, m_pilki, m_bloki, {SZEROKOSC_BLOKU, WYSOKOSC_BLOKU});
        m_gameOver = false;
        m_moveLeft = false;
        m_moveRight = false;
        return true;
    }

    void setMoveLeft(bool state) { m_moveLeft = state; }
    void setMoveRight(bool state) { m_moveRight = state; }
    bool isGameOver() const { return m_gameOver; }
    int getCurrentLevel() const { return m_currentLevel; }

    void update(sf::Time dt) {
        if (m_gameOver) return;

        updatePowerUps(dt.asSeconds());

        if (m_moveLeft) m_paletka.moveLeft();
        if (m_moveRight) m_paletka.moveRight();
        m_paletka.clampToBounds(WIDTH);

        // Aktualizacja wszystkich piłek
        for (auto& pilka : m_pilki) {
            pilka.move();
            pilka.collideWalls(WIDTH, HEIGHT);
            pilka.collidePaddle(m_paletka);

            for (auto& blok : m_bloki) {
                if (!blok.isDestroyed()) {
                    if (const auto intersection = pilka.getGlobalBounds().findIntersection(blok.getGlobalBounds())) {
                        blok.trafienie();

                        if (blok.isDestroyed() && blok.getPowerUp() != PowerUpType::None) {
                            activatePowerUp(blok.getPowerUp());
                        }

                        if (intersection->size.x < intersection->size.y) {
                            pilka.bounceX();
                        } else {
                            pilka.bounceY();
                        }
                        break;
                    }
                }
            }
        }

        // Usuwanie piłek, które spadły poniżej ekranu
        std::erase_if(m_pilki, [](const Pilka& p) {
            return p.getY() - p.getRadius() > HEIGHT;
        });

        // Usuwanie zniszczonych bloków
        std::erase_if(m_bloki, [](const Stone& blok) {
            return blok.isDestroyed();
        });

        // Sprawdzenie przegranej / przejścia do kolejnego poziomu
        if (m_pilki.empty()) {
            std::cout << "MISS! KONIEC GRY\n";
            m_gameOver = true;
        } else if (m_bloki.empty()) {
            if (m_currentLevel < MAX_LEVEL) {
                std::cout << "Poziom " << m_currentLevel << " ukonczony! Przechodze do poziomu " << (m_currentLevel + 1) << "...\n";
                startLevel(m_currentLevel + 1);
            } else {
                std::cout << "WYGRANA! Ukonczono wszystkie poziomy!\n";
                m_gameOver = true;
            }
        }
    }

    void render(sf::RenderTarget& target) const {
        for (const auto& blok : m_bloki) {
            blok.draw(target);
        }

        m_paletka.draw(target);

        for (const auto& pilka : m_pilki) {
            pilka.draw(target);
        }
    }
};
