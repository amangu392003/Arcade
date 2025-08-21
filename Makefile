##
## EPITECH PROJECT, 2025
## B-OOP-400-BAR-4-1-arcade-lodovico.gelatti-mach
## File description:
## Makefile
##

CXX = g++
CXXFLAGS = -std=c++20 -Wall -Wextra -Werror -fPIC -fno-gnu-unique -Iinclude -I../include

NAME = arcade
CORE_SRC = src/main.cpp src/core/src/CoreManager.cpp src/core/src/LibraryLoader.cpp
CORE_OBJ = $(CORE_SRC:.cpp=.o)

GAMES_SRC = src/games/src/SnakeGame.cpp src/games/src/PongGame.cpp src/games/src/MenuGame.cpp src/games/src/PacmanGame.cpp
GAMES_OBJ = $(GAMES_SRC:.cpp=.o)
GAME_LIBS = lib/arcade_snake.so lib/arcade_pong.so lib/arcade_menu.so lib/arcade_pacman.so

DISPLAYS_SRC = src/displays/src/NcursesDisplay.cpp src/displays/src/SdlDisplay.cpp
DISPLAYS_OBJ = $(DISPLAYS_SRC:.cpp=.o)
DISPLAY_LIBS = lib/arcade_ncurses.so lib/arcade_sdl2.so

all: create_dirs $(NAME) $(GAME_LIBS) $(DISPLAY_LIBS)

create_dirs:
	mkdir -p lib

$(NAME): $(CORE_OBJ)
	$(CXX) -o $@ $^ -ldl

lib/arcade_menu.so: src/games/src/MenuGame.o
	$(CXX) -shared -o $@ $^

lib/arcade_snake.so: src/games/src/SnakeGame.o
	$(CXX) -shared -o $@ $^

lib/arcade_pong.so: src/games/src/PongGame.o
	$(CXX) -shared -o $@ $^

lib/arcade_pacman.so: src/games/src/PacmanGame.o
	$(CXX) -shared -o $@ $^

lib/arcade_ncurses.so: src/displays/src/NcursesDisplay.o
	$(CXX) -shared -o $@ $^ -lncurses

lib/arcade_sfml.so: src/displays/src/SfmlDisplay.o
	$(CXX) -shared -o $@ $^ -lsfml-graphics -lsfml-window -lsfml-system

lib/arcade_sdl2.so: src/displays/src/SdlDisplay.o
	$(CXX) -shared -o $@ $^ -lSDL2 -lSDL2main -lSDL2_ttf

src/%.o: src/%.cpp
	$(CXX) $(CXXFLAGS) -c -o $@ $<

clean:
	rm -f $(CORE_OBJ) $(GAMES_OBJ) $(DISPLAYS_OBJ)

fclean: clean
	rm -f $(NAME)
	rm -f lib/*.so

re: fclean all

.PHONY: all clean fclean re core games graphicals create_dirs
