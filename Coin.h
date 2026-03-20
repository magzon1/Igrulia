#include <SFML/Graphics.hpp>

class Coin {
private:
    sf::Sprite coinSprite;
    bool collected = false;

public:
    Coin() = default;
    Coin(float x, float y, const sf::Texture& texture);


    void draw(sf::RenderWindow& window);
    sf::FloatRect getBounds() const;
    bool isCollected() const;
    void collect();
};
