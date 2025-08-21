/*
** EPITECH PROJECT, 2025
** B-OOP-400-BAR-4-1-arcade-lodovico.gelatti-mach
** File description:
** PacmanGame.cpp
*/

#include "../include/PacmanGame.hpp"
#include <iostream>
#include <cstdlib>
#include <ctime>
#include <algorithm>

void PacmanGame::init() {
    std::srand(static_cast<unsigned int>(std::time(nullptr)));
    gameState = GameState::RUNNING;
    pacgums.clear();
    walls.clear();
    ghosts.clear();
    visibleObjects.clear();
    direction = RIGHT;
    moveCounter = 0;
    pacman = {40, 12, 1, 1, "", "", "", 'C'};
    generateMap();
    generateGhosts();
}

void PacmanGame::generateMap() {
    for (int x = 0; x < 80; ++x) {
        walls.push_back({x, 0, 1, 1, "", "", "", '#'});
        walls.push_back({x, 23, 1, 1, "", "", "", '#'});
    }
    for (int y = 1; y < 23; ++y) {
        walls.push_back({0, y, 1, 1, "", "", "", '#'});
        walls.push_back({79, y, 1, 1, "", "", "", '#'});
    }

    for (int y = 2; y < 22; y += 2) {
        for (int x = 2; x < 78; x += 2) {
            pacgums.push_back({x, y, 1, 1, "", "", "", '.'});
        }
    }
}   

void PacmanGame::generateGhosts() {
    ghosts.push_back({38, 10, 1, 1, "", "", "", 'G'});
    ghosts.push_back({42, 10, 1, 1, "", "", "", 'G'});
}

void PacmanGame::update(const std::vector<int>& events) {
    if (gameState != GameState::RUNNING) return;

    for (int event : events) {
        switch (event) {
            case 'q':
                gameState = GameState::GAME_OVER;
                break;
            case 'w':
                direction = UP;
                break;
            case 's':
                direction = DOWN;
                break;
            case 'a':
                direction = LEFT;
                break;
            case 'd':
                direction = RIGHT;
                break;
            case '4':
                gameState = GameState::GAME_OVER;
                break;
            default:
                break;
        }
    }

    if (++moveCounter >= 5) {
        moveCounter = 0;
        movePacman();
        checkCollisions();
    }
}

void PacmanGame::movePacman() {
    int dx = 0, dy = 0;
    switch (direction) {
        case UP: dy = -1; break;
        case DOWN: dy = 1; break;
        case LEFT: dx = -1; break;
        case RIGHT: dx = 1; break;
    }

    int newX = pacman.x + dx;
    int newY = pacman.y + dy;

    for (const auto& wall : walls) {
        if (wall.x == newX && wall.y == newY) return;
    }

    pacman.x = newX;
    pacman.y = newY;
}

void PacmanGame::checkCollisions() {
    pacgums.erase(
        std::remove_if(pacgums.begin(), pacgums.end(), [&](const GameObject& g) {
            return g.x == pacman.x && g.y == pacman.y;
        }),
        pacgums.end()
    );

    for (const auto& ghost : ghosts) {
        if (ghost.x == pacman.x && ghost.y == pacman.y) {
            gameState = GameState::GAME_OVER;
            return;
        }
    }

    if (pacgums.empty()) {
        std::cout << "[Pacman] You win!\n";
        gameState = GameState::GAME_OVER;
    }
}

void PacmanGame::shutdown() {
    pacgums.clear();
    walls.clear();
    ghosts.clear();
    visibleObjects.clear();
}

void PacmanGame::setGameState(GameState state) {
    gameState = state;
}

GameState PacmanGame::getGameState() const {
    return gameState;
}

const std::vector<IGame::GameObject>& PacmanGame::getGameObjects() const {
    visibleObjects.clear();
    visibleObjects.insert(visibleObjects.end(), walls.begin(), walls.end());
    visibleObjects.insert(visibleObjects.end(), pacgums.begin(), pacgums.end());
    visibleObjects.insert(visibleObjects.end(), ghosts.begin(), ghosts.end());
    visibleObjects.push_back(pacman);
    return visibleObjects;
}

extern "C" IGame* createGame() {
    return new PacmanGame();
}

extern "C" void destroyGame(IGame* game) {
    delete game;
}
