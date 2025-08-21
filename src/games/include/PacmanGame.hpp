/*
** EPITECH PROJECT, 2025
** B-OOP-400-BAR-4-1-arcade-lodovico.gelatti-mach
** File description:
** PacmanGame.hpp
*/

#ifndef PACMAN_GAME_HPP
#define PACMAN_GAME_HPP

#include "IGame.hpp"
#include <vector>

class PacmanGame : public IGame {
public:
    PacmanGame() = default;
    ~PacmanGame() override = default;

    void init() override;
    void update(const std::vector<int>& events) override;
    void shutdown() override;

    void setGameState(GameState state) override;
    GameState getGameState() const override;
    const std::vector<GameObject>& getGameObjects() const override;

private:
    enum Direction { UP, DOWN, LEFT, RIGHT };

    GameState gameState = GameState::MENU;
    std::vector<GameObject> walls;
    std::vector<GameObject> pacgums;
    std::vector<GameObject> ghosts;
    GameObject pacman;
    Direction direction = RIGHT;
    int moveCounter = 0;

    mutable std::vector<GameObject> visibleObjects;

    void movePacman();
    void generateMap();
    void generateGhosts();
    void checkCollisions();
};

extern "C" IGame* createGame();
extern "C" void destroyGame(IGame*);

#endif
