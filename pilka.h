#pragma once
#include <SFML/Graphics.hpp>
#include <cmath>
#include "Paletka.h"

class Pilka {
private:
    float x, y;
    float vx, vy;
    float radius;
    sf::CircleShape shape;

public:
    Pilka(float startX, float startY, float startVx, float startVy, float r)
        : x(startX), y(startY), vx(startVx), vy(startVy), radius(r) {
        shape.setRadius(radius);
        shape.setOrigin({radius, radius});
        shape.setPosition({x, y});
        shape.setFillColor(sf::Color::White);
    }

    void move() {
        x += vx;
        y += vy;
        shape.setPosition({x, y});
    }

    void bounceX() { vx = -vx; }
    void bounceY() { vy = -vy; }

    void scaleVelocity(float factor) {
        vx *= factor;
        vy *= factor;
    }

    void collideWalls(float width, float height) {
        if (x - radius <= 0.f) {
            bounceX();
            x = radius;
        } else if (x + radius >= width) {
            bounceX();
            x = width - radius;
        }

        if (y - radius <= 0.f) {
            bounceY();
            y = radius;
        }

        shape.setPosition({x, y});
    }

    bool collidePaddle(const Paletka& p) {
        float palX = p.getX();
        float palY = p.getY();
        float palW = p.getSzerokosc();
        float palH = p.getWysokosc();

        bool nadPaletka = (x >= palX - palW / 2.f) && (x <= palX + palW / 2.f);
        float goraPaletki = palY - palH / 2.f;
        bool dotykaGory = (y + radius >= goraPaletki) && (y - radius < goraPaletki);

        if (nadPaletka && dotykaGory) {
            vy = -std::abs(vy);
            y = goraPaletki - radius;
            shape.setPosition({x, y});
            return true;
        }

        return false;
    }

    void draw(sf::RenderTarget& target) const {
        target.draw(shape);
    }

    sf::FloatRect getGlobalBounds() const {
        return shape.getGlobalBounds();
    }

    float getX() const { return x; }
    float getY() const { return y; }
    float getVx() const { return vx; }
    float getVy() const { return vy; }
    float getRadius() const { return radius; }

    void reset(sf::Vector2f pos, sf::Vector2f vel) {
        x = pos.x;
        y = pos.y;
        vx = vel.x;
        vy = vel.y;
        shape.setPosition({x, y});
    }
};
