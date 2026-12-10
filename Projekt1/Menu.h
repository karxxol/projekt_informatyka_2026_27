#include <SFML/Graphics.hpp>
#include <vector>
#define MAX_LICZBA_POZIOMOW 3

class Menu
{

private:
	sf::Font font;
	std::vector <sf::Text>menu;//tablica elementow Text
	int selectedItem = 0;


public:
	Menu(float width, float height);
	~Menu() {};
	void przesunG();//przesun do gory
	void przesunD();//przesun w dol
	int getSelectedItem() { return selectedItem; }//zwroc poziom menu
	void draw(sf::RenderWindow &window);//rysuj menu w oknie
};

int main()
{
	int menu_selected_flag = 0;
	sf::RenderWindow window(sf::VideoMode({800, 600}), "My window");// utworz okno
	Menu menu(window.getSize().x, window.getSize().y);
	// petla wieczna - dopoki okno jest otwarte
	while (window.isOpen())
	{
		// w kazdej iteracji petli sprawdzaj zdarzenia
		
		while (const std::optional event = window.pollEvent())
		{
			// jezeli odebrano zdarzenie "Closed" zamknij okno
			if (event->is<sf::Event::Closed>())
				window.close();
			//jezeli nacisnieto jakikolwiek przycisk
			if (const auto* keyPressed = event->getIf<sf::Event::KeyPressed>())
			{//obsluga menu z poziomu klawiszy (strzalki)
				if (keyPressed->scancode == sf::Keyboard::Scancode::Up)
				{
					myDelay(250);
					menu.przesunG();
				}
					
				if (keyPressed->scancode == sf::Keyboard::Scancode::Down)
				{
					myDelay(250);
					menu.przesunD();
				}
				if (menu_selected_flag == 0)
				{//uruchamianie procedur na skutek wyboru menu (wybor poziomu menu to ENTER))
					if (keyPressed->scancode == sf::Keyboard::Scancode::Enter && menu.getSelectedItem() == 0)
					{
						std::cout << "Uruchamiam gre..." << std::endl;
						menu_selected_flag = 1;
					}
						
					if (keyPressed->scancode == sf::Keyboard::Scancode::Enter && menu.getSelectedItem() == 1)
					{
						std::cout << "Najlepsze wyniki..." << std::endl;
						menu_selected_flag = 1;
					}
						
					if (keyPressed->scancode == sf::Keyboard::Scancode::Enter && menu.getSelectedItem() == 2)
					{
						std::cout << "Koniec gry..." << std::endl;
						menu_selected_flag = 1;
					}
						
				}
				
					
			}			
		}
		


		// wyczysc obszar rysowania
		window.clear();
		

		// tutaj umiesc procedury rysujace...
		// window.draw(...);
		if(menu_selected_flag==0)
			menu.draw(window);

		// ostatnia czynnosc - wyswietl okno wraz zawartoscia
		window.display();
	}

	return 0;
}