/*
** EPITECH PROJECT, 2025
** B-OOP-400-BAR-4-1-arcade-lodovico.gelatti-mach
** File description:
** IGame.hpp
*/

#ifndef IGAME_HPP
#define IGAME_HPP

#include "GameState.hpp"
#include <vector>
#include <string>

class IGame {
public:
    virtual ~IGame() = default;

    virtual void init() = 0;
    virtual void update(const std::vector<int>& events) = 0;
    virtual void shutdown() = 0;

    virtual void setGameState(GameState state) = 0;
    virtual GameState getGameState() const = 0;

    struct GameObject {
        int x, y, sizex, sizey;
        std::string asset, color, text;
        char symbol;
    };

    virtual const std::vector<GameObject>& getGameObjects() const = 0;
};

extern "C" IGame* createGame();
extern "C" void destroyGame(IGame*);

#endif
