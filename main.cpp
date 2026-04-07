#include <SFML/Graphics.hpp>
#include <cstdlib>
#include <ctime>
#include "Game.h"

int main() {
    std::srand(static_cast<unsigned>(std::time(nullptr)));

    sf::RenderWindow window(sf::VideoMode({950, 550}), "Battleship Game");
    window.setFramerateLimit(60);

    Game game;
    game.init();

    while (window.isOpen()) {
        while (const std::optional event = window.pollEvent()) {
            if (event->is<sf::Event::Closed>())
                window.close();

            if (const auto* mouseEvent = event->getIf<sf::Event::MouseButtonPressed>()) {
                if (mouseEvent->button == sf::Mouse::Button::Left) {
                    game.handleMouseClick(mouseEvent->position.x, mouseEvent->position.y);
                }
            }
        }

        game.update(window); 
        game.enemyMove(); 

        window.clear(sf::Color(245, 247, 250)); 
        game.draw(window); 
        window.display();
    }
    return 0;
}