#include "UI.h"
#include "Game.h"
#include <string>

namespace ApplesGame
{
	void InitUI(UIState& uiState, const sf::Font& font) 
	{
		uiState.scoreText.setFont(font);
		uiState.scoreText.setCharacterSize(24);
		uiState.scoreText.setFillColor(sf::Color::Yellow);
		
		uiState.currentSpeed.setFont(font);
		uiState.currentSpeed.setCharacterSize(20);
		uiState.currentSpeed.setFillColor(sf::Color::White);
		
		
		uiState.playerSize.setFont(font);
		uiState.playerSize.setCharacterSize(20);
		uiState.playerSize.setFillColor(sf::Color::Green);

		uiState.inputHintText.setFont(font);
		uiState.inputHintText.setCharacterSize(24);
		uiState.inputHintText.setFillColor(sf::Color::White);
		uiState.inputHintText.setString("Use arrow keys to move, Space to restart, ESC to exit");
		uiState.inputHintText.setOrigin(GetTextOrigin(uiState.inputHintText, { 1.f, 0.f } ));

		uiState.isGameOverTextVisible = false;
		uiState.gameOverText.setFont(font);
		uiState.gameOverText.setCharacterSize(48);
		uiState.gameOverText.setStyle(sf::Text::Bold);
		uiState.gameOverText.setFillColor(sf::Color::Red);
		uiState.gameOverText.setString("DRUNKED");
		uiState.gameOverText.setOrigin(GetTextOrigin(uiState.gameOverText, { 0.5f, 0.5f }));
	}

	void UpdateUI(UIState& uiState, const struct GameState& gameState, float timeDelta)
	{
		uiState.scoreText.setString("Vodka drunk: " + std::to_string(gameState.numEatenApples));
		uiState.currentSpeed.setString("Pavel speed: " + std::to_string(static_cast<int>(std::round(gameState.player.speed))));
		uiState.playerSize.setString("Pavel size: " + std::to_string(static_cast<int>(std::round(gameState.player.size))));

		uiState.isGameOverTextVisible = gameState.isGameOver;
		sf::Color gameOverTextColor = (int)gameState.timeSinceGameOver % 2 ? sf::Color::Red : sf::Color::Yellow;
		uiState.gameOverText.setFillColor(gameOverTextColor);
	}

	void DrawUI(UIState& uiState, sf::RenderWindow& window)
	{
		uiState.scoreText.setPosition(10.f, 10.f);
		window.draw(uiState.scoreText);
		
		uiState.currentSpeed.setPosition(10.f, 50.f);
		window.draw(uiState.currentSpeed);
		
		uiState.playerSize.setPosition(10.f, 85.f);
		window.draw(uiState.playerSize);

		uiState.inputHintText.setPosition(window.getSize().x - 10.f, 10.f);
		window.draw(uiState.inputHintText);

		if (uiState.isGameOverTextVisible)
		{
			uiState.gameOverText.setPosition(window.getSize().x / 2.f, window.getSize().y / 2.f);
			window.draw(uiState.gameOverText);
		}
	}

}

