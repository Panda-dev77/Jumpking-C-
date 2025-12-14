#include "Coin.h"
#include <cmath>

Coin::Coin(const sf::Vector2f& position)
{
    shape.setRadius(10.f);
    shape.setOrigin(shape.getRadius(), shape.getRadius());
    shape.setPosition(position);
    shape.setFillColor(sf::Color(255, 215, 0)); // gold

    collected = false;
}

void Coin::update()
{
    if (collected)
        return;

    // Simple idle pulse (visual feedback, zero risk)
    float scale = 1.0f + 0.05f * std::sin(shape.getPosition().y);
    shape.setScale(scale, scale);
}

void Coin::draw(sf::RenderWindow& window)
{
    if (!collected)
        window.draw(shape);
}

bool Coin::isCollected() const
{
    return collected;
}

void Coin::collect()
{
    collected = true;
}

sf::FloatRect Coin::getBounds() const
{
    return shape.getGlobalBounds();
}
