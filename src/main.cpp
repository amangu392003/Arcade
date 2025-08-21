/*
** EPITECH PROJECT, 2025
** B-OOP-400-BAR-4-1-arcade-lodovico.gelatti-mach
** File description:
** main.cpp
*/

#include <iostream>
#include <string>
#include "core/include/CoreManager.hpp"

int main(int argc, char** argv)
{
    try {
        if (argc != 2) {
            throw std::runtime_error("Usage: " + std::string(argv[0]) + " <graphics_library_path>");
        }

        std::string path = argv[1];

        if (path.find("arcade_") == std::string::npos ||
            (path.find("ncurses.so") == std::string::npos &&
             path.find("sdl2.so") == std::string::npos)) {
            throw std::runtime_error("Error: Must specify a valid display library");
        }

        CoreManager core(path);
        core.run();
    } catch (const std::exception& e) {
        std::cerr << "[MAIN] " << e.what() << std::endl;
        return 84;
    }

    return 0;
}
