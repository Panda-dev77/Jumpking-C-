#pragma once
#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>

class Level;

class Player
{
public:
    Player();

    void handleEvent(const sf::Event& event);
    void update(float dt, Level& level);
    void draw(sf::RenderWindow& window);
    sf::FloatRect getBounds() const;
    bool consumeSplatEvent();

    // NEW: Public function to reset player to start
    void reset();

private:
    //  STATE 
    enum class State { Grounded, Charging, Airborne, WallHit };
    State state;

    //  VISUALS 
    sf::RectangleShape body;

    //  PHYSICS 
    sf::Vector2f velocity;
    sf::Vector2f oldPosition; 
    bool facingRight;
    bool splatFrame; 

    // Jump charge
    float chargeTime;
    const float maxCharge = 0.8f;

    //  UI 
    sf::RectangleShape chargeBarOutline;
    sf::RectangleShape chargeBarFill;

    //  CONSTANTS 
    const float GRAVITY = 1200.f;
    const float MAX_JUMP = 850.f;        
    const float HORIZONTAL_JUMP = 450.f; 
    const float SPLAT_THRESHOLD = 900.f; 

    //  AUDIO 
    sf::SoundBuffer jumpBuffer, landBuffer, wallBuffer, splatBuffer;
    sf::Sound jumpSound, landSound, wallSound, splatSound;

    //  HELPERS 
    void applyGravity(float dt);
    void resolveHorizontalCollisions(Level& level);
    void resolveVerticalCollisions(Level& level);
    void executeJump(); 
};