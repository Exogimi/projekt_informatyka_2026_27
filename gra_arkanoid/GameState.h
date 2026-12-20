#pragma once
#include <SFML/Graphics.hpp>
#include <vector>
#include <fstream>
#include <string>
#include "Paletka.h"
#include "Pilka.h"
#include "Stone.h"
#include "Stale.h"

struct BlockData {
    float x, y;
    int hp;
};

class GameState {
private:
    sf::Vector2f paddlePosition;
    sf::Vector2f ballPosition;
    sf::Vector2f ballVelocity;
    std::vector<BlockData> blocks;

public:
    GameState() = default;
    GameState(const Paletka& paletka, const Pilka& pilka, const std::vector<Stone>& bloki);

    void capture(const Paletka& paletka, const Pilka& pilka, const std::vector<Stone>& bloki);
    bool saveToFile(const std::string& filename) const;
    bool loadFromFile(const std::string& filename);
    void apply(Paletka& paletka, Pilka& pilka, std::vector<Stone>& bloki) const;

    sf::Vector2f getPaddlePosition() const { return paddlePosition; }
    sf::Vector2f getBallPosition() const { return ballPosition; }
    sf::Vector2f getBallVelocity() const { return ballVelocity; }
    const std::vector<BlockData>& getBlocks() const { return blocks; }
};

inline GameState::GameState(const Paletka& paletka, const Pilka& pilka, const std::vector<Stone>& bloki) {
    capture(paletka, pilka, bloki);
}

inline void GameState::capture(const Paletka& paletka, const Pilka& pilka, const std::vector<Stone>& bloki) {
    paddlePosition = {paletka.getX(), paletka.getY()};
    ballPosition = {pilka.getX(), pilka.getY()};
    ballVelocity = {pilka.getVx(), pilka.getVy()};

    blocks.clear();
    for (const auto& blok : bloki) {
        if (!blok.isDestroyed()) {
            BlockData dane;
            dane.x = blok.getPosition().x;
            dane.y = blok.getPosition().y;
            dane.hp = blok.getHP();
            blocks.push_back(dane);
        }
    }
}

inline bool GameState::saveToFile(const std::string& filename) const {
    std::ofstream file(filename);
    if (!file.is_open()) {
        return false;
    }

    file << "PADDLE " << paddlePosition.x << " " << paddlePosition.y << "\n";
    file << "BALL " << ballPosition.x << " " << ballPosition.y << " "
         << ballVelocity.x << " " << ballVelocity.y << "\n";
    file << "BLOCKS_COUNT " << blocks.size() << "\n";

    for (const auto& block : blocks) {
        file << block.x << " " << block.y << " " << block.hp << "\n";
    }

    file.close();
    return true;
}

inline bool GameState::loadFromFile(const std::string& filename) {
    std::ifstream file(filename);
    if (!file.is_open()) {
        return false;
    }

    std::string label; // na napisy PADDLE, BALL, BLOCKS_COUNT

    // 1. Paletka
    if (!(file >> label >> paddlePosition.x >> paddlePosition.y)) {
        return false;
    }

    // 2. Pilka
    if (!(file >> label >> ballPosition.x >> ballPosition.y >> ballVelocity.x >> ballVelocity.y)) {
        return false;
    }

    // 3. Bloki
    int blocksCount = 0;
    if (!(file >> label >> blocksCount)) {
        return false;
    }

    blocks.clear();
    for (int i = 0; i < blocksCount; ++i) {
        BlockData dane;
        if (!(file >> dane.x >> dane.y >> dane.hp)) {
            return false;
        }
        blocks.push_back(dane);
    }

    file.close();
    return true;
}

inline void GameState::apply(Paletka& paletka, Pilka& pilka, std::vector<Stone>& bloki) const {
    paletka.setPosition(paddlePosition);
    pilka.reset(ballPosition, ballVelocity);

    // stare bloki usuwamy i tworzymy nowe na podstawie wczytanych danych
    bloki.clear();
    sf::Vector2f rozmiar(ROZMIAR_BLOKU_X, ROZMIAR_BLOKU_Y);
    for (const auto& dane : blocks) {
        bloki.emplace_back(sf::Vector2f(dane.x, dane.y), rozmiar, dane.hp);
    }
}