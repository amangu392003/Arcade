/*
** EPITECH PROJECT, 2025
** B-OOP-400-BAR-4-1-arcade-lodovico.gelatti-mach
** File description:
** CoreManager.hpp
*/

#ifndef COREMANAGER_HPP
#define COREMANAGER_HPP

#include "../../../include/IDisplay.hpp"
#include "../../../include/IGame.hpp"
#include "LibraryLoader.hpp"
#include <memory>
#include <string>
#include <vector>
#include <map>

class CoreManager {
public:
    CoreManager(const std::string& initialDisplayPath);
    ~CoreManager();

    void run();

private:
    void switchDisplay();
    void switchGame();
    void toggleMenu();

    std::string _initialDisplayPath;
    std::string _currentGamePath;

    std::vector<std::string> _displayLibs = {
        "lib/arcade_ncurses.so",
        "lib/arcade_sdl2.so"
    };
    std::vector<std::string> _gameLibs = {
        "lib/arcade_menu.so",
        "lib/arcade_snake.so",
        "lib/arcade_pong.so",
        "lib/arcade_pacman.so",
        "lib/arcade_minesweeper.so",
    };

    int _currentDisplayIndex = 0;
    int _currentGameIndex = 0;

    std::unique_ptr<IDisplay> _display;
    std::unique_ptr<IGame> _game;
    std::unique_ptr<IGame> _menu;

    std::map<std::string, std::unique_ptr<IGame>> savedGames;
    void saveCurrentGameState();
    void restoreGameState(const std::string& gamePath);
};

#endif // COREMANAGER_HPP
