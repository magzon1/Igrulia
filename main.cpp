#include <SFML/Graphics.hpp>
#include <iostream>
#include <vector>
#include <cmath>
#include <ctime>
#include <sstream>
#include <iomanip>

#include "Player.h"
#include "Map.h"
#include "Enemy.h"
#include "Coin.h"

std::vector<Coin> coins;

sf::Font coinFont;
sf::Text coinText;

sf::Font font;

sf::Clock gameClock;
sf::Text timerText;

float enemySpeed = 30.f;
sf::Clock difficultyClock;
sf::Time spawnInterval = sf::seconds(5);
sf::Clock enemySpawnClock;

float getDistance(sf::Vector2f a, sf::Vector2f b) {
    float dx = a.x - b.x;
    float dy = a.y - b.y;
    return std::sqrt(dx * dx + dy * dy);
}

int main() {
    sf::RenderWindow window(sf::VideoMode(800, 600), "Simple Map Game");

    Map map;
    if (!map.load()) {
        return -1;
    }

    Player player("resources/player_walk.png", 4, 0.2f, 100, 100, Direction::Down);

    if (!Enemy::loadTexture("resources/enemy_walk.png")) {
        return -1;
    }

    std::vector<Enemy> enemies;

    sf::Clock clock;
    sf::Clock textHpTimer;
    sf::Clock textDamageTimer;
    sf::Clock textHpCoinTimer;
    sf::Clock textDamageCoinTimer;
    float enemySpawnTimer = 0.f;
    float enemySpawnInterval = 5.f;

    bool showHp = false;
    bool showDamage = false;
    bool showHpCoins = false;
    bool showDamageCoins = false;

    std::srand(static_cast<unsigned int>(std::time(nullptr)));

    if (!font.loadFromFile("resources/arial.ttf")) {
        std::cerr << "Nepavyko įkelti šrifto (resources/arial.ttf)" << std::endl;
        return -1;
    }

    if (!font.loadFromFile("resources/arial.ttf")) {
        std::cout;
    }

    timerText.setFont(font);
    timerText.setCharacterSize(30);
    timerText.setFillColor(sf::Color::White);
    timerText.setPosition(620.f, 10.f);
    timerText.setOutlineColor(sf::Color::Black);
    timerText.setOutlineThickness(3.f);


    sf::Texture coinTexture;
    if (!coinTexture.loadFromFile("resources/coin.png")) {
        std::cerr;
    }

    sf::Text hpText;
    hpText.setFont(font);
    hpText.setCharacterSize(30);
    hpText.setFillColor(sf::Color::Red);
    hpText.setPosition(10, 10);
    hpText.setOutlineColor(sf::Color::Black);
    hpText.setOutlineThickness(3.f);

    sf::Text gameOverText;
    gameOverText.setFont(font);
    gameOverText.setCharacterSize(48);
    gameOverText.setFillColor(sf::Color::Red);
    gameOverText.setPosition(250, 250);
    gameOverText.setOutlineColor(sf::Color::Black);
    gameOverText.setOutlineThickness(5.f);
    gameOverText.setString("GAME OVER");

    sf::Text restartText;
    restartText.setFont(font);
    restartText.setCharacterSize(30);
    restartText.setFillColor(sf::Color::White);
    restartText.setOutlineColor(sf::Color::Black);
    restartText.setOutlineThickness(3.f);
    restartText.setPosition(345, 310);
    restartText.setString("Restart");

    coinFont.loadFromFile("resources/arial.ttf");
    coinText.setFont(coinFont);
    coinText.setCharacterSize(25);
    coinText.setFillColor(sf::Color::Yellow);
    coinText.setOutlineColor(sf::Color::Black);
    coinText.setOutlineThickness(3.f);
    coinText.setPosition(10.f, 50.f);

    sf::RectangleShape resetHpButton(sf::Vector2f(122.f, 48.f));
    resetHpButton.setPosition(10.f, 490.f);
    resetHpButton.setFillColor(sf::Color(200, 0, 0, 200));

    sf::Text resetHpText("Reset HP", font, 20);
    resetHpText.setPosition(29.f, 501.f);
    resetHpText.setFillColor(sf::Color(250, 250, 250, 250));
    resetHpText.setOutlineColor(sf::Color::Black);
    resetHpText.setOutlineThickness(3.f);

    sf::RectangleShape upgradeWeaponButton(sf::Vector2f(185.f, 47.f));
    upgradeWeaponButton.setPosition(10.f, 545.f);
    upgradeWeaponButton.setFillColor(sf::Color(250, 100, 0, 200));

    sf::Text upgradeWeaponText("Upgrade damage", font, 20);
    upgradeWeaponText.setPosition(26.f, 555.f);
    upgradeWeaponText.setFillColor(sf::Color(250, 250, 250, 250));
    upgradeWeaponText.setOutlineColor(sf::Color::Black);
    upgradeWeaponText.setOutlineThickness(3.f);

    sf::Text plusDamage("+1 damage", font, 25);
    plusDamage.setFillColor(sf::Color::White);
    plusDamage.setPosition(330, 65);
    plusDamage.setOutlineColor(sf::Color::Black);
    plusDamage.setOutlineThickness(3.f);

    sf::Text plusHp("HP reset", font, 25);
    plusHp.setFillColor(sf::Color::White);
    plusHp.setPosition(340, 30);
    plusHp.setOutlineColor(sf::Color::Black);
    plusHp.setOutlineThickness(3.f);

    sf::Text plusHpCoins("Need 10 coins!", font, 25);
    plusHpCoins.setFillColor(sf::Color::White);
    plusHpCoins.setPosition(310, 30);
    plusHpCoins.setOutlineColor(sf::Color::Black);
    plusHpCoins.setOutlineThickness(3.f);

    sf::Text plusDamageCoins("Need 15 coins!", font, 25);
    plusDamageCoins.setFillColor(sf::Color::White);
    plusDamageCoins.setPosition(310, 65);
    plusDamageCoins.setOutlineColor(sf::Color::Black);
    plusDamageCoins.setOutlineThickness(3.f);

    bool gameOver = false;

    bool isShaking = false;
    float shakeTime = 0.f;
    const float shakeDuration = 0.2f;
    const float shakeMagnitude = 7.f;
    sf::View originalView = window.getDefaultView();

    float redOverlayAlpha = 0.f;
    const float redOverlayMaxAlpha = 80.f;
    const float redOverlayFadeSpeed = 40.f;

    const float maxAttackRange = 150.f;

    sf::RectangleShape redOverlay(sf::Vector2f(800, 600));
    redOverlay.setFillColor(sf::Color(255, 0, 0, 0));

    while (window.isOpen()) {
        float deltaTime = clock.restart().asSeconds();

        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed)
                window.close();


            if (!gameOver && event.type == sf::Event::MouseButtonPressed && event.mouseButton.button == sf::Mouse::Left) {
                sf::Vector2f mousePosF = window.mapPixelToCoords(sf::Mouse::getPosition(window));
                for (auto& enemy : enemies) {
                    if (enemy.getHp() > 0 && enemy.getSprite().getGlobalBounds().contains(mousePosF)) {

                        sf::Vector2f playerCenter = player.getHitBox().getPosition();
                        sf::Vector2f enemyCenter = enemy.getSprite().getPosition();
                        float dx = playerCenter.x - enemyCenter.x;
                        float dy = playerCenter.y - enemyCenter.y;
                        float distance = std::sqrt(dx * dx + dy * dy);

                        if (distance <= maxAttackRange) {
                            enemy.takeDamage(player.getDamage());
                        }
                        break;
                    }
                }
            }

            for (auto it = enemies.begin(); it != enemies.end(); ) {
                if (it->getHp() <= 0) {
                    sf::Vector2f pos = it->getPosition();
                    coins.push_back(Coin(pos.x, pos.y, coinTexture));
                    it = enemies.erase(it);
                } else {
                    ++it;
                }
            }




            if (gameOver && event.type == sf::Event::MouseButtonPressed && event.mouseButton.button == sf::Mouse::Left) {
                sf::Vector2f mousePosF(static_cast<float>(event.mouseButton.x), static_cast<float>(event.mouseButton.y));
                if (restartText.getGlobalBounds().contains(mousePosF)) {
                    gameOver = false;
                    player.setHp(player.getMaxHp());
                    enemies.clear();
                    isShaking = false;
                    window.setView(originalView);
                    gameClock.restart();
                    player.resetCoins();
                    coins.clear();

                    enemySpeed = 30.f;
                    enemySpawnInterval = 5.f;
                    difficultyClock.restart();

                }
            }

            if (!gameOver && event.type == sf::Event::MouseButtonPressed && event.mouseButton.button == sf::Mouse::Left) {
                sf::Vector2f mousePosF(static_cast<float>(event.mouseButton.x), static_cast<float>(event.mouseButton.y));

                if (resetHpButton.getGlobalBounds().contains(mousePosF)) {
                    if (player.getCoins() >= 10 && player.getHp() < player.getMaxHp()) {
                        player.setHp(100);
                        player.addCoins(-10);
                        showHp = true;
                        textHpTimer.restart();
                        showHpCoins = false;
                    } else if (player.getCoins() < 10 && player.getHp() <= player.getMaxHp()) {
                        showHpCoins = true;
                        textHpCoinTimer.restart();
                        showHp = false;
                    }
                }

                else if (upgradeWeaponButton.getGlobalBounds().contains(mousePosF)) {
                    if (player.getCoins() >= 10) {
                        player.increaseDamage(1);
                        player.addCoins(-10);
                        showDamage = true;
                        textDamageTimer.restart();
                        showHpCoins = false;
                    } else {
                        showHpCoins = true;
                        textHpCoinTimer.restart();
                        showDamage = false;
                    }
                }
            }
        }


        if (difficultyClock.getElapsedTime().asSeconds() >= 10) {
            enemySpeed += 2.f;
            enemySpawnInterval -= 0.1f;

            if (enemySpawnInterval < 0.9f) enemySpawnInterval = 0.9f;

            std::cout << "\nSunkumas padidintas!\nPriesu greitis: " << enemySpeed
                  << "\nPriesu atsiradimo intervalas: " <<  enemySpawnInterval << "s" << "\nPriesu HP: 50" << "\n";


            difficultyClock.restart();
        }

        sf::Time elapsed = gameClock.getElapsedTime();
        int totalSeconds = static_cast<int>(elapsed.asSeconds());

        int minutes = totalSeconds / 60;
        int seconds = totalSeconds % 60;

        std::ostringstream timeStream;
        timeStream << std::setw(2) << std::setfill('0') << minutes
                   << ":" << std::setw(2) << std::setfill('0') << seconds;

        timerText.setString("Time: " + timeStream.str());


        bool hitPlayer = false;

        for (auto& enemy : enemies) {
            enemy.update(deltaTime, player.getPosition(), player.getHitBox(), player, hitPlayer);
        }


        if (hitPlayer && player.getHp() > 0) {
            isShaking = true;
            shakeTime = 0.f;
        } else if (hitPlayer && player.getHp() <= 0) {
            isShaking = false;
        }


        if (!gameOver) {
            enemySpawnTimer += deltaTime;
            if (enemySpawnTimer >= enemySpawnInterval) {
                enemySpawnTimer = 0.f;

                sf::Vector2f spawnPos;
                int edge = std::rand() % 4;

                switch (edge) {
                    case 0:
                        spawnPos.x = static_cast<float>(std::rand() % window.getSize().x);
                        spawnPos.y = -50.f;
                        break;
                    case 1:
                        spawnPos.x = static_cast<float>(window.getSize().x + 50);
                        spawnPos.y = static_cast<float>(std::rand() % window.getSize().y);
                        break;
                    case 2:
                        spawnPos.x = static_cast<float>(std::rand() % window.getSize().x);
                        spawnPos.y = static_cast<float>(window.getSize().y + 50);
                        break;
                    case 3:
                        spawnPos.x = -50.f;
                        spawnPos.y = static_cast<float>(std::rand() % window.getSize().y);
                        break;
                }

                enemies.emplace_back(4, 0.2f, enemySpeed, spawnPos.x, spawnPos.y);
            }

            player.handleInput(deltaTime, map);

            sf::Vector2f pos = player.getPosition();
            float maxX = window.getSize().x - player.getHitBox().width;
            float maxY = window.getSize().y - player.getHitBox().height;

            pos.x = std::clamp(pos.x, 0.f, maxX);
            pos.y = std::clamp(pos.y, 0.f, maxY);
            player.setPosition(pos);

            player.update(deltaTime);

            for (auto& coin : coins) {
                if (!coin.isCollected() && coin.getBounds().intersects(player.getHitBox())) {
                    coin.collect();
                    player.addCoins(1);
                }
            }

            sf::FloatRect playerFeetBounds = player.getFeetBounds();

            for (const auto& spikeBounds : map.getSpikeBounds()) {
                if (playerFeetBounds.intersects(spikeBounds)) {
                    if (player.canTakeDamage()) {
                        player.takeDamage(5);
                        player.resetDamageTimer();
                        redOverlayAlpha = redOverlayMaxAlpha;
                    }
                    break;
                }
            }

            if (player.getHp() <= 0) {
                gameOver = true;
            }

            hpText.setString("HP: " + std::to_string(player.getHp()) + "/" + std::to_string(player.getMaxHp()));
            coinText.setString("Coins: " + std::to_string(player.getCoins()));


            if (isShaking) {
                shakeTime += deltaTime;
                if (shakeTime < shakeDuration) {
                    float offsetX = (std::rand() % 3 - 1) * shakeMagnitude;
                    float offsetY = (std::rand() % 3 - 1) * shakeMagnitude;
                    sf::View shakeView = originalView;
                    shakeView.move(offsetX, offsetY);
                    window.setView(shakeView);
                }
                else {
                    isShaking = false;
                    window.setView(originalView);
                }
            }
            else {
                window.setView(originalView);
            }

            if (redOverlayAlpha > 0.f) {
                redOverlayAlpha -= redOverlayFadeSpeed * deltaTime;
                if (redOverlayAlpha < 0.f) redOverlayAlpha = 0.f;

                sf::Color overlayColor = redOverlay.getFillColor();
                overlayColor.a = static_cast<sf::Uint8>(redOverlayAlpha);
                redOverlay.setFillColor(overlayColor);
            }


            window.clear();
            map.draw(window);
            player.draw(window);

            for (auto& coin : coins) {
                coin.draw(window);
            }

            for (auto& enemy : enemies) {
                enemy.draw(window);
            }

            window.draw(timerText);

            window.draw(hpText);
            window.draw(coinText);
            window.draw(redOverlay);

            window.draw(resetHpButton);
            window.draw(resetHpText);

            window.draw(upgradeWeaponButton);
            window.draw(upgradeWeaponText);

            if (showHp && textHpTimer.getElapsedTime().asSeconds() < 3.f)
                window.draw(plusHp);
            else
                showHp = false;

            if (showDamage && textDamageTimer.getElapsedTime().asSeconds() < 3.f)
                window.draw(plusDamage);
            else
                showDamage = false;

            if (showHpCoins && textHpCoinTimer.getElapsedTime().asSeconds() < 3.f)
                window.draw(plusHpCoins);
            else
                showHpCoins = false;

            if (showDamageCoins && textDamageCoinTimer.getElapsedTime().asSeconds() < 3.f)
                 window.draw(plusDamageCoins);
            else
                showDamageCoins = false;


            if (gameOver) {
                window.draw(gameOverText);
                window.draw(restartText);
            }

            window.display();
        }
    }

    return 0;
}
