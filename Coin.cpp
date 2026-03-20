#include "Coin.h"

Coin::Coin(float x, float y, const sf::Texture& texture) {
    coinSprite.setTexture(texture);
    coinSprite.setPosition(x, y);
    coinSprite.setScale(0.5f, 0.5f);
}

void Coin::draw(sf::RenderWindow& window) {
    if (!collected)
        window.draw(coinSprite);
}

sf::FloatRect Coin::getBounds() const {
    return coinSprite.getGlobalBounds();
}

bool Coin::isCollected() const {
    return collected;
}

void Coin::collect() {
    collected = true;
}


