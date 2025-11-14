// ©2023, XYZ School. All rights reserved.
// Authored by Aleksandr Rybalka (polterageist@gmail.com)

#include <SFML/Graphics.hpp>
#include <cstdlib>

#include "Game.h"

using namespace ApplesGame;

/* Обработчик событий окна */
void HandleWindowEvents(sf::RenderWindow& window)
{
	sf::Event event;
	while (window.pollEvent(event))
	{
		// Close window if close button or Escape key pressed
		if (event.type == sf::Event::Closed)
		{
			window.close();
		}
		if ((event.type == sf::Event::KeyPressed) && (event.key.code == sf::Keyboard::Escape))
		{
			window.close();
		}
	}
}

int main()
{
	// Init random number generator
	unsigned int seed = (unsigned int)time(nullptr); // Get current time as seed. You can also use any other number to fix randomization
	srand(seed);

	// Init window
	sf::RenderWindow window(sf::VideoMode(ApplesGame::SCREEN_WIDTH, ApplesGame::SCREEN_HEGHT), "Try not to get too drunk, Pavel");

	ApplesGame::GameState gameState;
	InitGame(gameState);

	// Init game clock
	sf::Clock game_clock;
	sf::Time lastTime = game_clock.getElapsedTime();

	// Game loop
	while (window.isOpen())
	{
		/* Запускаем обработчик события окна */
		HandleWindowEvents(window);

		if (!window.isOpen())
		{
			return 0;
		}

		/* Запускаем обработчик ввода пользователя */
		HandleInput(gameState);

		// Calculate time delta
		sf::Time currentTime = game_clock.getElapsedTime();
		float timeDelta = currentTime.asSeconds() - lastTime.asSeconds();
		lastTime = currentTime;
		
		/* Обновляем состояние игры */
		UpdateGame(gameState, timeDelta);

		// Draw everything here
		// Clear the window first
		window.clear();

		/* Рисуем игру */
		DrawGame(gameState, window);

		// End the current frame, display window contents on screen
		window.display();
	}

	return 0;
}
