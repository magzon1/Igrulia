#pragma once

#include <SFML/Graphics.hpp>
#include "Map.h"

enum class Direction {
    Up,
    Down,
    Left,
    Right
};

class Map;
class Player {
private:
    sf::Texture texture;
    sf::Sprite sprite;

    Direction direction;

    int frameCount;
    float frameDuration;
    float frameTimer;
    int currentFrame;

    int hp;
    int maxHp;

    int coins;

    float speed;

    int frameWidth;
    int frameHeight;

    bool isMoving;

    sf::Clock damageTimer;

    float damageCooldown = 1.0f;
    float timeSinceLastDamage = 0.0f;
    float damageInterval = 1.f;

    float damageCooldownTimer = 0.f;
    const float damageCooldownDuration = 1.f;

    int damage = 5;



public:
    Player(const std::string& textureFile, int frameCount, float frameDuration, float startX, float startY, Direction dir);

    void handleInput(float deltaTime, const Map& map);
    void update(float deltaTime);
    void draw(sf::RenderWindow& window);

    sf::Vector2f getPosition() const;

    sf::Vector2f getFeetPosition() const;

    sf::FloatRect getFeetBounds() const;

    sf::FloatRect getGlobalBounds() const;

    sf::FloatRect getHitBox() const;


    int getHp() const;
    int getMaxHp() const;
    void takeDamage(int damage);
    void setHp(int value);

    int getCoins() const;
    void addCoins(int amount);
    void setCoins(int amount);
    void resetCoins();

    void moveAutomatically(float deltaTime, const Map& map);

    bool canTakeDamage() const;
    void applyDamage(int amount);
    void resetDamageTimer();

    void setPosition(const sf::Vector2f& pos);

    void increaseDamage(int amount);

    int getDamage() const;

};
