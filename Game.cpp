#include "Game.h"
#include <iostream>

namespace Theme {
    const sf::Color Background(245, 247, 250);
    const sf::Color Text(44, 62, 80);
    const sf::Color Title(52, 152, 219);
    const sf::Color BtnPlay(46, 204, 113);
    const sf::Color BtnPlayHover(39, 174, 96);
    const sf::Color BtnRules(155, 89, 182);
    const sf::Color BtnRulesHover(142, 68, 173);
    const sf::Color BtnBack(149, 165, 166);
    const sf::Color BtnBackHover(127, 140, 141);
    const sf::Color BtnRestart(231, 76, 60);
    const sf::Color BtnRestartHover(192, 57, 43);
    const sf::Color UIOverlay(255, 255, 255, 220);
}

void Game::init() {
    if (font.openFromFile("arial.ttf")) hasFont = true;

    if (shotBuffer.loadFromFile("cannon.wav")) shotSound.emplace(shotBuffer);
    if (splashBuffer.loadFromFile("splash.wav")) splashSound.emplace(splashBuffer); 
    if (sinkBuffer.loadFromFile("sonar.wav")) sinkSound.emplace(sinkBuffer);       
    if (clickBuffer.loadFromFile("click.wav")) clickSound.emplace(clickBuffer);

    btnPlay.setSize({220.f, 60.f}); btnPlay.setPosition({365.f, 200.f});
    btnRules.setSize({220.f, 60.f}); btnRules.setPosition({365.f, 280.f});
    btnBack.setSize({120.f, 40.f}); btnBack.setPosition({20.f, 490.f});
    restartBtn.setSize({160.f, 50.f}); restartBtn.setPosition({395.f, 420.f});

    restart();
}

void Game::playResultSound(int result) {
    if (result == 0) { if (splashSound) splashSound->play(); } // Промах (splash.wav)
    else if (result == 1) { if (sinkSound) sinkSound->play(); } // Ранив (sonar.wav)
    else if (result == 2) { if (shotSound) shotSound->play(); } // Вбив (cannon.wav)
}

void Game::restart() {
    playerField.generateShipsRandomly();
    enemyField.generateShipsRandomly();
    state = GameState::Menu;
    hunting = false;
    lastHit = {-1, -1};
}

