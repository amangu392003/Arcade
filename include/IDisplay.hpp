/*
** EPITECH PROJECT, 2025
** B-OOP-400-BAR-4-1-arcade-lodovico.gelatti-mach
** File description:
** IDisplay.hpp
*/

#ifndef IDISPLAY_HPP
#define IDISPLAY_HPP

#include <string>
#include <vector>
#include "IGame.hpp"
#include "GameState.hpp"

class IDisplay {
public:
    virtual ~IDisplay() = default;

    virtual void initialize() = 0;
    virtual void close() = 0;
    virtual void clearScreen() = 0;
    virtual void refreshScreen() = 0;
    virtual void displayGameObjects(const std::vector<IGame::GameObject>& gameObjects) = 0;
    virtual void initializeLibrary(const std::string& libraryType) = 0;

    virtual std::vector<Event> pollEvents() = 0;
};

extern "C" IDisplay* createDisplay();
extern "C" void destroyDisplay(IDisplay*);

#endif
