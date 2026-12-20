#pragma once

#include <SFML/Graphics.hpp>
#include <vector>
#include <fstream>
#include <string>
#include "Paletka.h"
#include "pilka.h"
#include "stone.h"

struct BlockData {
    float x, y;
    int hp;
    int powerUp;
};

class GameState {
private:
    int currentLevel = 1;
    sf::Vector2f paddlePosition;
    sf::Vector2f ballPosition;
    sf::Vector2f ballVelocity;
    std::vector<BlockData> blocks;

public:
    GameState() = default;

    void capture(int level, const Paletka& paletka, const std::vector<Pilka>& pilki, const std::vector<Stone>& bloki) {
        currentLevel = level;
        paddlePosition = {paletka.getX(), paletka.getY()};

        if (!pilki.empty()) {
            ballPosition = {pilki[0].getX(), pilki[0].getY()};
            ballVelocity = {pilki[0].getVx(), pilki[0].getVy()};
        }

        blocks.clear();
        blocks.reserve(bloki.size());

        for (const auto& blok : bloki) {
            if (!blok.isDestroyed()) {
                sf::Vector2f pos = blok.getPosition();
                blocks.push_back({pos.x, pos.y, blok.getHP(), static_cast<int>(blok.getPowerUp())});
            }
        }
    }

    bool saveToFile(const std::string& filename) const {
        std::ofstream file(filename);
        if (!file.is_open()) {
            return false;
        }

        file << "LEVEL " << currentLevel << "\n";
        file << "PADDLE " << paddlePosition.x << " " << paddlePosition.y << "\n";
        file << "BALL " << ballPosition.x << " " << ballPosition.y << " "
             << ballVelocity.x << " " << ballVelocity.y << "\n";
        file << "BLOCKS_COUNT " << blocks.size() << "\n";

        for (const auto& block : blocks) {
            file << block.x << " " << block.y << " " << block.hp << " " << block.powerUp << "\n";
        }

        file.close();
        return true;
    }

    bool loadFromFile(const std::string& filename) {
        std::ifstream file(filename);
        if (!file.is_open()) {
            return false;
        }

        std::string label;

        if (!(file >> label >> currentLevel)) return false;
        if (!(file >> label >> paddlePosition.x >> paddlePosition.y)) return false;
        if (!(file >> label >> ballPosition.x >> ballPosition.y >> ballVelocity.x >> ballVelocity.y)) return false;

        int blocksCount = 0;
        if (!(file >> label >> blocksCount)) return false;

        blocks.clear();
        blocks.reserve(blocksCount);

        for (int i = 0; i < blocksCount; ++i) {
            float x, y;
            int hp, powerUp;
            if (!(file >> x >> y >> hp >> powerUp)) return false;
            blocks.push_back({x, y, hp, powerUp});
        }

        file.close();
        return true;
    }

    void apply(int& levelOut, Paletka& p, std::vector<Pilka>& pilki, std::vector<Stone>& stones, sf::Vector2f blockSize) const {
        levelOut = currentLevel;
        p.setPosition(paddlePosition);

        pilki.clear();
        pilki.emplace_back(ballPosition.x, ballPosition.y, ballVelocity.x, ballVelocity.y, 8.f);

        stones.clear();
        stones.reserve(blocks.size());

        for (const auto& data : blocks) {
            stones.emplace_back(
                sf::Vector2f{data.x, data.y},
                blockSize,
                data.hp,
                static_cast<PowerUpType>(data.powerUp)
            );
        }
    }
};
