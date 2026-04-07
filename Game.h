#pragma once
#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include <optional>
#include "Field.h"

enum class GameState { Menu, Rules, PlayerTurn, EnemyTurn, Victory, Defeat };

class Game {
private:
    Field playerField;
    Field enemyField;
    GameState state;
    sf::Font font;
    bool hasFont;

    sf::Clock aiClock;
    bool aiThinking = false;
    sf::Vector2i lastHit = {-1, -1};
    bool hunting = false;

    sf::SoundBuffer shotBuffer, splashBuffer, sinkBuffer, clickBuffer;
    std::optional<sf::Sound> shotSound, splashSound, sinkSound, clickSound;

    sf::RectangleShape btnPlay, btnRules, btnBack, restartBtn;

public:
    Game() : state(GameState::Menu), hasFont(false) {}
    void init();
    void restart();
    void draw(sf::RenderWindow &window);
    void handleMouseClick(int mouseX, int mouseY);
    void enemyMove();
    void checkWinCondition();
    void update(sf::RenderWindow &window);
    void playResultSound(int result);
};