#ifndef MAP_H
#define MAP_H

#include <SFML/Graphics.hpp>
#include <vector>
#include "Player.h"

class Player;
class Map {
public:
    Map();
    bool load();
    void draw(sf::RenderWindow& window);

    bool isBlocked(const sf::FloatRect& bounds) const;
    bool checkSpikeCollision(const sf::Vector2f& playerFeet, Player& player) const;

    std::vector<sf::FloatRect> getSpikeBounds() const;

private:
    sf::Texture grassTexture;
    sf::Sprite grassSprite;

    sf::Texture spikeTexture;
    std::vector<sf::Sprite> spikes;
    std::vector<sf::Sprite> obstacles;

};

#endif
