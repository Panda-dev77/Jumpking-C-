#pragma once
#include <SFML/Graphics.hpp>
#include "Coin.h"
#include <vector>

class Level
{
public:
    Level();

    void update(float dt);
    void draw(sf::RenderWindow& window);
    std::vector<Coin>& getCoins();

    // Collision accessors (used by Player)
    const std::vector<sf::RectangleShape>& getPlatforms() const;
    const std::vector<sf::RectangleShape>& getWalls() const;

private:
    std::vector<sf::RectangleShape> platforms;
    std::vector<sf::RectangleShape> walls;
    std::vector<Coin> coins;
    
    void createLevel();
};
