#include "Map.h"
#include "Player.h"
#include <cstdlib>
#include <ctime>
#include <cmath>

Map::Map() {
    std::srand(static_cast<unsigned>(std::time(nullptr)));
}

bool Map::load() {
    if (!grassTexture.loadFromFile("resources/grass.png")) {
        return false;
    }
    grassSprite.setTexture(grassTexture);
    grassSprite.setScale(0.5f, 0.5f);

    if (!spikeTexture.loadFromFile("resources/spike.png")) {
        return false;
    }

    spikes.clear();

    const int spikeCount = 2;
    const float minMargin = 200.f;
    const float playerStartX = 100.f;
    const float playerStartY = 100.f;
    const float minDistFromPlayer = 50.f;
    const float minDistFromOtherSpikes = 150.f;

    for (int i = 0; i < spikeCount; ) {
        float x = minMargin + static_cast<float>(std::rand() % static_cast<int>(800 - 2 * minMargin));
        float y = minMargin + static_cast<float>(std::rand() % static_cast<int>(600 - 2 * minMargin));

        sf::Vector2f newPos(x, y);

        float dx = x - playerStartX;
        float dy = y - playerStartY;
        float distToPlayer = std::sqrt(dx * dx + dy * dy);
        if (distToPlayer < minDistFromPlayer)
            continue;

        bool tooClose = false;
        for (const auto& existing : spikes) {
            sf::Vector2f existingPos = existing.getPosition();
            float ex = existingPos.x - x;
            float ey = existingPos.y - y;
            float dist = std::sqrt(ex * ex + ey * ey);
            if (dist < minDistFromOtherSpikes) {
                tooClose = true;
                break;
            }
        }
        if (tooClose)
            continue;

        sf::Sprite spike(spikeTexture);
        spike.setScale(0.4f, 0.4f);
        spike.setPosition(x, y);
        spikes.push_back(spike);
        ++i;
    }

    return true;
}



void Map::draw(sf::RenderWindow& window) {
    for (int y = 0; y < 600; y += static_cast<int>(grassTexture.getSize().y)) {
        for (int x = 0; x < 800; x += static_cast<int>(grassTexture.getSize().x)) {
            grassSprite.setPosition(static_cast<float>(x), static_cast<float>(y));
            window.draw(grassSprite);
        }
    }

    for (const auto& spike : spikes) {
        window.draw(spike);
    }
}

bool Map::isBlocked(const sf::FloatRect& bounds) const {
    return false;
}

bool Map::checkSpikeCollision(const sf::Vector2f& playerFeet, Player& player) const {
    for (const auto& spike : spikes) {
        if (spike.getGlobalBounds().contains(playerFeet)) {
            if (player.canTakeDamage()) {
                player.applyDamage(10);
                return true;
            }
        }
    }
    return false;
}

std::vector<sf::FloatRect> Map::getSpikeBounds() const {
    std::vector<sf::FloatRect> bounds;
    for (const auto& spike : spikes) {
        bounds.push_back(spike.getGlobalBounds());
    }
    return bounds;
}
