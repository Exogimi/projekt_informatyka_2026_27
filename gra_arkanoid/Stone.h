#pragma once
#include <SFML/Graphics.hpp>
#include <iostream>
#include <array>

class Stone : public sf::RectangleShape {
private:
    int m_punktyZycia;
    bool m_jestZniszczony;
    static const std::array<sf::Color, 4> m_colorLUT;

public:
    Stone(sf::Vector2f startPos, sf::Vector2f rozmiar, int L);
    void trafienie();
    void aktualizujKolor();
    bool isDestroyed() const{return m_jestZniszczony;}
    int getHP() const {return m_punktyZycia;}
    void draw(sf::RenderTarget& target) const;
};

inline const std::array<sf::Color, 4> Stone::m_colorLUT = {
    sf::Color::Transparent, // L = 0
    sf::Color::Red,         // L = 1
    sf::Color::Yellow,      // L = 2
    sf::Color::Blue         // L = 3
};

inline Stone::Stone(sf::Vector2f startPos, sf::Vector2f rozmiar, int L)
    : m_punktyZycia(L), m_jestZniszczony(false) {
    this->setPosition(startPos);
    this->setSize(rozmiar);
    setOutlineThickness(1.f);
    aktualizujKolor();
}

inline void Stone::trafienie() {
    if (m_jestZniszczony) {
        return;
    }
    m_punktyZycia--;
    aktualizujKolor();

    if (m_punktyZycia <= 0) {
        m_jestZniszczony = true;
    }
}

inline void Stone::aktualizujKolor() {
    if (m_punktyZycia >= 0 && m_punktyZycia < 4) {
        setFillColor(m_colorLUT[m_punktyZycia]);
    }
}

inline void Stone::draw(sf::RenderTarget& target) const {
    if (m_jestZniszczony == false) {
        target.draw(*this);
    }
}