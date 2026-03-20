#include "Player.h"
#include <iostream>

Player::Player(const std::string& textureFile, int frameCount, float frameDuration, float startX, float startY, Direction dir)
    : frameCount(frameCount), frameDuration(frameDuration), currentFrame(0), frameTimer(0.f),
      hp(100), maxHp(100), coins(0), speed(100.f), direction(dir)
{
    if (!texture.loadFromFile(textureFile)) {
        std::cerr << "Nepavyko įkelti player tekstūros: " << textureFile << std::endl;
    }

    sprite.setTexture(texture);

    frameWidth = texture.getSize().x / frameCount;
    frameHeight = texture.getSize().y / 4;

    sprite.setTextureRect(sf::IntRect(0, static_cast<int>(direction) * frameHeight, frameWidth, frameHeight));
    sprite.setPosition(startX, startY);
    sprite.setOrigin(frameWidth / 40.f, frameHeight / 30.f);

    sprite.setScale(0.5f, 0.5f);
}



void Player::handleInput(float deltaTime, const Map& map) {
    sf::Vector2f movement(0.f, 0.f);
    isMoving = false;

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::W)) {
        movement.y -= speed * deltaTime;
        direction = Direction::Up;
        isMoving = true;
    }
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::S)) {
        movement.y += speed * deltaTime;
        direction = Direction::Down;
        isMoving = true;
    }
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::A)) {
        movement.x -= speed * deltaTime;
        direction = Direction::Left;
        isMoving = true;
    }
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::D)) {
        movement.x += speed * deltaTime;
        direction = Direction::Right;
        isMoving = true;
    }

    sf::Vector2f newPos = sprite.getPosition() + movement;

    sprite.setPosition(newPos);

}

int getTextureRow(Direction dir) {
    switch (dir) {
        case Direction::Up:    return 3;
        case Direction::Down:  return 0;
        case Direction::Left:  return 1;
        case Direction::Right: return 2;
    }
    return 0;
}

void Player::update(float deltaTime) {
    if (isMoving) {
        frameTimer += deltaTime;
        if (frameTimer >= frameDuration) {
            frameTimer = 0.f;
            currentFrame = (currentFrame + 1) % frameCount;
        }
    } else {
        currentFrame = 0;
    }

    if (damageCooldown > 0.f) {
        damageCooldown -= deltaTime;
        if (damageCooldown < 0.f)
            damageCooldown = 0.f;
    }
    sprite.setTextureRect(sf::IntRect(currentFrame * frameWidth, getTextureRow(direction) * frameHeight, frameWidth, frameHeight));
}


void Player::draw(sf::RenderWindow& window) {
    window.draw(sprite);
}

sf::Vector2f Player::getPosition() const {
    return sprite.getPosition();
}

sf::Vector2f Player::getFeetPosition() const {
    sf::FloatRect bounds = sprite.getGlobalBounds();
    return sf::Vector2f(bounds.left + bounds.width / 2, bounds.top + bounds.height);
}



int Player::getHp() const {
    return hp;
}

int Player::getMaxHp() const {
    return maxHp;
}

void Player::takeDamage(int damage) {
    hp -= damage;
    if (hp < 0) hp = 0;
    resetDamageTimer();
}

void Player::setHp(int value) {
    hp = std::max(0, std::min(value, maxHp));
}

int Player::getCoins() const {
    return coins;
}

void Player::addCoins(int amount) {
    coins += amount;
}

void Player::setCoins(int amount) {
    coins = amount;
}

void Player::moveAutomatically(float deltaTime, const Map& map) {
    sf::Vector2f movement(0.f, 0.f);

    switch (direction) {
        case Direction::Up:    movement.y -= speed * deltaTime; break;
        case Direction::Down:  movement.y += speed * deltaTime; break;
        case Direction::Left:  movement.x -= speed * deltaTime; break;
        case Direction::Right: movement.x += speed * deltaTime; break;
    }

    sprite.move(movement);
}

void Player::resetDamageTimer() {
    damageCooldown = damageCooldownDuration;
}


sf::FloatRect Player::getGlobalBounds() const {
    return sprite.getGlobalBounds();
}

sf::FloatRect Player::getFeetBounds() const {
    sf::FloatRect fullBounds = sprite.getGlobalBounds();

    float hitboxWidth = fullBounds.width * 0.2f;
    float hitboxHeight = fullBounds.height * 0.1f;

    float offsetX = fullBounds.left + (fullBounds.width - hitboxWidth) / 2.f;
    float offsetY = fullBounds.top + fullBounds.height - hitboxHeight - 40.f;

    return sf::FloatRect(offsetX, offsetY, hitboxWidth, hitboxHeight);

}

sf::FloatRect Player::getHitBox() const {
    sf::FloatRect bounds = sprite.getGlobalBounds();
    float padding = 10.f;
    return sf::FloatRect(
        bounds.left + padding,
        bounds.top + padding,
        bounds.width - 2 * padding,
        bounds.height - 2 * padding
    );
}

bool Player::canTakeDamage() const {
    return damageCooldown <= 0.f;
}



void Player::applyDamage(int amount) {
    if (canTakeDamage()) {
        hp -= amount;
        damageCooldown = damageInterval;

        if (hp < 0) hp = 0;
    }
}

void Player::resetCoins() {
    coins = 0;
}

void Player::setPosition(const sf::Vector2f& pos) {
    sprite.setPosition(pos);
}

void Player::increaseDamage(int amount) {
        damage += amount;
        std::cout << "\nDamage padidintas iki " << damage << std::endl;
    }

int Player::getDamage() const {
    return damage;
}










