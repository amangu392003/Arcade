/*
** EPITECH PROJECT, 2025
** B-OOP-400-BAR-4-1-arcade-lodovico.gelatti-mach
** File description:
** LibraryLoader.hpp
*/

#ifndef LIBRARYLOADER_HPP
#define LIBRARYLOADER_HPP

#include <string>
#include <vector>

class LibraryLoader {
public:
    template<typename T>
    static T* loadGame(const std::string& path);

    template<typename T>
    static T* loadDisplay(const std::string& path);

    static void unloadAll();

private:
    static std::vector<void*> loadedHandles;
};

#endif
