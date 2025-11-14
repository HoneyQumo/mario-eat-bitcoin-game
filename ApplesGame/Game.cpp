#include "Game.h"
#include <assert.h>
#include <iostream>


namespace ApplesGame
{
    /* Инициализирует игру */
    void InitGame(GameState& gameState)
    {
        /* Загружаем ассеты из файла */
        // Init game resources (terminate if error)
        // assert(gameState.playerTexture.loadFromFile(RESOURCES_PATH + "Pacman.png"));
        assert(gameState.playerTexture.loadFromFile(RESOURCES_PATH + "Pavel2.png"));
        // assert(gameState.appleTexture.loadFromFile(RESOURCES_PATH + "Apple.png"));
        assert(gameState.appleTexture.loadFromFile(RESOURCES_PATH + "Vodka.png"));
        assert(gameState.font.loadFromFile(RESOURCES_PATH + "Fonts/Roboto-Regular.ttf"));

        /* Инициализирует интерфейс */
        InitUI(gameState.uiState, gameState.font);

        /* Сбрасываем игру по дефолту */
        RestartGame(gameState);
    }

    void RestartGame(GameState& gameState)
    {
        // Init player
        InitPlayer(gameState.player, gameState.playerTexture);

        // Init apples
        for (int i = 0; i < NUM_APPLES; i++)
        {
            InitApple(gameState.apples[i], gameState.appleTexture);
        }

        // Init game state
        gameState.numEatenApples = 0;
        gameState.isGameOver = false;
        gameState.timeSinceGameOver = 0.f;
    }

    /*  
     * Обработчик для ввода пользователя
     * Обрабатываем пробел, стрелки + WASD (добавил)
     */
    void HandleInput(GameState& gameState)
    {
        if (gameState.isGameOver)
        {
            if (sf::Keyboard::isKeyPressed(sf::Keyboard::Space))
            {
                RestartGame(gameState);
            }

            // We don't handle input in game over state
            return;
        }

        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Up) || sf::Keyboard::isKeyPressed(sf::Keyboard::W))
        {
            gameState.player.direction = PlayerDirection::Up;
        }
        else if (sf::Keyboard::isKeyPressed(sf::Keyboard::Right) || sf::Keyboard::isKeyPressed(sf::Keyboard::D))
        {
            gameState.player.direction = PlayerDirection::Right;
        }
        else if (sf::Keyboard::isKeyPressed(sf::Keyboard::Down) || sf::Keyboard::isKeyPressed(sf::Keyboard::S))
        {
            gameState.player.direction = PlayerDirection::Down;
        }
        else if (sf::Keyboard::isKeyPressed(sf::Keyboard::Left) || sf::Keyboard::isKeyPressed(sf::Keyboard::A))
        {
            gameState.player.direction = PlayerDirection::Left;
        }
    }


    /* Основная функция-двигатель игры */
    void UpdateGame(GameState& gameState, float timeDelta)
    {
        /* Если игра не проиграна */
        if (!gameState.isGameOver)
        {
            // Update player
            UpdatePlayer(gameState.player, timeDelta);

            for (int i = 0; i < NUM_APPLES; i++)
            {
                // Check collision with apple
                if (HasPlayerCollisionWithApple(gameState.player, gameState.apples[i]))
                {
                    // Move apple to a new random position
                    InitApple(gameState.apples[i], gameState.appleTexture);
                    
                    gameState.apples[i].sprite.setColor(i % 2 == 0 ? sf::Color::Green : sf::Color::Magenta);
                    
                    // Increase eaten apples counter
                    gameState.numEatenApples++;

                    // Increase player speed
                    gameState.player.speed += ACCELERATION;

                    // Обновление размера спрайта игрока
                    gameState.player.size += 5;
                }
            }

            // Check collision with screen border
            if (HasPlayerCollisionWithScreenBorder(gameState.player))
            {
                gameState.isGameOver = true;
                gameState.timeSinceGameOver = 0.f;
            }
        }
        else
        {
            gameState.timeSinceGameOver += timeDelta;
        }

        /* Обновление значений в интерфейсе(Худе) */
        UpdateUI(gameState.uiState, gameState, timeDelta);
    }

    void DrawGame(GameState& gameState, sf::RenderWindow& window)
    {
        // Draw player
        DrawPlayer(gameState.player, window);
        // Draw apples
        for (int i = 0; i < NUM_APPLES; i++)
        {
            DrawApple(gameState.apples[i], window);
        }

        DrawUI(gameState.uiState, window);
    }
}
