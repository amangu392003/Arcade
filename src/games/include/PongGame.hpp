/*
** EPITECH PROJECT, 2025
** B-OOP-400-BAR-4-1-arcade-lodovico.gelatti-mach
** File description:
** PongGame.hpp
*/

#ifndef PONGGAME_HPP
#define PONGGAME_HPP

#include "IGame.hpp"
#include <vector>

class PongGame : public IGame {
public:
    void init() override;
    void update(const std::vector<int>& events) override;
    void shutdown() override;
    void setGameState(GameState state) override;
    GameState getGameState() const override;
    const std::vector<IGame::GameObject>& getGameObjects() const override;

private:
    GameState gameState = GameState::MENU;
    std::vector<GameObject> gameObjects;
    int ballSpeedX = 1;
    int ballSpeedY = 1;
    int leftPaddleSpeed = 0;
    int rightPaddleSpeed = 0;
    int ballX = 40;
    int ballY = 12;
    int leftPaddleY = 10;
    int rightPaddleY = 10;
    int moveCounter = 0;

    void moveBall();
    void movePaddles();
    void checkCollisions();
    void resetBall();
};

extern "C" IGame* createGame();
extern "C" void destroyGame(IGame* game);

#endif
