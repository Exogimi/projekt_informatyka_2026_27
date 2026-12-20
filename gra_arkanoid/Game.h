#pragma once
#include <SFML/Graphics.hpp>
#include <vector>
#include <string>
#include "Paletka.h"
#include "Pilka.h"
#include "Stone.h"

class Game {
private:
    Paletka m_paletka;
    Pilka m_pilka;
    std::vector<Stone> m_bloki;
    int m_frameCount;
    bool m_koniecGry;
    int m_punkty;


public:
    Game();
    void nowaGra();
    void update(sf::Time dt);
    void render(sf::RenderTarget& target);
    void pokazStan() const;
    bool zapiszGre(const std::string& filename) const;
    bool wczytajGre(const std::string& filename);
    bool czyKoniec() const { return m_koniecGry; }
    int getPunkty() const { return m_punkty; }
};