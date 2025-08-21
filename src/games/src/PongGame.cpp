/*
** EPITECH PROJECT, 2025
** B-OOP-400-BAR-4-1-arcade-lodovico.gelatti-mach
** File description:
** PongGame.cpp
*/

#include "../include/PongGame.hpp"
#include <cstdlib>
#include <ctime>

void PongGame::init() {
    gameState = GameState::RUNNING;
    ballX = 40;
    ballY = 12;
    leftPaddleY = 10;
    rightPaddleY = 10;
    ballSpeedX = 1;
    ballSpeedY = 1;
    moveCounter = 0;
    gameObjects.clear();

    GameObject leftPaddle = {1, leftPaddleY, 1, 4, "", "", "", '|'};
    GameObject rightPaddle = {78, rightPaddleY, 1, 4, "", "", "", '|'};
    GameObject ball = {ballX, ballY, 1, 1, "", "", "", 'O'};

    gameObjects.push_back(leftPaddle);
    gameObjects.push_back(rightPaddle);
    gameObjects.push_back(ball);
}

void PongGame::update(const std::vector<int>& events) {
    if (gameState != GameState::RUNNING)
        return;

    for (int event : events) {
        switch (event) {
            case 'q':
                gameState = GameState::GAME_OVER;
                break;
            case 'w': // Left paddle up
                leftPaddleSpeed = -1;
                break;
            case 's': // Left paddle down
                leftPaddleSpeed = 1;
                break;
            case 'o': // Right paddle up (legacy key)
                rightPaddleSpeed = -1;
                break;
            case 'l': // Right paddle down (legacy key)
                rightPaddleSpeed = 1;
                break;
            case 259: // Up arrow key (right paddle up)
                rightPaddleSpeed = -1;
                break;
            case 258: // Down arrow key (right paddle down)
                rightPaddleSpeed = 1;
                break;
            case '4':
                gameState = GameState::GAME_OVER;
                break;
            default:
                break;
        }
    }

    movePaddles();

    if (++moveCounter >= 3) {
        moveCounter = 0;
        moveBall();
        checkCollisions();
    }
}

void PongGame::shutdown() {
    gameObjects.clear();
}

void PongGame::setGameState(GameState state) {
    gameState = state;
}

GameState PongGame::getGameState() const {
    return gameState;
}

const std::vector<IGame::GameObject>& PongGame::getGameObjects() const {
    return gameObjects;
}

void PongGame::moveBall() {
    ballX += ballSpeedX;
    ballY += ballSpeedY;

    if (ballY <= 0 || ballY >= 23) {
        ballSpeedY = -ballSpeedY;
    }

    if (ballX <= 1 && ballY >= leftPaddleY && ballY <= leftPaddleY + 3) {
        ballSpeedX = -ballSpeedX;
    }

    if (ballX >= 78 && ballY >= rightPaddleY && ballY <= rightPaddleY + 3) {
        ballSpeedX = -ballSpeedX;
    }

    if (ballX <= 0 || ballX >= 79) {
        resetBall();
    }

    gameObjects[2].x = ballX;
    gameObjects[2].y = ballY;
}

void PongGame::movePaddles() {
    int newLeftPaddleY = leftPaddleY + leftPaddleSpeed;
    int newRightPaddleY = rightPaddleY + rightPaddleSpeed;

    if (newLeftPaddleY < 1) {
        newLeftPaddleY = 1;
    } else if (newLeftPaddleY > 22 - 3) {
        newLeftPaddleY = 22 - 3;
    }

    if (newRightPaddleY < 1) {
        newRightPaddleY = 1;
    } else if (newRightPaddleY > 22 - 3) {
        newRightPaddleY = 22 - 3;
    }

    leftPaddleY = newLeftPaddleY;
    rightPaddleY = newRightPaddleY;

    leftPaddleSpeed = 0;
    rightPaddleSpeed = 0;

    gameObjects[0].y = leftPaddleY;
    gameObjects[1].y = rightPaddleY;
}

void PongGame::checkCollisions() {
    if (ballX <= 0 || ballX >= 79) {
        gameState = GameState::GAME_OVER;
    }
}

void PongGame::resetBall() {
    ballX = 40;
    ballY = 12;
}

extern "C" IGame* createGame() {
    return new PongGame();
}

extern "C" void destroyGame(IGame* game) {
    delete game;
}
