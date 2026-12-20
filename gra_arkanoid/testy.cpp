#include <iostream>
#include <string>
#include <vector>
#include <cmath>
#include <cstdio>   // std::remove - usuwanie pliku testowego
#include "Stone.h"
#include "Paletka.h"
#include "Pilka.h"
#include "GameState.h"

int liczbaTestow = 0;
int zaliczone = 0;

void sprawdz(bool warunek, const std::string& nazwa) {
    liczbaTestow++;
    if (warunek) {
        zaliczone++;
        std::cout << "[OK]   " << nazwa << "\n";
    } else {
        std::cout << "[BLAD] " << nazwa << "\n";
    }
}

// porownanie floatow z mala tolerancja
bool prawieRowne(float a, float b) {
    return std::abs(a - b) < 0.01f;
}

void testStone() {
    std::cout << "\n--- Stone ---\n";
    Stone s({0.f, 0.f}, {50.f, 20.f}, 2);

    sprawdz(s.getHP() == 2, "Stone: start z 2 HP");
    sprawdz(s.getFillColor() == sf::Color::Yellow, "Stone: 2 HP = kolor zolty");
    sprawdz(!s.isDestroyed(), "Stone: na starcie nie zniszczony");

    s.trafienie();
    sprawdz(s.getHP() == 1, "Stone: po trafieniu 1 HP");
    sprawdz(s.getFillColor() == sf::Color::Red, "Stone: 1 HP = kolor czerwony");
    sprawdz(!s.isDestroyed(), "Stone: z 1 HP jeszcze nie zniszczony");

    s.trafienie();
    sprawdz(s.isDestroyed(), "Stone: po drugim trafieniu zniszczony");

    s.trafienie();
    sprawdz(s.getHP() == 0, "Stone: trafienie zniszczonego nic nie zmienia");
}

void testPaletka() {
    std::cout << "\n--- Paletka ---\n";
    Paletka p(400.f, 560.f, 100.f, 20.f, 8.f);

    sprawdz(prawieRowne(p.getSzerokosc(), 100.f) && prawieRowne(p.getWysokosc(), 20.f),
            "Paletka: dobra szerokosc i wysokosc");

    p.moveRight();
    sprawdz(prawieRowne(p.getX(), 408.f), "Paletka: moveRight przesuwa o predkosc");
    p.moveLeft();
    p.moveLeft();
    sprawdz(prawieRowne(p.getX(), 392.f), "Paletka: moveLeft przesuwa o predkosc");

    Paletka lewa(10.f, 560.f, 100.f, 20.f, 8.f);
    lewa.clampToBounds(800.f);
    sprawdz(prawieRowne(lewa.getX(), 50.f), "Paletka: nie wychodzi za lewa krawedz");

    Paletka prawa(790.f, 560.f, 100.f, 20.f, 8.f);
    prawa.clampToBounds(800.f);
    sprawdz(prawieRowne(prawa.getX(), 750.f), "Paletka: nie wychodzi za prawa krawedz");

    p.setPosition({123.f, 456.f});
    sprawdz(prawieRowne(p.getX(), 123.f) && prawieRowne(p.getY(), 456.f), "Paletka: setPosition");
}

