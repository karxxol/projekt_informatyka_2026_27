#include "Game.h"
#include "Menu.h"
#include "GameState.h"
#include <iostream>

enum class StanGry { Menu, Playing, Scores, Exiting };

int main()
{
    sf::RenderWindow window(sf::VideoMode({800,600}), "Arkanoid");
    window.setFramerateLimit(60);
    Menu menu(window.getSize().x, window.getSize().y);
    Game game;
    GameState gamestate;
    StanGry currentState = StanGry::Menu;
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
				if (currentState == StanGry::Menu)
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
						currentState = StanGry::Playing;
					}

                    if (keyPressed->scancode == sf::Keyboard::Scancode::Enter && menu.getSelectedItem() == 1)
					{
						if(gamestate.loadFromFile("zapis.txt"))
                        {
                            gamestate.apply(game.getPaletka(), game.getPilka(), game.getBloki());
                            currentState = StanGry::Playing;
                        }
                        else
                        {
                            std::cout << "Brak pliku zapis.txt\n";
                        }
					}
						
					if (keyPressed->scancode == sf::Keyboard::Scancode::Enter && menu.getSelectedItem() == 2)
					{
						currentState = StanGry::Scores;
					}
						
					if (keyPressed->scancode == sf::Keyboard::Scancode::Enter && menu.getSelectedItem() == 3)
					{
						currentState = StanGry::Exiting;
					}
                }

                if (keyPressed->scancode == sf::Keyboard::Scancode::Escape && currentState == StanGry::Playing)
                {
                    currentState = StanGry::Menu;
                }

                if (keyPressed->scancode == sf::Keyboard::Scancode::Escape && currentState == StanGry::Scores)
                {
                    currentState = StanGry::Menu;
                }

                if (keyPressed->scancode == sf::Keyboard::Scancode::F5 && currentState == StanGry::Playing)
                {
                    gamestate.capture(game.getPaletka(), game.getPilka(), game.getBloki());
                    gamestate.saveToFile("zapis.txt");
                    std::cout << "Gra Zapisana!\n";
                }
            }	
        }

        sf::Time dt = m_deltaClock.restart();

        if(currentState == StanGry::Playing)
        {
            game.update(dt);

            if(game.czyPrzegrana() == true)
            {
                currentState = StanGry::Exiting;
            }
        }

        if(currentState == StanGry::Exiting)
        {
            window.close();
        }

        window.clear();

        if(currentState == StanGry::Menu)
        {
			menu.draw(window);
        }
        else if(currentState == StanGry::Playing)
        {
            game.render(window);
        }

        window.display();
    }
}