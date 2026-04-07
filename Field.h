#pragma once
#include <SFML/Graphics.hpp>
#include <vector>

enum CellState { EMPTY, SHIP, MISS, WOUNDED, HIT };

class Field {
private:
    CellState field[10][10];

public:
    Field();
    void draw(sf::RenderWindow &window, int offsetX, int offsetY, bool isEnemy);
    void generateShipsRandomly();
    bool canPlaceShip(int x, int y, int size, bool horizontal);
    int shoot(int x, int y);
    bool checkAndSink(int x, int y); 
    bool isCellAvailable(int x, int y);
    int getAliveShipCells();
};