void testPilka() {
    std::cout << "\n--- Pilka ---\n";
    Pilka b(400.f, 300.f, 4.f, 3.f, 8.f);
    b.move();
    sprawdz(prawieRowne(b.getX(), 404.f) && prawieRowne(b.getY(), 303.f), "Pilka: move dodaje predkosc");

    Pilka lewa(5.f, 300.f, -4.f, 3.f, 8.f);
    lewa.collideWalls(800.f, 600.f);
    sprawdz(lewa.getVx() > 0.f && prawieRowne(lewa.getX(), 8.f), "Pilka: odbicie od lewej sciany");

    Pilka prawa(795.f, 300.f, 4.f, 3.f, 8.f);
    prawa.collideWalls(800.f, 600.f);
    sprawdz(prawa.getVx() < 0.f && prawieRowne(prawa.getX(), 792.f), "Pilka: odbicie od prawej sciany");

    Pilka sufit(400.f, 5.f, 4.f, -3.f, 8.f);
    sufit.collideWalls(800.f, 600.f);
    sprawdz(sufit.getVy() > 0.f, "Pilka: odbicie od sufitu");

    // paletka na y=560, wysokosc 20 -> gorna krawedz na y=550
    Paletka pal(400.f, 560.f, 100.f, 20.f, 8.f);
    Pilka nadPaletka(400.f, 545.f, 0.f, 3.f, 8.f);
    sprawdz(nadPaletka.collidePaddle(pal), "Pilka: wykrywa kolizje z paletka");
    sprawdz(nadPaletka.getVy() < 0.f, "Pilka: po paletce leci do gory");
    sprawdz(prawieRowne(nadPaletka.getY(), 542.f), "Pilka: po paletce ustawiona tuz nad nia");

    Pilka obok(100.f, 545.f, 0.f, 3.f, 8.f);
    sprawdz(!obok.collidePaddle(pal), "Pilka: brak kolizji gdy jest obok paletki");

    // blok od (0,0) do (100,25), pilka uderza od dolu
    sf::FloatRect blok({0.f, 0.f}, {100.f, 25.f});
    Pilka podBlokiem(50.f, 30.f, 0.f, -3.f, 8.f);
    sprawdz(podBlokiem.collideBlock(blok), "Pilka: wykrywa kolizje z blokiem");
    sprawdz(podBlokiem.getVy() > 0.f, "Pilka: po bloku leci w dol");
    sprawdz(!podBlokiem.collideBlock(blok), "Pilka: nie odbija sie drugi raz od tego samego bloku");

    Pilka daleko(300.f, 300.f, 0.f, -3.f, 8.f);
    sprawdz(!daleko.collideBlock(blok), "Pilka: brak kolizji z daleka od bloku");

    b.reset({10.f, 20.f}, {1.f, -2.f});
    sprawdz(prawieRowne(b.getX(), 10.f) && prawieRowne(b.getVy(), -2.f), "Pilka: reset");
}

void testGameState() {
    std::cout << "\n--- GameState (zapis i odczyt) ---\n";
    Paletka pal(300.f, 560.f, 100.f, 20.f, 8.f);
    Pilka pilka(250.f, 400.f, 4.f, -3.f, 8.f);
    std::vector<Stone> bloki;
    bloki.emplace_back(sf::Vector2f(0.f, 50.f), sf::Vector2f(ROZMIAR_BLOKU_X, ROZMIAR_BLOKU_Y), 3);
    bloki.emplace_back(sf::Vector2f(135.f, 77.f), sf::Vector2f(ROZMIAR_BLOKU_X, ROZMIAR_BLOKU_Y), 1);

    GameState zapis;
    zapis.capture(pal, pilka, bloki);
    sprawdz(zapis.getBlocks().size() == 2, "GameState: capture zapamietal 2 bloki");
    sprawdz(prawieRowne(zapis.getBallVelocity().y, -3.f), "GameState: capture zapamietal predkosc pilki");

    sprawdz(zapis.saveToFile("test_zapis.txt"), "GameState: saveToFile");

    GameState odczyt;
    sprawdz(odczyt.loadFromFile("test_zapis.txt"), "GameState: loadFromFile");
    sprawdz(prawieRowne(odczyt.getPaddlePosition().x, 300.f), "GameState: wczytana pozycja paletki");
    sprawdz(prawieRowne(odczyt.getBallPosition().x, 250.f) && prawieRowne(odczyt.getBallVelocity().x, 4.f),
            "GameState: wczytana pilka");
    sprawdz(odczyt.getBlocks().size() == 2 && odczyt.getBlocks()[1].hp == 1, "GameState: wczytane bloki");

    // apply na "czystych" obiektach
    Paletka nowaPal(0.f, 0.f, 100.f, 20.f, 8.f);
    Pilka nowaPilka(0.f, 0.f, 0.f, 0.f, 8.f);
    std::vector<Stone> noweBloki;
    odczyt.apply(nowaPal, nowaPilka, noweBloki);
    sprawdz(prawieRowne(nowaPal.getX(), 300.f), "GameState: apply ustawia paletke");
    sprawdz(prawieRowne(nowaPilka.getY(), 400.f) && prawieRowne(nowaPilka.getVy(), -3.f), "GameState: apply ustawia pilke");
    sprawdz(noweBloki.size() == 2 && noweBloki[0].getHP() == 3, "GameState: apply odtwarza bloki");

    std::remove("test_zapis.txt");

    GameState brak;
    sprawdz(!brak.loadFromFile("nie_ma_takiego_pliku.txt"), "GameState: brak pliku zwraca false");
}

int main() {
    testStone();
    testPaletka();
    testPilka();
    testGameState();

    std::cout << "\nWYNIK: " << zaliczone << " / " << liczbaTestow << " testow zaliczonych\n";
    if (zaliczone == liczbaTestow) {
        return 0;
    }
    return 1;
}