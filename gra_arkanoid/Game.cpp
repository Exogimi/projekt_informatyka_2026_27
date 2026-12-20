#include "Game.h"
#include <iostream>
#include "GameState.h"
#include "Stone.h"
#include "Stale.h"

Game::Game()
    : m_paletka(SZEROKOSC / 2.f, WYSOKOSC - 40.f, 100.f, 20.f, 8.f),
      m_pilka(SZEROKOSC / 2.f, WYSOKOSC / 2.f, 4.f, 3.f, 8.f),
      m_frameCount(0),
      m_koniecGry(false),
      m_punkty(0) {
    nowaGra();
}

void Game::nowaGra() {
    m_paletka = Paletka(SZEROKOSC / 2.f, WYSOKOSC - 40.f, 100.f, 20.f, 8.f);
    m_pilka = Pilka(SZEROKOSC / 2.f, WYSOKOSC / 2.f, 4.f, 3.f, 8.f);
    m_frameCount = 0;
    m_koniecGry = false;
    m_punkty = 0;

    // stale ILOSC_KOLUMN, ILOSC_WIERSZY, ROZMIAR_BLOKU_X/Y sa w Stale.h
    m_bloki.clear();
    for (int y = 0; y < ILOSC_WIERSZY; ++y) {
        for (int x = 0; x < ILOSC_KOLUMN; ++x) {
            float posX = x * (ROZMIAR_BLOKU_X + PRZERWA);
            float posY = 50.f + y * (ROZMIAR_BLOKU_Y + PRZERWA);
            int L = (y < 1) ? 3 : (y < 3) ? 2 : 1;
            m_bloki.emplace_back(sf::Vector2f(posX, posY), sf::Vector2f(ROZMIAR_BLOKU_X, ROZMIAR_BLOKU_Y), L);
        }
    }
}

void Game::update(sf::Time dt) {
    if (m_koniecGry) {
        return;
    }

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::A) || sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Left)) {
        m_paletka.moveLeft();
    }
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::D) || sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Right)) {
        m_paletka.moveRight();
    }

    m_paletka.clampToBounds(SZEROKOSC);
    m_pilka.move();
    m_pilka.collideWalls(SZEROKOSC, WYSOKOSC);

    m_frameCount++;
    if (m_frameCount % 60 == 0) {
        std::cout << "x=" << m_pilka.getX() << " y=" << m_pilka.getY()
                  << " vx=" << m_pilka.getVx() << " vy=" << m_pilka.getVy() << std::endl;
    }

    if (m_pilka.collidePaddle(m_paletka)) {
        std::cout << "HIT PADDLE\n";
    }

    for (auto& blok : m_bloki) {
        if (!blok.isDestroyed()) {
            if (m_pilka.collideBlock(blok.getGlobalBounds())) {
                blok.trafienie();
                m_punkty++;
                std::cout << "Odbicie - blok\n";
                break;
            }
        }
    }

    for (auto it = m_bloki.begin(); it != m_bloki.end(); ) {
        if (it->isDestroyed()) {
            it = m_bloki.erase(it);
        } else {
            ++it;
        }
    }

    if (m_bloki.empty()) {
        std::cout << "WYGRANA! Wszystkie bloki zbite\n";
        m_koniecGry = true;
    }

    if (m_pilka.getY() - m_pilka.getRadius() > WYSOKOSC) {
        std::cout << "MISS! KONIEC GRY\n";
        m_koniecGry = true;
    }
}

void Game::render(sf::RenderTarget& target) {
    m_paletka.draw(target);
    m_pilka.draw(target);
    for (const auto& blok : m_bloki) {
        blok.draw(target);
    }
}

void Game::pokazStan() const {
    GameState snapshot;
    snapshot.capture(m_paletka, m_pilka, m_bloki);
    std::cout << "Aktualna sytuacja na planszy:\n"
              << "Paletka: (" << snapshot.getPaddlePosition().x << ", " << snapshot.getPaddlePosition().y << ")\n"
              << "Pilka: (" << snapshot.getBallPosition().x << ", " << snapshot.getBallPosition().y << ") "
              << "predkosc: (" << snapshot.getBallVelocity().x << ", " << snapshot.getBallVelocity().y << ")\n"
              << "Aktywne bloki: " << snapshot.getBlocks().size() << "\n";
}

bool Game::zapiszGre(const std::string& filename) const {
    GameState snapshot;
    snapshot.capture(m_paletka, m_pilka, m_bloki);
    return snapshot.saveToFile(filename);
}

bool Game::wczytajGre(const std::string& filename) {
    GameState stan;
    if (!stan.loadFromFile(filename)) {
        return false;
    }
    stan.apply(m_paletka, m_pilka, m_bloki);
    m_frameCount = 0;
    m_koniecGry = false;
    m_punkty = 0;
    return true;
}