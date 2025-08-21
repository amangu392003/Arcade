#include "../include/SdlDisplay.hpp"
#include <SDL2/SDL.h>
#include <SDL2/SDL_ttf.h>
#include <iostream>

SdlDisplay::SdlDisplay() : window(nullptr), renderer(nullptr), font(nullptr) {}

SdlDisplay::~SdlDisplay() {
    if (font) {
        TTF_CloseFont(font);
    }
}

static constexpr int TILE_SIZE = 20;
static constexpr int WINDOW_WIDTH = 1600;
static constexpr int WINDOW_HEIGHT = 800;

void SdlDisplay::initialize() {
    if (SDL_Init(SDL_INIT_VIDEO) != 0) {
        std::cerr << "Error initializing SDL2: " << SDL_GetError() << std::endl;
        exit(1);
    }

    if (TTF_Init() != 0) {
        std::cerr << "Error initializing SDL_ttf: " << TTF_GetError() << std::endl;
        SDL_Quit();
        exit(1);
    }

    window = SDL_CreateWindow("Arcade Game", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, WINDOW_WIDTH, WINDOW_HEIGHT, SDL_WINDOW_SHOWN);
    if (!window) {
        std::cerr << "Error creating SDL2 window: " << SDL_GetError() << std::endl;
        exit(1);
    }

    renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);
    if (!renderer) {
        std::cerr << "Error creating SDL2 renderer: " << SDL_GetError() << std::endl;
        exit(1);
    }

    font = TTF_OpenFont("assets/DejaVuSans.ttf", 24);
    if (!font) {
        std::cerr << "[SDL] Failed to load font from assets/DejaVuSans.ttf: " << TTF_GetError() << std::endl;
    }

    SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
}

void SdlDisplay::close() {
    if (font) {
        TTF_CloseFont(font);
        font = nullptr;
    }
    TTF_Quit();
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
}

void SdlDisplay::clearScreen() {
    SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
    SDL_RenderClear(renderer);
}

void SdlDisplay::refreshScreen() {
    SDL_RenderPresent(renderer);
}

void SdlDisplay::renderText(const std::string& text, int x, int y, SDL_Color color) {
    if (!font) return;

    SDL_Surface* textSurface = TTF_RenderText_Solid(font, text.c_str(), color);
    if (textSurface) {
        SDL_Texture* textTexture = SDL_CreateTextureFromSurface(renderer, textSurface);
        if (textTexture) {
            SDL_Rect destRect = {x, y, textSurface->w, textSurface->h};
            SDL_RenderCopy(renderer, textTexture, NULL, &destRect);
            SDL_DestroyTexture(textTexture);
        }
        SDL_FreeSurface(textSurface);
    }
}

int SdlDisplay::calculateScore(const std::vector<IGame::GameObject>& gameObjects) {
    int score = 0;
    for (const auto& obj : gameObjects) {
        if (obj.symbol == 'O') {
            score++;
        }
    }
    return score > 0 ? score - 1 : 0;
}

void SdlDisplay::displayGameObjects(const std::vector<IGame::GameObject>& gameObjects) {
    SDL_SetRenderDrawColor(renderer, 0, 0, 255, 255);
    SDL_Rect topBorder = {0, 0, WINDOW_WIDTH, TILE_SIZE};
    SDL_Rect bottomBorder = {0, WINDOW_HEIGHT - TILE_SIZE, WINDOW_WIDTH, TILE_SIZE};
    SDL_Rect leftBorder = {0, 0, TILE_SIZE, WINDOW_HEIGHT};
    SDL_Rect rightBorder = {WINDOW_WIDTH - TILE_SIZE, 0, TILE_SIZE, WINDOW_HEIGHT};

    SDL_RenderFillRect(renderer, &topBorder);
    SDL_RenderFillRect(renderer, &bottomBorder);
    SDL_RenderFillRect(renderer, &leftBorder);
    SDL_RenderFillRect(renderer, &rightBorder);

    int score = calculateScore(gameObjects);
    SDL_Color textColor = {255, 255, 255, 255};
    std::string scoreText = "SCORE: " + std::to_string(score);
    int textX = (WINDOW_WIDTH / 2) - (scoreText.length() * 10 / 2);
    renderText(scoreText, textX, TILE_SIZE + 5, textColor);

    std::string controlsText = "WASD: Move | Q: Quit | 2: Switch Display | 3: Switch Game";
    int controlsX = (WINDOW_WIDTH / 2) - (controlsText.length() * 10 / 2);
    renderText(controlsText, controlsX, WINDOW_HEIGHT - 30, textColor);

    for (const auto& obj : gameObjects) {
        if (obj.symbol == 'O') {
            SDL_SetRenderDrawColor(renderer, 0, 255, 0, 255);
            SDL_Rect rect = {
                obj.x * TILE_SIZE,
                obj.y * TILE_SIZE,
                TILE_SIZE,
                TILE_SIZE
            };
            SDL_RenderFillRect(renderer, &rect);
        } else if (obj.symbol == '|') {
            SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
            SDL_Rect rect = {
                obj.x * TILE_SIZE,
                obj.y * TILE_SIZE,
                TILE_SIZE * 2,
                TILE_SIZE * 6 
            };
            SDL_RenderFillRect(renderer, &rect);
        } else {
            SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
            SDL_Rect rect = {
                obj.x * TILE_SIZE,
                obj.y * TILE_SIZE,
                TILE_SIZE,
                TILE_SIZE
            };
            SDL_RenderFillRect(renderer, &rect);
        }
    }
}

void SdlDisplay::initializeLibrary(const std::string& libraryType) {
    (void)libraryType;
}

std::vector<Event> SdlDisplay::pollEvents() {
    std::vector<Event> events;
    SDL_Event sdlEvent;

    while (SDL_PollEvent(&sdlEvent)) {
        if (sdlEvent.type == SDL_KEYDOWN) {
            events.push_back({EventType::KEY_PRESS, sdlEvent.key.keysym.sym, 0, 0, false});
        } else if (sdlEvent.type == SDL_MOUSEBUTTONDOWN) {
            events.push_back({EventType::MOUSE_CLICK, 0, sdlEvent.button.x / TILE_SIZE, sdlEvent.button.y / TILE_SIZE, false});
        } else if (sdlEvent.type == SDL_QUIT) {
            events.push_back({EventType::KEY_PRESS, 'q', 0, 0, true});
        }
    }

    return events;
}

extern "C" IDisplay* createDisplay() {
    return new SdlDisplay();
}

extern "C" void destroyDisplay(IDisplay* display) {
    delete display;
}
