#pragma once

#include <SFML/Graphics.hpp>
#include <array>

enum class PowerUpType {
    None = 0,
    MultiBall = 1,   // Piłka x3
    SpeedBoost = 2,  // Prędkość x2
    WidePaddle = 3   // Szersza paletka
};

class Stone : public sf::RectangleShape
{
private:
    int m_punktyZycia;
    bool m_jestZniszczony;
    PowerUpType m_powerUp;
    static const std::array<sf::Color, 4> m_colorLUT;

public:
    Stone(sf::Vector2f startPos, sf::Vector2f rozmiar, int L, PowerUpType powerUp = PowerUpType::None)
        : m_punktyZycia(L), m_jestZniszczony(false), m_powerUp(powerUp)
    {
        this->setPosition(startPos);
        this->setSize(rozmiar);
        this->setOutlineThickness(2.f);
        this->setOutlineColor(sf::Color::Black);

        aktualizujKolor();
    }

    void trafienie()
    {
        if (m_jestZniszczony)
        {
            return;
        }

        m_punktyZycia--;
        aktualizujKolor();

        if (m_punktyZycia <= 0)
        {
            m_jestZniszczony = true;
        }
    }

    void aktualizujKolor()
    {
        if (m_punktyZycia >= 0 && m_punktyZycia < static_cast<int>(m_colorLUT.size()))
        {
            this->setFillColor(m_colorLUT[m_punktyZycia]);
        }
    }

    bool isDestroyed() const { return m_jestZniszczony; }
    int getHP() const { return m_punktyZycia; }
    PowerUpType getPowerUp() const { return m_powerUp; }

    void draw(sf::RenderTarget& target) const
    {
        if (!m_jestZniszczony)
        {
            target.draw(*this);
        }
    }
};

inline const std::array<sf::Color, 4> Stone::m_colorLUT = {
    sf::Color::Transparent, // L = 0
    sf::Color::Red,         // L = 1
    sf::Color::Yellow,      // L = 2
    sf::Color::Blue         // L = 3
};
