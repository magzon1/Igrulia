#ifndef ENEMY_H
#define ENEMY_H

#include "Player.h"
#include <SFML/Graphics.hpp>

enum EnemyDirection { EDown = 0, ELeft, ERight, EUp };

class Enemy {
private:
    static sf::Texture texture;

    int frameCount;
    float frameDuration;
    int currentFrame;
    float frameTimer;
    int frameWidth, frameHeight;

    float speed;
    EnemyDirection direction;

    int hp = 50;
    int health;

    bool isHit = false;
    float hitFlashTimer = 0.f;
    float hitFlashDuration = 0.3f;

    float damageCooldown = 1.0f;
    float damageTimer = 0.0f;
    float damageDuration = 0.1f;

    sf::Sprite sprite;


public:
    Enemy(int frames, float frameTime, float enemySpeed, float startX, float startY);


    static bool loadTexture(const std::string& filename);

    void update(float deltaTime, sf::Vector2f playerPos, sf::FloatRect playerHitBox, Player& player, bool& hitPlayer);


    void draw(sf::RenderWindow& window);
    sf::Vector2f getPosition() const;

    void takeDamage(int amount);
    int getHp() const;
    bool isAlive() const;
    bool isDead() const;
    int getHealth() const;


    sf::FloatRect getHitBox() const;

    const sf::Sprite& getSprite() const;

};

#endif
