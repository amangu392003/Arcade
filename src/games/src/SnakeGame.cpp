/*
** EPITECH PROJECT, 2025
** B-OOP-400-BAR-4-1-arcade-lodovico.gelatti-mach
** File description:
** SnakeGame.cpp
*/

#include "../include/SnakeGame.hpp"
#include <iostream>
#include <cstdlib>
#include <ctime>

void SnakeGame::init() {
    // std::cout << "[SnakeGame] Init called\n";
    std::srand(static_cast<unsigned int>(std::time(nullptr)));
    
    gameState = GameState::RUNNING;
    direction = {1, 0};
    snake.clear();
    visibleObjects.clear();
    moveCounter = 0;
    score = 0;
    
    snake.push_back({40, 12, 1, 1, "", "", "", 'O'});
    
    generateFood();
    
    // std::cout << "[SnakeGame] Initial snake position: " 
    //           << snake[0].x << "," << snake[0].y << "\n";
}

void SnakeGame::update(const std::vector<int>& events) {
    if (gameState != GameState::RUNNING)
        return;

    for (int event : events) {
        switch (event) {
            case 'q':
                gameState = GameState::GAME_OVER;
                break;
            case 'w':
                if (direction.y != 1) direction = {0, -1};
                break;
            case 's':
                if (direction.y != -1) direction = {0, 1};
                break;
            case 'a':
                if (direction.x != 1) direction = {-1, 0};
                break;
            case 'd':
                if (direction.x != -1) direction = {1, 0};
                break;
            case '4':
                // std::cout << "[SnakeGame] Menu toggle requested\n";
                gameState = GameState::GAME_OVER;
                break;
            default:
                break;
        }
    }

    if (++moveCounter >= 5) {
        moveCounter = 0;
        moveSnake();
        checkCollisions();
    }
}

void SnakeGame::shutdown() {
    snake.clear();
    visibleObjects.clear();
}

void SnakeGame::setGameState(GameState state) {
    gameState = state;
}

GameState SnakeGame::getGameState() const {
    return gameState;
}

const std::vector<IGame::GameObject>& SnakeGame::getGameObjects() const {
    visibleObjects.clear();
    
    visibleObjects.push_back(food);
    
    visibleObjects.insert(visibleObjects.end(), snake.begin(), snake.end());
    
    return visibleObjects;
}

void SnakeGame::moveSnake() {
    if (snake.empty()) return;

    GameObject newHead = snake.front();
    newHead.x += direction.x;
    newHead.y += direction.y;

    snake.insert(snake.begin(), newHead);

    if (newHead.x == food.x && newHead.y == food.y) {
        score++;
        generateFood();
    } else {
        snake.pop_back();
    }
}

void SnakeGame::checkCollisions() {
    const GameObject& head = snake.front();
    
    if (head.x <= 0 || head.y <= 0 || head.x >= 79 || head.y >= 23) {
        // std::cout << "[SnakeGame] Wall collision at " << head.x << "," << head.y << "\n";
        gameState = GameState::GAME_OVER;
        return;
    }
    
    for (size_t i = 1; i < snake.size(); ++i) {
        if (head.x == snake[i].x && head.y == snake[i].y) {
            // std::cout << "[SnakeGame] Self collision at " << head.x << "," << head.y << "\n";
            gameState = GameState::GAME_OVER;
            return;
        }
    }
}

void SnakeGame::generateFood() {
    food.x = 1 + (rand() % 77);
    food.y = 1 + (rand() % 21);
    food.sizex = 1;
    food.sizey = 1;
    food.symbol = '*';
    
    for (const auto& segment : snake) {
        if (food.x == segment.x && food.y == segment.y) {
            generateFood();
            return;
        }
    }
}

extern "C" IGame* createGame() {
    // std::cout << "[SnakeGame] createGame()\n";
    return new SnakeGame();
}

extern "C" void destroyGame(IGame* game) {
    delete game;
}
