/*
** EPITECH PROJECT, 2025
** B-OOP-400-BAR-4-1-arcade-lodovico.gelatti-mach
** File description:
** NcursesDisplay.hpp
*/

#ifndef NCURSES_DISPLAY_HPP
#define NCURSES_DISPLAY_HPP

#include "IDisplay.hpp"
#include <ncurses.h>
#include <vector>
#include <iostream>
#include <chrono>

class NcursesDisplay : public IDisplay {
public:
    void initialize() override;
    void close() override;
    void clearScreen() override;
    void refreshScreen() override;
    void displayGameObjects(const std::vector<IGame::GameObject>& gameObjects) override;
    void initializeLibrary(const std::string& libraryType) override;
    std::vector<Event> pollEvents() override;
private:
    std::chrono::time_point<std::chrono::steady_clock> lastRefreshTime;
    const int refreshRateLimit = 33;
    int score = 0;
};

extern "C" IDisplay* createDisplay();
extern "C" void destroyDisplay(IDisplay* display);

#endif
