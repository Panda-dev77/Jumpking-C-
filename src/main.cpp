#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include <iostream>
#include "Player.h"
#include "Level.h"
#include "Coin.h"

int main()
{
    //  WINDOW 
    sf::RenderWindow window(sf::VideoMode(960, 720), "Jump King Demo");
    window.setFramerateLimit(60);

    //  CAMERA 
    sf::View view(sf::FloatRect(0.f, 0.f, 960.f, 720.f));

    //  STATE 
    sf::Clock clock;
    Level level;
    Player player;
    
    int playerCoins = 0;
    bool gameWon = false;

    //  MAIN LOOP 
    while (window.isOpen())
    {
        //  EVENTS 
        sf::Event event;
        while (window.pollEvent(event))
        {
            if (event.type == sf::Event::Closed) window.close();
            player.handleEvent(event);
        }

        //  DELTA TIME 
        float dt = clock.restart().asSeconds();
        if (dt > 0.1f) dt = 0.1f;

        //  UPDATE 
        if (!gameWon) {
            player.update(dt, level);
            level.update(dt);
        }

        //  CHECK SPLAT (LOSE COIN & RESET) 
        if (player.consumeSplatEvent()) {
            playerCoins--;
            std::cout << "OUCH! Splat Penalty. Current Coins: " << playerCoins << std::endl;

            // RESTART CONDITION
            // "if we have less that -1 coin we restart"
            if (playerCoins < -1) 
            {
                std::cout << ">>> TOO MANY FAILURES! RESTARTING GAME... <<<" << std::endl;
                
                playerCoins = 0; // Reset score
                player.reset();  // Reset position & physics
                
                // Reset Camera immediately
                view.setCenter(480.f, 360.f); 
                window.setView(view);
            }
        }

        //  CAMERA LOGIC 
        sf::FloatRect pBounds = player.getBounds();
        float pCenterY = pBounds.top + pBounds.height / 2.f;
        float camY = pCenterY - 100.f; 
        if (camY > 360.f) camY = 360.f; 
        if (camY < -1500.f) camY = -1500.f;
        view.setCenter(480.f, camY);
        window.setView(view);

        //  COINS (COLLECT) 
        auto& coins = level.getCoins();
        for (auto& coin : coins)
        {
            if (!coin.isCollected() && pBounds.intersects(coin.getBounds()))
            {
                coin.collect();
                playerCoins++;
                std::cout << "Coin Collected! Current Coins: " << playerCoins << std::endl;
            }
        }

        //  WIN CONDITION 
        if (!gameWon && pBounds.top < -880.f) 
        {
            gameWon = true;
            
            // FORMULA: 500 + (Coins * 100)
            int finalScore = 500 + (playerCoins * 100);
            
            std::cout << "\n==========================" << std::endl;
            std::cout << "       VICTORY!" << std::endl;
            std::cout << "==========================" << std::endl;
            std::cout << "Base Score: 500" << std::endl;
            std::cout << "Coins:      " << playerCoins << std::endl;
            std::cout << "FINAL SCORE: " << finalScore << std::endl;
        }

        //  RENDER 
        window.clear(sf::Color(20, 20, 30)); 

        level.draw(window);
        player.draw(window);

        window.display();
    }

    return 0;
}