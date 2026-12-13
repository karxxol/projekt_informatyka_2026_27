#include "Game.h"
#include "Menu.h"
#include <iostream>

enum class GameState { Menu, Playing, Scores, Exiting };

int main()
{
    sf::RenderWindow window(sf::VideoMode({800,600}), "Arkanoid");
    window.setFramerateLimit(60);
    Menu menu(window.getSize().x, window.getSize().y);
    Game game;
    GameState currentState = GameState::Menu;
    sf::Clock m_deltaClock;

    while (window.isOpen())
    {
        while (const std::optional event = window.pollEvent())
        {
            if (event->is<sf::Event::Closed>())
            {    
                window.close();
            }

            if (const auto* keyPressed = event->getIf<sf::Event::KeyPressed>())
			{
				if (currentState == GameState::Menu)
				{
                    //obsluga menu z poziomu klawiszy (strzalki)
				    if (keyPressed->scancode == sf::Keyboard::Scancode::Up)
				    {
					    menu.myDelay(250);
					    menu.przesunG();
				    }
					
				    if (keyPressed->scancode == sf::Keyboard::Scancode::Down)
				    {
					    menu.myDelay(250);
					    menu.przesunD();
				    }
                    
                    //uruchamianie procedur na skutek wyboru menu (wybor poziomu menu to ENTER))
					if (keyPressed->scancode == sf::Keyboard::Scancode::Enter && menu.getSelectedItem() == 0)
					{
						currentState = GameState::Playing;
					}
						
					if (keyPressed->scancode == sf::Keyboard::Scancode::Enter && menu.getSelectedItem() == 1)
					{
						currentState = GameState::Scores;
					}
						
					if (keyPressed->scancode == sf::Keyboard::Scancode::Enter && menu.getSelectedItem() == 2)
					{
						currentState = GameState::Exiting;
					}
                }

                if (keyPressed->scancode == sf::Keyboard::Scancode::Escape && currentState == GameState::Playing)
                {
                    currentState = GameState::Menu;
                }

                if (keyPressed->scancode == sf::Keyboard::Scancode::Escape && currentState == GameState::Scores)
                {
                    currentState = GameState::Menu;
                }
            }	
        }

        sf::Time dt = m_deltaClock.restart();

        if(currentState == GameState::Playing)
        {
            game.update(dt);

            if(game.czyPrzegrana() == true)
            {
                currentState = GameState::Exiting;
            }
        }

        if(currentState == GameState::Exiting)
        {
            window.close();
        }

        window.clear();

        if(currentState == GameState::Menu)
        {
			menu.draw(window);
        }
        else if(currentState == GameState::Playing)
        {
            game.render(window);
        }

        window.display();
    }
}