void Game::draw(sf::RenderWindow &window) {
    window.clear(Theme::Background);

    if (state == GameState::Menu) {
        if (hasFont) {
            sf::Text title(font, "SEA BATTLE", 70);
            title.setPosition({290.f, 60.f});
            title.setFillColor(Theme::Title);
            title.setStyle(sf::Text::Bold);
            window.draw(title);

            auto drawButtonText = [&](sf::RectangleShape& btn, const std::string& str, int size) {
                sf::Text txt(font, str, size);
                sf::FloatRect textBounds = txt.getLocalBounds();
                txt.setOrigin({textBounds.size.x / 2.f, textBounds.size.y / 2.f});
                txt.setPosition({btn.getPosition().x + btn.getSize().x / 2.f, btn.getPosition().y + btn.getSize().y / 2.f - 5.f});
                txt.setFillColor(sf::Color::White);
                window.draw(txt);
            };

            window.draw(btnPlay); drawButtonText(btnPlay, "PLAY", 28);
            window.draw(btnRules); drawButtonText(btnRules, "RULES", 28);
        }
    } 
    else if (state == GameState::Rules) {
        sf::RectangleShape bg({950.f, 550.f});
        bg.setFillColor(Theme::UIOverlay);
        window.draw(bg);

        if (hasFont) {
            sf::Text rTitle(font, "GAME RULES", 40);
            rTitle.setPosition({360.f, 40.f});
            rTitle.setFillColor(Theme::Text);
            rTitle.setStyle(sf::Text::Bold | sf::Text::Underlined);
            window.draw(rTitle);

            sf::Text rBody(font, 
            "COLORS & RULES:\n"
            "- BLUE DOT: You missed.\n"
            "- YELLOW: Ship is WOUNDED. Keep shooting it.\n"
            "- RED: Ship is SUNK.\n\n"
            "GOAL:\n"
            "Destroy all enemy ships to win the battle.\n"
            "If you hit a ship, you get an extra turn.", 22);
            rBody.setPosition({120.f, 130.f});
            rBody.setFillColor(Theme::Text);
            rBody.setLineSpacing(1.2f);
            window.draw(rBody);

            window.draw(btnBack);
            sf::Text txtBack(font, "BACK", 22);
            txtBack.setFillColor(sf::Color::White);
            sf::FloatRect tb = txtBack.getLocalBounds();
            txtBack.setOrigin({tb.size.x / 2.f, tb.size.y / 2.f});
            txtBack.setPosition({btnBack.getPosition().x + btnBack.getSize().x / 2.f, btnBack.getPosition().y + btnBack.getSize().y / 2.f - 3.f});
            window.draw(txtBack);
        }
    } 
    else {
        playerField.draw(window, 50, 100, false);   
        enemyField.draw(window, 500, 100, true);    

        window.draw(btnBack);
        if (hasFont) {
            sf::Text txtMenu(font, "MENU", 22);
            txtMenu.setFillColor(sf::Color::White);
            sf::FloatRect tb = txtMenu.getLocalBounds();
            txtMenu.setOrigin({tb.size.x / 2.f, tb.size.y / 2.f});
            txtMenu.setPosition({btnBack.getPosition().x + btnBack.getSize().x / 2.f, btnBack.getPosition().y + btnBack.getSize().y / 2.f - 3.f});
            window.draw(txtMenu);

            sf::Text status(font, (state == GameState::PlayerTurn ? ">> YOUR TURN" : ">> BOT THINKING..."), 26);
            status.setPosition({360.f, 30.f});
            status.setFillColor(state == GameState::PlayerTurn ? Theme::BtnPlay : Theme::BtnRules);
            status.setStyle(sf::Text::Bold);
            window.draw(status);
        }

        if (state == GameState::Victory || state == GameState::Defeat) {
            sf::RectangleShape bg({950.f, 550.f});
            bg.setFillColor(sf::Color(0, 0, 0, 150));
            window.draw(bg);

            if (hasFont) {
                sf::Text res(font, state == GameState::Victory ? "VICTORY!" : "DEFEAT...", 80);
                res.setFillColor(state == GameState::Victory ? Theme::BtnPlay : Theme::BtnRestart);
                res.setStyle(sf::Text::Bold);
                sf::FloatRect rb = res.getLocalBounds();
                res.setOrigin({rb.size.x / 2.f, rb.size.y / 2.f});
                res.setPosition({475.f, 250.f});
                window.draw(res);

                window.draw(restartBtn);
                sf::Text txtRestart(font, "RESTART", 28);
                txtRestart.setFillColor(sf::Color::White);
                sf::FloatRect rtb = txtRestart.getLocalBounds();
                txtRestart.setOrigin({rtb.size.x / 2.f, rtb.size.y / 2.f});
                txtRestart.setPosition({restartBtn.getPosition().x + restartBtn.getSize().x / 2.f, restartBtn.getPosition().y + restartBtn.getSize().y / 2.f - 5.f});
                window.draw(txtRestart);
            }
        }

        if (state == GameState::EnemyTurn && aiThinking) {
            sf::Text thinkingTxt(font, "Bot is calculating path...", 20);
            thinkingTxt.setPosition({350.f, 70.f});
            thinkingTxt.setFillColor(sf::Color(100, 100, 100));
            window.draw(thinkingTxt);
            
            sf::RectangleShape bar({(aiClock.getElapsedTime().asSeconds() / 5.0f) * 200.f, 5.f});
            bar.setPosition({375.f, 100.f});
            bar.setFillColor(sf::Color::Red);
            window.draw(bar);
        }
    }
}

