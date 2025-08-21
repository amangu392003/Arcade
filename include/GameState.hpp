/*
** EPITECH PROJECT, 2025
** B-OOP-400-BAR-4-1-arcade-lodovico.gelatti-mach
** File description:
** GameState.hpp
*/

#ifndef GAMESTATE_HPP
#define GAMESTATE_HPP

enum class GameState {
    MENU,
    RUNNING,
    PAUSED,
    GAME_OVER
};

enum class EventType {
    KEY_PRESS,
    MOUSE_CLICK,
    WINDOW_RESIZE
};

struct Event {
    EventType type;
    int keyCode;
    int mouseX, mouseY;
    bool isWindowClosed;
};

#endif
