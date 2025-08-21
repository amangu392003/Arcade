/*
** EPITECH PROJECT, 2024
** B-OOP-400-BAR-4-1-arcade-lodovico.gelatti-mach
** File description:
** MenuGame.cpp
*/

#include "../include/MenuGame.hpp"
#include <iostream>
#include <cstdlib>

void MenuGame::init() {
    // std::cout << "[MenuGame] Initializing menu\n";
    gameState = GameState::RUNNING;
    selectedOption = 0;
    buildMenuObjects();
}

void MenuGame::update(const std::vector<int>& events) {
    for (int event : events) {
        switch (event) {
            case 'q':
                gameState = GameState::GAME_OVER;
                break;
            case 'w':
                selectedOption = (selectedOption - 1 + menuOptions.size()) % menuOptions.size();
                buildMenuObjects();
                break;
            case 's':
                selectedOption = (selectedOption + 1) % menuOptions.size();
                buildMenuObjects();
                break;
            case '\r':
            case '\n':
            case ' ':
                handleSelection();
                break;
            default:
                break;
        }
    }
}

void MenuGame::shutdown() {
    // std::cout << "[MenuGame] Shutting down menu\n";
    menuObjects.clear();
    visibleObjects.clear();
}

void MenuGame::setGameState(GameState state) {
    gameState = state;
}

GameState MenuGame::getGameState() const {
    return gameState;
}

const std::vector<IGame::GameObject>& MenuGame::getGameObjects() const {
    visibleObjects.clear();
    visibleObjects.insert(visibleObjects.end(), menuObjects.begin(), menuObjects.end());
    return visibleObjects;
}

void MenuGame::addTextObject(int x, int y, const std::string& text, char symbol) {
    for (size_t i = 0; i < text.length(); ++i) {
        GameObject textObj = {
            x + static_cast<int>(i), 
            y, 
            1, 
            1, 
            "", 
            "", 
            "", 
            (symbol == ' ' ? text[i] : symbol)
        };
        menuObjects.push_back(textObj);
    }
}

void MenuGame::buildMenuObjects() {
    menuObjects.clear();

    // Draw menu borders
    for (int x = 10; x < 70; x++) {
        menuObjects.push_back({x, 3, 1, 1, "", "", "", '-'});
        menuObjects.push_back({x, 21, 1, 1, "", "", "", '-'});
    }
    for (int y = 3; y < 22; y++) {
        menuObjects.push_back({10, y, 1, 1, "", "", "", '|'});
        menuObjects.push_back({69, y, 1, 1, "", "", "", '|'});
    }

    menuObjects.push_back({10, 3, 1, 1, "", "", "", '+'});
    menuObjects.push_back({69, 3, 1, 1, "", "", "", '+'});
    menuObjects.push_back({10, 21, 1, 1, "", "", "", '+'});
    menuObjects.push_back({69, 21, 1, 1, "", "", "", '+'});

    // Add menu title
    addTextObject(30, 5, "ARCADE MENU");

    // Add menu options
    for (size_t i = 0; i < menuOptions.size(); ++i) {
        bool isSelected = (i == selectedOption);

        char indicator = isSelected ? '>' : ' ';
        menuObjects.push_back({25, 10 + static_cast<int>(i) * 2, 1, 1, "", "", "", indicator});

        for (size_t j = 0; j < menuOptions[i].length(); ++j) {
            char c = menuOptions[i][j];
            char displayChar = isSelected ? toupper(c) : c;

            GameObject option = {28 + static_cast<int>(j), 10 + static_cast<int>(i) * 2, 1, 1, "", "", "", displayChar};
            menuObjects.push_back(option);
        }
    }

    // Add controls hint
    addTextObject(16, 18, "W/S-Navigate | Enter-Select | Q-Quit | M-Menu");
}

void MenuGame::handleSelection() {
    switch (selectedOption) {
        case 0: // Snake
            gameState = GameState::GAME_OVER;
            setenv("ARCADE_SNAKE", "1", 1);
            break;
        case 1: // Pong
            gameState = GameState::GAME_OVER;
            setenv("ARCADE_PONG", "1", 1);
            break;
        case 2: // Pacman
            gameState = GameState::GAME_OVER;
            setenv("ARCADE_PACMAN", "1", 1);
            break;
        case 3: // Minesweeper
            gameState = GameState::GAME_OVER;
            setenv("ARCADE_MINESWEEPER", "1", 1);
            break;
        case 4: // Exit Arcade
            gameState = GameState::GAME_OVER;
            setenv("ARCADE_EXIT", "1", 1);
            break;
        default:
            break;
    }
}

extern "C" IGame* createGame() {
    // std::cout << "[MenuGame] Creating menu game\n";
    return new MenuGame();
}

extern "C" void destroyGame(IGame* game) {
    delete game;
}