#include <SFML/Graphics.hpp>
#include <iostream>
#include "Game.h"
#include "Menu.h"
#include "Stale.h"

// Nazwa AppState zamiast GameState, bo GameState to juz nasza klasa do zapisu gry (projekt 7).
enum class AppState { Menu, Playing, Scores, Exiting };

int main() {
    sf::RenderWindow window(sf::VideoMode({(unsigned)SZEROKOSC, (unsigned)WYSOKOSC}), "Arkanoid");
    window.setFramerateLimit(60);

    Menu menu(window.getSize().x, window.getSize().y);
    Game game; // laduje bloki, paletke i pilke
    AppState currentState = AppState::Menu;
    sf::Clock deltaClock;

    int ostatniWynik = 0;
    int najlepszyWynik = 0;

    while (window.isOpen()) {
        sf::Time dt = deltaClock.restart();

        // ---------- obsluga zdarzen ----------
        while (const std::optional event = window.pollEvent()) {
            if (event->is<sf::Event::Closed>()) {
                window.close();
            }

            bool wybranoOpcje = false;

            if (const auto* keyPressed = event->getIf<sf::Event::KeyPressed>()) {

                if (currentState == AppState::Menu) {
                    if (keyPressed->scancode == sf::Keyboard::Scancode::Up) {
                        menu.przesunG();
                    }
                    if (keyPressed->scancode == sf::Keyboard::Scancode::Down) {
                        menu.przesunD();
                    }
                    if (keyPressed->scancode == sf::Keyboard::Scancode::Enter) {
                        wybranoOpcje = true;
                    }
                }
                else if (currentState == AppState::Playing) {
                    if (keyPressed->scancode == sf::Keyboard::Scancode::Escape) {
                        currentState = AppState::Menu; // powrot do menu
                    }
                    if (keyPressed->scancode == sf::Keyboard::Scancode::F5 ||
                        keyPressed->scancode == sf::Keyboard::Scancode::S) {
                        if (game.zapiszGre("zapis.txt")) {
                            std::cout << "Gra zapisana!\n";
                        } else {
                            std::cout << "Blad zapisu do pliku!\n";
                        }
                    }
                    if (keyPressed->scancode == sf::Keyboard::Scancode::P) {
                        game.pokazStan();
                    }
                }
                else if (currentState == AppState::Scores) {
                    if (keyPressed->scancode == sf::Keyboard::Scancode::Escape ||
                        keyPressed->scancode == sf::Keyboard::Scancode::Enter) {
                        currentState = AppState::Menu;
                    }
                }
            }

            if (const auto* ruch = event->getIf<sf::Event::MouseMoved>()) {
                if (currentState == AppState::Menu) {
                    sf::Vector2f pozycja = window.mapPixelToCoords(ruch->position);
                    menu.ustawZaznaczenie(menu.sprawdzMysz(pozycja));
                }
            }

            if (const auto* klik = event->getIf<sf::Event::MouseButtonPressed>()) {
                if (klik->button == sf::Mouse::Button::Left) {
                    sf::Vector2f pozycja = window.mapPixelToCoords(klik->position);
                    if (currentState == AppState::Menu) {
                        int numer = menu.sprawdzMysz(pozycja);
                        if (numer != -1) {
                            menu.ustawZaznaczenie(numer);
                            wybranoOpcje = true;
                        }
                    }
                    else if (currentState == AppState::Scores) {
                        currentState = AppState::Menu;
                    }
                }
            }

            if (wybranoOpcje) {
                if (menu.getSelectedItem() == 0) {        // Nowa gra
                    game.nowaGra();
                    currentState = AppState::Playing;
                }
                else if (menu.getSelectedItem() == 1) {   // Wczytaj gre
                    if (game.wczytajGre("zapis.txt")) {
                        std::cout << "Gra wczytana!\n";
                        currentState = AppState::Playing;
                    } else {
                        std::cout << "Nie udalo sie wczytac gry (brak pliku zapis.txt?)\n";
                    }
                }
                else if (menu.getSelectedItem() == 2) {   // Wyniki
                    currentState = AppState::Scores;
                }
                else if (menu.getSelectedItem() == 3) {   // Wyjscie
                    currentState = AppState::Exiting;
                }
            }
        }

        if (currentState == AppState::Exiting) {
            window.close();
            break;
        }

        // ---------- logika (update) ----------
        if (currentState == AppState::Playing) {
            game.update(dt);

            if (game.czyKoniec()) {
                ostatniWynik = game.getPunkty();
                if (ostatniWynik > najlepszyWynik) {
                    najlepszyWynik = ostatniWynik;
                }
                currentState = AppState::Scores; // po koncu gry pokazujemy wyniki
            }
        }

        // ---------- rysowanie (render) ----------
        window.clear(sf::Color(20, 20, 30));
        if (currentState == AppState::Menu) {
            menu.draw(window);
        }
        else if (currentState == AppState::Playing) {
            game.render(window);
        }
        else if (currentState == AppState::Scores) {
            menu.drawWyniki(window, ostatniWynik, najlepszyWynik);
        }
        window.display();
    }

    return 0;
}