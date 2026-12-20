#pragma once
#include <iostream>
#include <cmath>
#include <SFML/Graphics.hpp>
#include "Paletka.h"

class Pilka {
private:
    float x, y;
    float vx, vy;
    float radius;
    sf::CircleShape shape;

public:
    Pilka(float sx, float sy, float vX, float vY, float r);
    void move();
    void bounceX();
    void bounceY();
    void collideWalls(float width, float height);
    bool collidePaddle(const Paletka& p);
    bool collideBlock(const sf::FloatRect& blok);
    void reset(sf::Vector2f pos, sf::Vector2f vel);
    void draw(sf::RenderTarget& target) const;
    float getX() const { return x; }
    float getY() const { return y; }
    float getVx() const { return vx; }
    float getVy() const { return vy; }
    float getRadius() const { return radius; }
};

inline Pilka::Pilka(float sx, float sy, float vX, float vY, float r) {
    x = sx;
    y = sy;
    radius = r;
    vx = vX;
    vy = vY;
    shape.setRadius(radius);
    shape.setOrigin({radius, radius});
    shape.setPosition({x, y});
    shape.setFillColor(sf::Color::White);
}

inline void Pilka::move() {
    x += vx;
    y += vy;
    shape.setPosition({x, y});
}

inline void Pilka::bounceX() {
    vx = -vx;
}

inline void Pilka::bounceY() {
    vy = -vy;
}

inline void Pilka::collideWalls(float width, float height) {
    if (x - radius <= 0.f) {
        x = radius;
        bounceX();
        std::cout << "Odbicie - lewa ściana\n";
    } else if (x + radius >= width) {
        x = width - radius;
        bounceX();
        std::cout << "Odbicie - prawa ściana\n";
    }
    if (y - radius <= 0.f) {
        y = radius;
        bounceY();
        std::cout << "Odbicie - sufit\n";
    }
}

inline bool Pilka::collidePaddle(const Paletka& p) {
    float palX = p.getX();
    float palY = p.getY();
    float palW = p.getSzerokosc();
    float palH = p.getWysokosc();
    bool horizontalMatch = (x >= palX - palW / 2.f) && (x <= palX + palW / 2.f);
    bool verticalMatch = (y + radius >= palY - palH / 2.f) && (y - radius < palY - palH / 2.f);

    if (horizontalMatch && verticalMatch) {
        vy = -std::abs(vy);
        y = (palY - palH / 2.f) - radius;
        shape.setPosition({x, y});
        return true;
    }
    return false;
}

inline bool Pilka::collideBlock(const sf::FloatRect& blok) {
    float lewa = blok.position.x;
    float prawa = blok.position.x + blok.size.x;
    float gora = blok.position.y;
    float dol = blok.position.y + blok.size.y;

    // czy pilka (razem z promieniem) nachodzi na blok
    bool nachodzi = (x + radius >= lewa) && (x - radius <= prawa) &&
                    (y + radius >= gora) && (y - radius <= dol);
    if (!nachodzi) {
        return false;
    }

    // odbijamy tylko wtedy, gdy pilka leci W STRONE bloku,
    // dzieki temu nie odbije sie kilka razy od tego samego bloku pod rzad
    float srodekBlokuY = (gora + dol) / 2.f;
    if (vy < 0.f && y > srodekBlokuY) { // uderzenie od dolu
        bounceY();
        return true;
    }
    if (vy > 0.f && y < srodekBlokuY) { // uderzenie od gory
        bounceY();
        return true;
    }
    return false;
}

inline void Pilka::reset(sf::Vector2f pos, sf::Vector2f vel) {
    x = pos.x;
    y = pos.y;
    vx = vel.x;
    vy = vel.y;
    shape.setPosition({x, y});
}

inline void Pilka::draw(sf::RenderTarget& target) const {
    target.draw(shape);
}