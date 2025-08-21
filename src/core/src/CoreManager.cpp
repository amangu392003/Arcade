#include "../include/CoreManager.hpp"
#include "IDisplay.hpp"
#include <iostream>
#include <chrono>
#include <thread>
#include <stdexcept>

CoreManager::CoreManager(const std::string& initialDisplayPath)
    : _initialDisplayPath(initialDisplayPath), _currentGameIndex(0)
{
    bool matchFound = false;

    for (size_t i = 0; i < _displayLibs.size(); ++i) {
        std::size_t pos = _displayLibs[i].find_last_of('/');
        std::string fileName = (pos != std::string::npos) ? _displayLibs[i].substr(pos + 1) : _displayLibs[i];

        std::size_t inputPos = _initialDisplayPath.find_last_of('/');
        std::string inputFileName = (inputPos != std::string::npos) ? _initialDisplayPath.substr(inputPos + 1) : _initialDisplayPath;

        if (fileName == inputFileName) {
            _currentDisplayIndex = i;
            matchFound = true;
            break;
        }
    }

    if (!matchFound) {
        throw std::runtime_error("Invalid display library: " + _initialDisplayPath);
    }

    _currentGamePath = _gameLibs[_currentGameIndex];

    _display.reset(LibraryLoader::loadDisplay<IDisplay>(_displayLibs[_currentDisplayIndex]));
    _game.reset(LibraryLoader::loadGame<IGame>(_currentGamePath));

    _display->initialize();
    _game->init();
}

CoreManager::~CoreManager()
{
    if (_game) {
        _game->shutdown();
        _game.reset();
    }

    if (_display) {
        _display->close();
        _display.reset();
    }

    LibraryLoader::unloadAll();
}

void CoreManager::switchDisplay()
{
    _display->close();
    _display.reset();

    _currentDisplayIndex = (_currentDisplayIndex + 1) % _displayLibs.size();
    _display.reset(LibraryLoader::loadDisplay<IDisplay>(_displayLibs[_currentDisplayIndex]));
    _display->initialize();
}

void CoreManager::switchGame() {
    saveCurrentGameState();
    _currentGameIndex = (_currentGameIndex + 1) % _gameLibs.size();
    _currentGamePath = _gameLibs[_currentGameIndex];
    restoreGameState(_currentGamePath);
}

void CoreManager::toggleMenu() {
    saveCurrentGameState();
    _currentGameIndex = 0;
    _currentGamePath = _gameLibs[_currentGameIndex];
    _game.reset(LibraryLoader::loadGame<IGame>(_currentGamePath));
    _game->init();
}

void CoreManager::saveCurrentGameState() {
    if (_game) {
        savedGames[_currentGamePath] = std::move(_game);
    }
}

void CoreManager::restoreGameState(const std::string& gamePath) {
    if (savedGames.find(gamePath) != savedGames.end()) {
        _game = std::move(savedGames[gamePath]);
    } else {
        _game.reset(LibraryLoader::loadGame<IGame>(gamePath));
    }
}

void CoreManager::run() {
    const int targetFPS = 30;
    const int frameDelay = 1000 / targetFPS;
    bool exitGame = false;

    while (!exitGame) {
        if (getenv("ARCADE_EXIT")) {
            unsetenv("ARCADE_EXIT");
            exitGame = true;
            break;
        }

        auto frameStart = std::chrono::steady_clock::now();

        try {
            _display->clearScreen();

            auto events = _display->pollEvents();
            std::vector<int> eventCodes;
            for (const auto& event : events) {
                if (event.type == EventType::KEY_PRESS) {
                    eventCodes.push_back(event.keyCode);
                }
            }

            for (int code : eventCodes) {
                if (code == 'q') {
                    exitGame = true;
                    break;
                }
                if (code == '2') switchDisplay();
                if (code == 'r') {
                    _game->shutdown();
                    _game.reset(LibraryLoader::loadGame<IGame>(_currentGamePath));
                    _game->init();
                }
                if (code == 'm') {
                    toggleMenu();
                    eventCodes.erase(std::remove(eventCodes.begin(), eventCodes.end(), 'm'), eventCodes.end());
                    _display->clearScreen();
                }
            }

            if (exitGame) break;

            _game->update(eventCodes);
            _display->displayGameObjects(_game->getGameObjects());

            if (_game->getGameState() == GameState::GAME_OVER) {
                if (getenv("ARCADE_PONG")) {
                    unsetenv("ARCADE_PONG");
                    _currentGameIndex = 2;
                } else if (getenv("ARCADE_SNAKE")) {
                    unsetenv("ARCADE_SNAKE");
                    _currentGameIndex = 1;
                } else if (getenv("ARCADE_PACMAN")) {
                    unsetenv("ARCADE_PACMAN");
                    _currentGameIndex = 3;
                } else if (getenv("ARCADE_MINESWEEPER")) {
                    unsetenv("ARCADE_MINESWEEPER");
                    _currentGameIndex = 4;
                } else if (getenv("ARCADE_EXIT")) {
                    unsetenv("ARCADE_EXIT");
                    exitGame = true;
                } else {
                    _currentGameIndex = (_currentGameIndex + 1) % _gameLibs.size();
                }
                _currentGamePath = _gameLibs[_currentGameIndex];
                _game->shutdown();
                _game.reset();
                _game.reset(LibraryLoader::loadGame<IGame>(_currentGamePath));
                _game->init();
            }

            _display->refreshScreen();

            auto frameTime = std::chrono::duration_cast<std::chrono::milliseconds>(
                std::chrono::steady_clock::now() - frameStart).count();

            if (frameDelay > frameTime) {
                std::this_thread::sleep_for(std::chrono::milliseconds(frameDelay - frameTime));
            }

        } catch (...) {
            std::cerr << "[CoreManager] Exception occurred, breaking loop\n";
            break;
        }
    }
}
