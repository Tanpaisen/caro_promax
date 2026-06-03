#pragma once

#include <SDL3/SDL.h>
#include <SDL3_ttf/SDL_ttf.h>

class Game
{
public:
    enum GameState
    {
        Menu,
        Playing,
        GameOver,
        Exit
    };

private:
    SDL_Window *window;
    SDL_Renderer *renderer;

    bool running;

    int board[3][3];

    int currentPlayer;
    int winner;

    GameState state;

    bool vsComputer;

    TTF_Font* font;

public:
    Game();

    bool init();

    void run();

    bool isDraw();

    void handleEvents();

    void update();

    void render();

    void renderMenu();

    void renderBoard();

    void resetGame();

    int checkWinner();

    void drawX(int row, int col);

    void drawO(int row, int col);

    void drawText(const char* text, int x, int y);

    void computerMove();

    void clean();
};