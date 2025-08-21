/*
** EPITECH PROJECT, 2025
** B-OOP-400-BAR-4-1-arcade-lodovico.gelatti-mach
** File description:
** LibraryLoader.cpp
*/

#include "../include/LibraryLoader.hpp"
#include "../../../include/IGame.hpp"
#include "../../../include/IDisplay.hpp"
#include <dlfcn.h>
#include <stdexcept>
#include <iostream>

std::vector<void*> LibraryLoader::loadedHandles;

template<typename T>
T* LibraryLoader::loadGame(const std::string& path) {
    void* handle = dlopen(path.c_str(), RTLD_LAZY);
    if (!handle)
        throw std::runtime_error("Error loading game library: " + std::string(dlerror()));

    auto createFunc = reinterpret_cast<T*(*)()>(dlsym(handle, "createGame"));
    if (!createFunc)
        throw std::runtime_error("createGame function not found in: " + path);

    loadedHandles.push_back(handle);
    return createFunc();
}

template<typename T>
T* LibraryLoader::loadDisplay(const std::string& path) {
    void* handle = dlopen(path.c_str(), RTLD_LAZY);
    if (!handle)
        throw std::runtime_error("Error loading display library: " + std::string(dlerror()));

    auto createFunc = reinterpret_cast<T*(*)()>(dlsym(handle, "createDisplay"));
    if (!createFunc)
        throw std::runtime_error("createDisplay function not found in: " + path);

    loadedHandles.push_back(handle);
    return createFunc();
}

void LibraryLoader::unloadAll() {
    for (void* handle : loadedHandles) {
        dlclose(handle);
    }
    loadedHandles.clear();
}

template IGame* LibraryLoader::loadGame<IGame>(const std::string& path);
template IDisplay* LibraryLoader::loadDisplay<IDisplay>(const std::string& path);
