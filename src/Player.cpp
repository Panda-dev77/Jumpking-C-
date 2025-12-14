#include "Player.h"
#include "Level.h"
#include <algorithm>
#include <iostream>
#include <cmath>

Player::Player()
{
    // Visuals
    body.setSize({30.f, 40.f});
    body.setFillColor(sf::Color::White);
    
    // Use reset() to set initial state
    reset();

    // UI
    chargeBarOutline.setSize({30.f, 4.f});
    chargeBarOutline.setFillColor(sf::Color::Transparent);
    chargeBarOutline.setOutlineColor(sf::Color::Black);
    chargeBarOutline.setOutlineThickness(1.f);
    
    chargeBarFill.setSize({0.f, 4.f});
    chargeBarFill.setFillColor(sf::Color(255, 165, 0)); 

    // Audio
    if(jumpBuffer.loadFromFile("assets/jump.wav")) jumpSound.setBuffer(jumpBuffer);
    if(landBuffer.loadFromFile("assets/land.wav")) landSound.setBuffer(landBuffer);
    if(wallBuffer.loadFromFile("assets/wall_bounce.wav")) wallSound.setBuffer(wallBuffer);
    if(splatBuffer.loadFromFile("assets/splat.wav")) splatSound.setBuffer(splatBuffer);
}

// NEW: Reset logic
void Player::reset()
{
    body.setPosition(200.f, 500.f);
    velocity = {0.f, 0.f};
    state = State::Airborne;
    facingRight = true;
    chargeTime = 0.f;
    splatFrame = false;
    oldPosition = body.getPosition();
}

bool Player::consumeSplatEvent()
{
    if (splatFrame) {
        splatFrame = false;
        return true;
    }
    return false;
}

void Player::handleEvent(const sf::Event& event)
{
    // Debug Reset Key 'R'
    if (event.type == sf::Event::KeyPressed && event.key.code == sf::Keyboard::R) {
        reset();
    }

    if (event.type == sf::Event::KeyPressed) {
        if (event.key.code == sf::Keyboard::Space && state == State::Grounded) {
            state = State::Charging;
            chargeTime = 0.f;
            velocity.x = 0.f; 
        }
    }

    if (event.type == sf::Event::KeyReleased) {
        if (event.key.code == sf::Keyboard::Space && state == State::Charging) {
            executeJump();
        }
    }
}

void Player::update(float dt, Level& level)
{
    oldPosition = body.getPosition();

    // --- STATE LOGIC ---
    if (state == State::Charging) {
        chargeTime += dt;
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Left)) facingRight = false;
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Right)) facingRight = true;

        float ratio = std::min(chargeTime / maxCharge, 1.f);
        chargeBarFill.setSize({30.f * ratio, 4.f});
        if (chargeTime >= maxCharge) executeJump();
    }
    else if (state == State::Grounded) {
        float walkSpeed = 160.f; 
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Left)) { velocity.x = -walkSpeed; facingRight = false; }
        else if (sf::Keyboard::isKeyPressed(sf::Keyboard::Right)) { velocity.x = walkSpeed; facingRight = true; }
        else { velocity.x = 0.f; }
    }

    // --- PHYSICS ---
    applyGravity(dt);
    
    body.move(velocity.x * dt, 0.f);
    resolveHorizontalCollisions(level);

    body.move(0.f, velocity.y * dt);
    resolveVerticalCollisions(level);

    // --- UI ---
    chargeBarOutline.setPosition(body.getPosition().x, body.getPosition().y - 10.f);
    chargeBarFill.setPosition(body.getPosition().x, body.getPosition().y - 10.f);
}

void Player::executeJump()
{
    float power = std::min(chargeTime / maxCharge, 1.f);
    if (power < 0.15f) power = 0.15f; 

    velocity.y = -MAX_JUMP * power;
    velocity.x = (facingRight ? 1.f : -1.f) * HORIZONTAL_JUMP * power;

    if(jumpSound.getBuffer()) jumpSound.play();

    state = State::Airborne;
    chargeTime = 0.f;
    body.move(0.f, -2.f);
}

void Player::applyGravity(float dt)
{
    if (state != State::Grounded && state != State::Charging) {
        velocity.y += GRAVITY * dt;
        if (velocity.y > 1000.f) velocity.y = 1000.f; 
    }
}

void Player::resolveHorizontalCollisions(Level& level)
{
    sf::FloatRect playerBounds = body.getGlobalBounds();
    for (const auto& wall : level.getWalls()) {
        sf::FloatRect wallBounds = wall.getGlobalBounds();
        sf::FloatRect intersection;
        if (playerBounds.intersects(wallBounds, intersection)) {
            if (playerBounds.left < wallBounds.left) body.move(-intersection.width, 0.f);
            else body.move(intersection.width, 0.f);

            if (std::abs(velocity.x) > 50.f) {
                velocity.x *= -0.5f; 
                if(wallSound.getBuffer()) wallSound.play();
            } else {
                velocity.x = 0.f;
            }
            if (state == State::Airborne) state = State::WallHit;
        }
    }
}

void Player::resolveVerticalCollisions(Level& level)
{
    sf::FloatRect playerBounds = body.getGlobalBounds();
    bool onGround = false;

    for (const auto& platform : level.getPlatforms()) {
        sf::FloatRect plat = platform.getGlobalBounds();
        if (playerBounds.intersects(plat)) {
            float oldFeetY = oldPosition.y + playerBounds.height;
            float platTop = plat.top;

            if (oldFeetY <= (platTop + 3.0f) && velocity.y >= 0) {
                float impactSpeed = velocity.y;
                velocity.y = 0.f;
                body.setPosition(body.getPosition().x, platTop - playerBounds.height);
                onGround = true;
                
                if (state != State::Grounded && state != State::Charging) {
                    if (impactSpeed > SPLAT_THRESHOLD) {
                        // SPLAT!
                        if(splatSound.getBuffer()) splatSound.play();
                        splatFrame = true; 
                    } else {
                        if(landSound.getBuffer()) landSound.play();
                    }
                }
            }
        }
    }

    for (const auto& wall : level.getWalls()) {
        sf::FloatRect wallBounds = wall.getGlobalBounds();
        sf::FloatRect intersection;
        if (playerBounds.intersects(wallBounds, intersection)) {
            if (velocity.y < 0) { 
                body.move(0.f, intersection.height); 
                velocity.y = 0.f; 
            }
        }
    }

    if (onGround) {
        if (state != State::Charging) state = State::Grounded;
    } else {
        if (state != State::Charging) state = State::Airborne;
    }
}

void Player::draw(sf::RenderWindow& window)
{
    if (state == State::Charging) body.setFillColor(sf::Color(255, 100, 100));
    else body.setFillColor(sf::Color::White);

    sf::RectangleShape eye({4.f, 4.f});
    eye.setFillColor(sf::Color::Black);
    float eyeOffset = facingRight ? (body.getSize().x - 8.f) : 4.f;
    eye.setPosition(body.getPosition().x + eyeOffset, body.getPosition().y + 8.f);

    window.draw(body);
    window.draw(eye);

    if (state == State::Charging) {
        window.draw(chargeBarOutline);
        window.draw(chargeBarFill);
    }
}

sf::FloatRect Player::getBounds() const {
    return body.getGlobalBounds();
}