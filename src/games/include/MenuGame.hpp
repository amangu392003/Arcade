/*
** EPITECH PROJECT, 2024
** B-OOP-400-BAR-4-1-arcade-lodovico.gelatti-mach
** File description:
** MenuGame.hpp
*/

#ifndef MENU_GAME_HPP
#define MENU_GAME_HPP

#include "IGame.hpp"
#include <vector>
#include <string>

class MenuGame : public IGame {
public:
    MenuGame() = default;
    ~MenuGame() override = default;

    void init() override;
    void update(const std::vector<int>& events) override;
    void shutdown() override;

    void setGameState(GameState state) override;
    GameState getGameState() const override;
    const std::vector<GameObject>& getGameObjects() const override;

private:
    GameState gameState = GameState::MENU;
    std::vector<GameObject> menuObjects;
    mutable std::vector<GameObject> visibleObjects;
    
    size_t selectedOption = 0;
    std::vector<std::string> menuOptions = {
        "Play Snake Game",
        "Play Pong Game",
        "Play Pacman Game",
        "Play Minesweeper Game",
        "Exit Arcade"
    };
    
    void buildMenuObjects();
    void handleSelection();
    void addTextObject(int x, int y, const std::string& text, char symbol = ' ');
};

#endif // MENU_GAME_HPP