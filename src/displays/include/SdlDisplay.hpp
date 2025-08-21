/*
** EPITECH PROJECT, 2025
** B-OOP-400-BAR-4-1-arcade-lodovico.gelatti-mach
** File description:
** SdlDisplay.hpp
*/

#ifndef SDL_DISPLAY_HPP
#define SDL_DISPLAY_HPP

#include "IDisplay.hpp"
#include <SDL2/SDL.h>
#include <SDL2/SDL_ttf.h>
#include <vector>
#include <iostream>
#include <string>

class SdlDisplay : public IDisplay {
public:
    SdlDisplay();
    ~SdlDisplay();
    void initialize() override;
    void close() override;
    void clearScreen() override;
    void refreshScreen() override;
    void displayGameObjects(const std::vector<IGame::GameObject>& gameObjects) override;
    void initializeLibrary(const std::string& libraryType) override;
    std::vector<Event> pollEvents() override;

private:
    SDL_Window* window;
    SDL_Renderer* renderer;
    TTF_Font* font;
    
    void renderText(const std::string& text, int x, int y, SDL_Color color);
    int calculateScore(const std::vector<IGame::GameObject>& gameObjects);
};

extern "C" IDisplay* createDisplay();
extern "C" void destroyDisplay(IDisplay* display);

#endif
