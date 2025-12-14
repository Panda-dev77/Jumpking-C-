#include "Level.h"

Level::Level()
{
    createLevel();
}

void Level::createLevel()
{
    sf::Color colorWall(100, 40, 40);       // Dark Red Brick
    sf::Color colorPlatform(70, 70, 90);    // Slate Blue
    sf::Color colorGround(50, 50, 50);      // Dark Grey
    sf::Color colorSpire(200, 200, 200);    // White/Marble

    //  BOUNDARIES 
    sf::RectangleShape ground({960.f, 40.f});
    ground.setPosition(0.f, 680.f);
    ground.setFillColor(colorGround);
    platforms.push_back(ground);

    sf::RectangleShape leftBorder({40.f, 3000.f});
    leftBorder.setPosition(0.f, -2300.f);
    leftBorder.setFillColor(colorWall);
    walls.push_back(leftBorder);

    sf::RectangleShape rightBorder({40.f, 3000.f});
    rightBorder.setPosition(920.f, -2300.f);
    rightBorder.setFillColor(colorWall);
    walls.push_back(rightBorder);

    //  TIER 1: THE BASE 
    
    // 1. Starter Step
    sf::RectangleShape p1({150.f, 20.f});
    p1.setPosition(200.f, 600.f);
    p1.setFillColor(colorPlatform);
    platforms.push_back(p1);

    // 2. The Right Side Step
    sf::RectangleShape p2({150.f, 20.f});
    p2.setPosition(600.f, 500.f);
    p2.setFillColor(colorPlatform);
    platforms.push_back(p2);

    // 3. The Bridge
    sf::RectangleShape bridge({100.f, 20.f});
    bridge.setPosition(350.f, 440.f); 
    bridge.setFillColor(colorPlatform);
    platforms.push_back(bridge);

    // 4. The Left Bounce Board
    sf::RectangleShape p3({100.f, 20.f});
    p3.setPosition(100.f, 360.f);
    p3.setFillColor(colorPlatform);
    platforms.push_back(p3);

    // 5. Divider Wall Section
    sf::RectangleShape div1({20.f, 150.f});
    div1.setPosition(480.f, 200.f);
    div1.setFillColor(colorWall);
    walls.push_back(div1);

    // 6. Left of divider
    sf::RectangleShape p4({100.f, 20.f});
    p4.setPosition(330.f, 280.f); 
    p4.setFillColor(colorPlatform);
    platforms.push_back(p4);

    // 7. Right of divider (Platform 6)
    sf::RectangleShape p5({100.f, 20.f});
    p5.setPosition(550.f, 250.f); 
    p5.setFillColor(colorPlatform);
    platforms.push_back(p5);


    //  TIER 2: THE CHOKE POINT (Easier Version) 
    
    // [NEW] 8. The Stepping Stone (Fixes the impossible jump)
    // Positioned halfway so you can jump P5 -> Stone -> Choke
    sf::RectangleShape helper({80.f, 20.f});
    helper.setPosition(650.f, 150.f); 
    helper.setFillColor(sf::Color(100, 100, 150)); // Lighter blue to highlight it
    platforms.push_back(helper);

    // 9. The Choke Platform (Platform 7)
    sf::RectangleShape choke({100.f, 20.f}); // Widened from 80 to 100
    choke.setPosition(440.f, 50.f);
    choke.setFillColor(colorPlatform);
    platforms.push_back(choke);

    // 10. Side platforms
    platforms.push_back(sf::RectangleShape({100.f, 20.f}));
    platforms.back().setPosition(700.f, -100.f);
    platforms.back().setFillColor(colorPlatform);

    platforms.push_back(sf::RectangleShape({100.f, 20.f}));
    platforms.back().setPosition(150.f, -250.f); 
    platforms.back().setFillColor(colorPlatform);


    //  TIER 3: THE SPIRE 
    
    sf::RectangleShape s1({60.f, 20.f});
    s1.setPosition(450.f, -400.f);
    s1.setFillColor(colorSpire);
    platforms.push_back(s1);

    sf::RectangleShape s2({60.f, 20.f});
    s2.setPosition(600.f, -550.f);
    s2.setFillColor(colorSpire);
    platforms.push_back(s2);

    sf::RectangleShape s3({60.f, 20.f});
    s3.setPosition(300.f, -700.f);
    s3.setFillColor(colorSpire);
    platforms.push_back(s3);

    // WINNER PLATFORM
    sf::RectangleShape crown({200.f, 40.f});
    crown.setPosition(380.f, -900.f);
    crown.setFillColor(sf::Color::Yellow);
    platforms.push_back(crown);

    //  COINS 
    coins.push_back(Coin({360.f, 400.f}));  
    coins.push_back(Coin({660.f, 120.f}));  // [Moved] On the new helper stone
    coins.push_back(Coin({480.f, -950.f})); 
}

void Level::update(float /*dt*/)
{
    for (auto& coin : coins) coin.update();
}

void Level::draw(sf::RenderWindow& window)
{
    for (const auto& wall : walls) window.draw(wall);
    for (const auto& platform : platforms) window.draw(platform);
    for (auto& coin : coins) coin.draw(window);
}

const std::vector<sf::RectangleShape>& Level::getPlatforms() const { return platforms; }
const std::vector<sf::RectangleShape>& Level::getWalls() const { return walls; }
std::vector<Coin>& Level::getCoins() { return coins; }