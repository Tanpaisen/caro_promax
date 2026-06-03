#pragma once

#include <SDL3/SDL.h>

class Game
{
private:
    SDL_Window* window;
    SDL_Renderer* renderer;

    bool running;

    int board[3][3];

    int currentPlayer;
    int winner;

public:
    Game();

    bool init();

    void run();

    void handleEvents();

    void update();

    void render();

    void resetGame();

    int checkWinner();

    void drawX(int row, int col);

    void drawO(int row, int col);

    void clean();
};