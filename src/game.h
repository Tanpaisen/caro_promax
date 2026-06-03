#pragma once

#include <SDL3/SDL.h>
#include <SDL3_ttf/SDL_ttf.h>

class Game
{
public:
    Game();

    enum GameState
    {
        Menu,
        Playing,
        Exit
    };

    bool init();

    void run();

    void handleEvents();

    void update();

    void render();

    void resetGame();

    int checkWinner();

    bool checkDraw();

    void drawX(int row, int col);

    void drawO(int row, int col);

    void clean();

    bool vsComputer;

    int hoverButton;

    void computerMove();

    void renderMenu();

    void renderBoard();
    
private:
    SDL_Window* window;
    SDL_Renderer* renderer;
    TTF_Font* font;

    bool running;

    int board[3][3];

    int currentPlayer;
    int winner;
    bool draw;

    GameState gameState;


};