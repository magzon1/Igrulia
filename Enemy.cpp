#include "Enemy.h"
#include "Player.h"
#include <cmath>
#include <iostream>

sf::Texture Enemy::texture;

Enemy::Enemy(int frames, float frameTime, float enemySpeed, float startX, float startY)
    : frameCount(frames), frameDuration(frameTime), currentFrame(0), frameTimer(0.f), speed(enemySpeed), direction(EDown)

{
    sprite.setTexture(texture);

    frameWidth = texture.getSize().x / frameCount;
    frameHeight = texture.getSize().y / 4;

    // Start sprite frame rect
    sprite.setTextureRect(sf::IntRect(0, 0, frameWidth, frameHeight));
    sprite.setPosition(startX, startY);

    sprite.setScale(0.5f, 0.5f);

}

bool Enemy::loadTexture(const std::string& filename) {
    if (!texture.loadFromFile(filename)) {
        std::cerr << "Failed to load enemy texture: " << filename << std::endl;
        return false;
    }
    texture.setSmooth(true);
    return true;
}

void Enemy::update(float deltaTime, sf::Vector2f playerPos, sf::FloatRect playerHitBox, Player& player, bool& hitPlayer) {
    damageTimer += deltaTime;
    damageCooldown -= deltaTime;

    sf::Vector2f pos = sprite.getPosition();
    sf::Vector2f directionVec = playerPos - pos;
    float dist = std::sqrt(directionVec.x * directionVec.x + directionVec.y * directionVec.y);

    if (getHitBox().intersects(playerHitBox)) {
        if (damageTimer >= damageCooldown) {
            if (player.canTakeDamage()) {
                player.applyDamage(10);
                damageTimer = 0.f;
                hitPlayer = true;
            }
        }
    }

    if (damageCooldown <= 0.f) {
        sprite.setColor(sf::Color::White);
        damageCooldown = 0.f;
    }

    if (dist > 0.0f) {
        sf::Vector2f normDir = directionVec / dist;
        sprite.move(normDir * speed * deltaTime);

        float angle = std::atan2(normDir.y, normDir.x) * 180.f / 3.14159f;
        if (angle >= -45 && angle < 45)
            direction = ERight;
        else if (angle >= 45 && angle < 135)
            direction = EDown;
        else if (angle >= -135 && angle < -45)
            direction = EUp;
        else
            direction = ELeft;
    }

    frameTimer += deltaTime;
    if (frameTimer >= frameDuration) {
        frameTimer = 0.f;
        currentFrame = (currentFrame + 1) % frameCount;
    }

    sprite.setTextureRect(sf::IntRect(currentFrame * frameWidth, direction * frameHeight, frameWidth, frameHeight));
}


void Enemy::draw(sf::RenderWindow& window) {
    window.draw(sprite);
    sf::FloatRect hitBox = getHitBox();
    sf::RectangleShape boxShape;

    window.draw(boxShape);
}

sf::Vector2f Enemy::getPosition() const {
    return sprite.getPosition();
}

void Enemy::takeDamage(int amount) {
    hp -= amount;
    if (hp < 0) hp = 0;

    isHit = true;
    hitFlashTimer = 0.f;
    damageCooldown = damageDuration;
    sprite.setColor(sf::Color(255, 100, 100));
}

int Enemy::getHealth() const {
    return health;
}


int Enemy::getHp() const {
    return hp;
}

bool Enemy::isAlive() const {
    return hp > 0;
}

bool Enemy::isDead() const {
    return hp <= 0;
}


const sf::Sprite& Enemy::getSprite() const {
    return sprite;
}

sf::FloatRect Enemy::getHitBox() const {
    sf::FloatRect bounds = sprite.getGlobalBounds();


    bounds.left += 35;
    bounds.top += 50;
    bounds.width -= 70;
    bounds.height -= 95;

    return bounds;
}