void Game::handleMouseClick(int mouseX, int mouseY) {
    sf::Vector2f mPos = {(float)mouseX, (float)mouseY};

    if (state == GameState::Menu) {
        if (btnPlay.getGlobalBounds().contains(mPos)) {
            if (clickSound) clickSound->play();
            restart();                  
            state = GameState::PlayerTurn; 
            return; 
        }
        if (btnRules.getGlobalBounds().contains(mPos)) {
            if (clickSound) clickSound->play();
            state = GameState::Rules;
            return;
        }
    }

    if (btnBack.getGlobalBounds().contains(mPos)) {
        if (clickSound) clickSound->play();
        state = GameState::Menu;
        return;
    }

    if (state == GameState::PlayerTurn) {
        int cx = (mouseX - 500) / 40;
        int cy = (mouseY - 100) / 40;

        if (cx >= 0 && cx < 10 && cy >= 0 && cy < 10) {
            int result = enemyField.shoot(cx, cy);

            if (result != -1) {
                playResultSound(result);

                if (result == 1 || result == 2) { 
                    checkWinCondition();
                } 
                else if (result == 0) { 
                    state = GameState::EnemyTurn;
                    aiClock.restart(); 
                    aiThinking = true;
                }
            }
        }
    }

    if ((state == GameState::Victory || state == GameState::Defeat) && restartBtn.getGlobalBounds().contains(mPos)) {
        if (clickSound) clickSound->play();
        restart();
        state = GameState::PlayerTurn;
    }
}

void Game::enemyMove() {
    if (state != GameState::EnemyTurn) { aiThinking = false; return; }

    if (!aiThinking) { aiClock.restart(); aiThinking = true; }
    if (aiClock.getElapsedTime().asSeconds() < 5.0f) return; 

    int x, y;
    bool shotMade = false;

    if (hunting && lastHit.x != -1) {
        int dx[] = {1, -1, 0, 0};
        int dy[] = {0, 0, 1, -1};
        
        for (int i = 0; i < 4; ++i) {
            int nx = lastHit.x + dx[i];
            int ny = lastHit.y + dy[i];
            
            if (nx >= 0 && nx < 10 && ny >= 0 && ny < 10 && playerField.isCellAvailable(nx, ny)) {
                x = nx; y = ny;
                shotMade = true;
                break;
            }
        }
    }

    if (!shotMade) {
        do {
            x = std::rand() % 10;
            y = std::rand() % 10;
        } while (!playerField.isCellAvailable(x, y));
    }

    int result = playerField.shoot(x, y);
    aiThinking = false; 

    if (result != -1) {
        playResultSound(result); 
    }

    if (result == 1 || result == 2) { 
        lastHit = {x, y};
        hunting = (result == 1); 
        checkWinCondition();
    } else if (result == 0) { 
        hunting = false; 
        state = GameState::PlayerTurn;
    }
}

void Game::checkWinCondition() {
    if (enemyField.getAliveShipCells() == 0) state = GameState::Victory;
    else if (playerField.getAliveShipCells() == 0) state = GameState::Defeat;
}

void Game::update(sf::RenderWindow &window) {
    sf::Vector2i mPosI = sf::Mouse::getPosition(window);
    sf::Vector2f mPos = { (float)mPosI.x, (float)mPosI.y };

    auto checkHover = [](sf::RectangleShape& btn, sf::Vector2f mousePos, sf::Color normal, sf::Color hover) {
        if (btn.getGlobalBounds().contains(mousePos)) btn.setFillColor(hover);
        else btn.setFillColor(normal);
    };

    checkHover(btnPlay, mPos, Theme::BtnPlay, Theme::BtnPlayHover);
    checkHover(btnRules, mPos, Theme::BtnRules, Theme::BtnRulesHover);
    checkHover(btnBack, mPos, Theme::BtnBack, Theme::BtnBackHover);
}