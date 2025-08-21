/*
** EPITECH PROJECT, 2025
** B-OOP-400-BAR-4-1-arcade-lodovico.gelatti-mach
** File description:
** NcursesDisplay.cpp
*/

#include "../include/NcursesDisplay.hpp"
#include <ctime>
#include <cstdlib>

void NcursesDisplay::initialize() {
    // std::cout << "[NcursesDisplay] Initializing ncurses...\n";
    if (initscr() == NULL) {
        std::cerr << "[NcursesDisplay] Error initializing ncurses!" << std::endl;
        exit(1);
    }
    
    if (has_colors()) {
        start_color();
        init_pair(1, COLOR_GREEN, COLOR_BLACK);
        init_pair(2, COLOR_RED, COLOR_BLACK);
        init_pair(3, COLOR_BLUE, COLOR_BLACK);
    }
    
    int maxY, maxX;
    getmaxyx(stdscr, maxY, maxX);
    if (maxY < 24 || maxX < 80) {
        endwin();
        throw std::runtime_error("Terminal too small! Minimum 80x24 columns");
    }
    
    noecho();
    cbreak();
    keypad(stdscr, TRUE);
    curs_set(0);
    nodelay(stdscr, TRUE);
    mousemask(ALL_MOUSE_EVENTS, NULL);
    
    lastRefreshTime = std::chrono::steady_clock::now();
    
    std::srand(std::time(nullptr));
}

void NcursesDisplay::close() {
    // std::cout << "[NcursesDisplay] Closing ncurses...\n";
    endwin();
}

void NcursesDisplay::clearScreen() {
    clear();
}

void NcursesDisplay::refreshScreen() {
    auto now = std::chrono::steady_clock::now();
    auto elapsed = std::chrono::duration_cast<std::chrono::milliseconds>(
        now - lastRefreshTime).count();
    
    if (elapsed >= refreshRateLimit) {
        refresh();
        lastRefreshTime = now;
    }
}

void NcursesDisplay::displayGameObjects(const std::vector<IGame::GameObject>& gameObjects) {    
    int maxY, maxX;
    getmaxyx(stdscr, maxY, maxX);
    
    attron(COLOR_PAIR(3));
    for (int x = 0; x < 80; x++) {
        mvaddch(0, x, '#');
        mvaddch(23, x, '#');
    }
    for (int y = 0; y < 24; y++) {
        mvaddch(y, 0, '#');
        mvaddch(y, 79, '#');
    }
    attroff(COLOR_PAIR(3));
    
    int snakeBody = 0;
    int pacgumsLeft = 0;
    bool isMenu = false;
    int paddleCount = 0;

    for (const auto& obj : gameObjects) {
        if (obj.symbol == 'O') snakeBody++;
        if (obj.symbol == '.') pacgumsLeft++;
        if (obj.symbol == '>') isMenu = true;
        if (obj.symbol == '|') paddleCount++;
    }

    if (isMenu) {
        mvprintw(0, 30, "[ MENU ]");
    } else if (pacgumsLeft > 0) {
        mvprintw(0, 30, "[ PACGUMS LEFT: %d ]", pacgumsLeft);
    } else if (snakeBody > 0 && paddleCount == 0 && pacgumsLeft == 0 && !isMenu) {
        mvprintw(0, 30, "[ SNAKE LENGTH: %d ]", snakeBody - 1);
    } else if (paddleCount >= 2) {
        mvprintw(0, 30, "[ PONG MODE ]");
    } else {
        mvprintw(0, 30, "[ GAME ]");
    }

    mvprintw(23, 5, "Controls: WASD = move | Q = quit | 2 = switch display");

    for (const auto& obj : gameObjects) {
        if (obj.y > 0 && obj.y < maxY-1 && obj.x > 0 && obj.x < maxX-1) {
            if (obj.symbol == 'O') {
                attron(COLOR_PAIR(1));
                mvaddch(obj.y, obj.x, obj.symbol);
                attroff(COLOR_PAIR(1));
            } else if (obj.symbol == '*') {
                attron(COLOR_PAIR(2));
                mvaddch(obj.y, obj.x, obj.symbol);
                attroff(COLOR_PAIR(2));
            } else {
                mvaddch(obj.y, obj.x, obj.symbol);
            }
        }
    }
}

void NcursesDisplay::initializeLibrary(const std::string& libraryType) {
    (void)libraryType;
}

std::vector<Event> NcursesDisplay::pollEvents() {
    std::vector<Event> events;
    
    int ch = getch();
    if (ch == KEY_MOUSE) {
        MEVENT mouseEvent;
        if (getmouse(&mouseEvent) == OK) {
            events.push_back({EventType::MOUSE_CLICK, 0, mouseEvent.x, mouseEvent.y, false});
        }
    } else if (ch != ERR) {
        events.push_back({EventType::KEY_PRESS, ch, 0, 0, false});
    }

    return events;
}

extern "C" IDisplay* createDisplay() {
    // std::cout << "[NcursesDisplay] createDisplay called\n";
    return new NcursesDisplay();
}

extern "C" void destroyDisplay(IDisplay* display) {
    delete display;
}
