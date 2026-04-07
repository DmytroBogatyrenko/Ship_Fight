#include "Field.h"
#include <cstdlib>

Field::Field() {
    for (int i = 0; i < 10; ++i)
        for (int j = 0; j < 10; ++j) field[i][j] = EMPTY;
}

void Field::draw(sf::RenderWindow &window, int offsetX, int offsetY, bool isEnemy) {
    for (int i = 0; i < 10; ++i) {
        for (int j = 0; j < 10; ++j) {
            sf::RectangleShape cell({38.f, 38.f});
            cell.setPosition({(float)offsetX + i * 40, (float)offsetY + j * 40});
            cell.setOutlineThickness(1.f);
            cell.setOutlineColor(sf::Color(200, 200, 200, 150));
            cell.setFillColor(sf::Color::White);

            if (field[i][j] == SHIP && !isEnemy) cell.setFillColor(sf::Color(46, 204, 113));
            window.draw(cell);

            if (field[i][j] == MISS) {
                sf::CircleShape dot(5.f);
                dot.setFillColor(sf::Color(52, 152, 219));
                dot.setOrigin({5.f, 5.f});
                dot.setPosition({(float)offsetX + i * 40 + 20, (float)offsetY + j * 40 + 20});
                window.draw(dot);
            } 
            else if (field[i][j] == WOUNDED) {
                cell.setFillColor(sf::Color(255, 204, 0));
                window.draw(cell);
            }
            else if (field[i][j] == HIT) {
                cell.setFillColor(sf::Color(231, 76, 60)); 
                window.draw(cell);
            }
        }
    }
}

int Field::shoot(int x, int y) {
    if (x < 0 || x >= 10 || y < 0 || y >= 10) return -1;
    
    if (field[x][y] == SHIP) {
        field[x][y] = WOUNDED;
        bool sunk = checkAndSink(x, y); 
        return sunk ? 2 : 1; 
    } else if (field[x][y] == EMPTY) {
        field[x][y] = MISS;
        return 0; 
    }
    return -1;
}

bool Field::checkAndSink(int x, int y) {
    std::vector<sf::Vector2i> shipCells;
    int dx[] = {1, -1, 0, 0}, dy[] = {0, 0, 1, -1};
    shipCells.push_back({x, y});

    for (int dir = 0; dir < 4; ++dir) {
        int nx = x + dx[dir], ny = y + dy[dir];
        while (nx >= 0 && nx < 10 && ny >= 0 && ny < 10 && (field[nx][ny] == SHIP || field[nx][ny] == WOUNDED || field[nx][ny] == HIT)) {
            shipCells.push_back({nx, ny});
            nx += dx[dir]; ny += dy[dir];
        }
    }

    bool isSunk = true;
    for (auto& c : shipCells) {
        if (field[c.x][c.y] == SHIP) isSunk = false;
    }

    if (isSunk) {
        for (auto& c : shipCells) field[c.x][c.y] = HIT; 
        return true;
    }
    return false; 
}

void Field::generateShipsRandomly() {
    for (int i = 0; i < 10; ++i)
        for (int j = 0; j < 10; ++j) field[i][j] = EMPTY;

    int shipSizes[] = {4, 3, 3, 2, 2, 2, 1, 1, 1, 1};
    for (int size : shipSizes) {
        bool placed = false;
        while (!placed) {
            int x = std::rand() % 10, y = std::rand() % 10;
            bool hor = std::rand() % 2;
            if (canPlaceShip(x, y, size, hor)) {
                for (int i = 0; i < size; ++i) {
                    if (hor) field[x + i][y] = SHIP;
                    else field[x][y + i] = SHIP;
                }
                placed = true;
            }
        }
    }
}

bool Field::canPlaceShip(int x, int y, int size, bool horizontal) {
    if (horizontal && x + size > 10) return false;
    if (!horizontal && y + size > 10) return false;
    for (int i = -1; i <= size; ++i) {
        for (int j = -1; j <= 1; ++j) {
            int nx = horizontal ? x + i : x + j;
            int ny = horizontal ? y + j : y + i;
            if (nx >= 0 && nx < 10 && ny >= 0 && ny < 10) {
                if (field[nx][ny] != EMPTY) return false;
            }
        }
    }
    return true;
}

bool Field::isCellAvailable(int x, int y) {
    return (field[x][y] == EMPTY || field[x][y] == SHIP);
}

int Field::getAliveShipCells() {
    int count = 0;
    for (int i = 0; i < 10; ++i)
        for (int j = 0; j < 10; ++j)
            if (field[i][j] == SHIP) count++;
    return count;
}