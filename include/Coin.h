#pragma once
#include <SFML/Graphics.hpp>

class Coin
{
public:
    Coin(const sf::Vector2f& position);

    void update();
    void draw(sf::RenderWindow& window);

    bool isCollected() const;
    void collect();

    sf::FloatRect getBounds() const;

private:
    sf::CircleShape shape;
    bool collected;
};
