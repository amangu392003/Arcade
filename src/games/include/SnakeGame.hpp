/*
** EPITECH PROJECT, 2025
** B-OOP-400-BAR-4-1-arcade-lodovico.gelatti-mach
** File description:
** SnakeGame.hpp
*/

#ifndef SNAKEGAME_HPP
#define SNAKEGAME_HPP

#include "IGame.hpp"
#include <vector>
#include <cstdlib>
#include <ctime>

class SnakeGame : public IGame {
public:
    SnakeGame() = default;
    ~SnakeGame() override = default;

    void init() override;
    void update(const std::vector<int>& events) override;
    void shutdown() override;

    void setGameState(GameState state) override;
    GameState getGameState() const override;
    const std::vector<GameObject>& getGameObjects() const override;

private:
    struct Vec2 { int x, y; };
    Vec2 direction;

    GameState gameState = GameState::MENU;

    std::vector<GameObject> snake;
    GameObject food;
    mutable std::vector<GameObject> visibleObjects;
    int moveCounter = 0;
    int score = 0;

    void moveSnake();
    void checkCollisions();
    void generateFood();
};

#endif
