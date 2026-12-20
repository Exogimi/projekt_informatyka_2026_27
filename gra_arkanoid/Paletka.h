#pragma once
#include <iostream>
#include <SFML/Graphics.hpp>

class Paletka {
private:
    float x, y;
    float szerokosc;
    float wysokosc;
    float predkosc;
    sf::RectangleShape shape;

public:
    Paletka(float sx, float sy, float w, float h, float speed);
    void moveLeft();
    void moveRight();
    void clampToBounds(float width);
    void setPosition(sf::Vector2f pos);
    void draw(sf::RenderTarget& target) const;
    float getX() const { return x; }
    float getY() const { return y; }
    float getSzerokosc() const { return szerokosc; }
    float getWysokosc() const { return wysokosc; }
};

inline Paletka::Paletka(float sx, float sy, float w, float h, float speed) {
    x = sx;
    y = sy;
    szerokosc = w;
    wysokosc = h;
    predkosc = speed;
    shape.setSize({szerokosc, wysokosc});
    shape.setOrigin({szerokosc / 2.f, wysokosc / 2.f});
    shape.setPosition({x, y});
    shape.setFillColor(sf::Color::Green);
}

inline void Paletka::moveLeft() {
    x -= predkosc;
    shape.setPosition({x, y});
}

inline void Paletka::moveRight() {
    x += predkosc;
    shape.setPosition({x, y});
}

inline void Paletka::clampToBounds(float width) {
    float pol = szerokosc / 2.f;
    if (x - pol < 0.f) {
        x = pol;
    }
    if (x + pol > width) {
        x = width - pol;
    }
    shape.setPosition({x, y});
}

inline void Paletka::setPosition(sf::Vector2f pos) {
    x = pos.x;
    y = pos.y;
    shape.setPosition({x, y});
}

inline void Paletka::draw(sf::RenderTarget& target) const {
    target.draw(shape);
}