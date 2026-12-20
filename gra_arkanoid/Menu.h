#pragma once
#include <SFML/Graphics.hpp>
#include <iostream>
#include <vector>
#include <string>

const int MAX_LICZBA_POZIOMOW = 4; // ile opcji jest w menu

class Menu {
private:
    int selectedItem;
    sf::Font font;
    std::vector<sf::Text> menu; // w SFML 3 sf::Text nie ma pustego konstruktora, dlatego vector zamiast tablicy

public:
    Menu(float width, float height);
    void przesunG();
    void przesunD();
    int getSelectedItem() const { return selectedItem; }
    int sprawdzMysz(sf::Vector2f pozycja) const; // numer opcji pod kursorem albo -1
    void ustawZaznaczenie(int numer);
    void draw(sf::RenderTarget& target) const;
    void drawWyniki(sf::RenderTarget& target, int ostatniWynik, int najlepszyWynik) const;
};

inline Menu::Menu(float width, float height) {
    selectedItem = 0;

    // czcionka: najpierw obok pliku gry, potem z folderu systemowego (Windows albo macOS)
    if (!font.openFromFile("arial.ttf")) {
        if (!font.openFromFile("C:/Windows/Fonts/arial.ttf")) {
            if (!font.openFromFile("/System/Library/Fonts/Supplemental/Arial.ttf")) {
                std::cout << "Nie udalo sie wczytac czcionki arial.ttf\n";
            }
        }
    }

    std::string napisy[MAX_LICZBA_POZIOMOW] = {"Nowa gra", "Wczytaj gre", "Wyniki", "Wyjscie"};

    for (int i = 0; i < MAX_LICZBA_POZIOMOW; i++) {
        sf::Text tekst(font, napisy[i], 40);
        tekst.setFillColor(sf::Color::White);
        tekst.setPosition({width / 3.f, height / (MAX_LICZBA_POZIOMOW + 1) * (i + 1)});
        menu.push_back(tekst);
    }

    menu[0].setFillColor(sf::Color::Cyan); // na starcie zaznaczona pierwsza opcja
}

inline void Menu::przesunG() {
    if (selectedItem > 0) {
        menu[selectedItem].setFillColor(sf::Color::White);
        selectedItem--;
        menu[selectedItem].setFillColor(sf::Color::Cyan);
    }
}

inline void Menu::przesunD() {
    if (selectedItem < MAX_LICZBA_POZIOMOW - 1) {
        menu[selectedItem].setFillColor(sf::Color::White);
        selectedItem++;
        menu[selectedItem].setFillColor(sf::Color::Cyan);
    }
}

inline int Menu::sprawdzMysz(sf::Vector2f pozycja) const {
    for (int i = 0; i < MAX_LICZBA_POZIOMOW; i++) {
        if (menu[i].getGlobalBounds().contains(pozycja)) {
            return i;
        }
    }
    return -1;
}

inline void Menu::ustawZaznaczenie(int numer) {
    if (numer < 0 || numer >= MAX_LICZBA_POZIOMOW) {
        return;
    }
    menu[selectedItem].setFillColor(sf::Color::White);
    selectedItem = numer;
    menu[selectedItem].setFillColor(sf::Color::Cyan);
}

inline void Menu::draw(sf::RenderTarget& target) const {
    for (int i = 0; i < MAX_LICZBA_POZIOMOW; i++) {
        target.draw(menu[i]);
    }
}

inline void Menu::drawWyniki(sf::RenderTarget& target, int ostatniWynik, int najlepszyWynik) const {
    std::string napis = "WYNIKI\n\n";
    napis += "Ostatni wynik: " + std::to_string(ostatniWynik) + "\n";
    napis += "Najlepszy wynik: " + std::to_string(najlepszyWynik) + "\n\n";
    napis += "ESC albo klikniecie - powrot do menu";

    sf::Text tekst(font, napis, 30);
    tekst.setFillColor(sf::Color::White);
    tekst.setPosition({100.f, 100.f});
    target.draw(tekst);
}