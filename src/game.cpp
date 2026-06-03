#include "Game.h"

#include <cstring>
#include <cmath>

Game::Game()
{
    window = nullptr;
    renderer = nullptr;

    running = true;

    memset(board, 0, sizeof(board));

    currentPlayer = 1;
    winner = 0;
}

bool Game::init()
{
    if (!SDL_Init(SDL_INIT_VIDEO))
        return false;

    window = SDL_CreateWindow(
        "Tic Tac Toe",
        600,
        600,
        0
    );

    if (!window)
        return false;

    renderer =
        SDL_CreateRenderer(window, NULL);

    if (!renderer)
        return false;

    return true;
}

void Game::handleEvents()
{
    SDL_Event event;

    while (SDL_PollEvent(&event))
    {
        if (event.type == SDL_EVENT_QUIT)
        {
            running = false;
        }

        if (event.type ==
            SDL_EVENT_MOUSE_BUTTON_DOWN)
        {
            if (winner != 0)
                continue;

            int x = event.button.x;
            int y = event.button.y;

            int row = y / 200;
            int col = x / 200;

            if (board[row][col] == 0)
            {
                board[row][col] =
                    currentPlayer;

                currentPlayer =
                    (currentPlayer == 1)
                        ? 2
                        : 1;

                winner = checkWinner();
            }
        }

        if (event.type ==
            SDL_EVENT_KEY_DOWN)
        {
            if (event.key.key ==
                SDLK_R)
            {
                resetGame();
            }
        }
    }
}

void Game::update()
{
}

void Game::drawX(int row, int col)
{
    int x = col * 200;
    int y = row * 200;

    SDL_RenderLine(
        renderer,
        x + 30,
        y + 30,
        x + 170,
        y + 170
    );

    SDL_RenderLine(
        renderer,
        x + 170,
        y + 30,
        x + 30,
        y + 170
    );
}

void Game::drawO(int row, int col)
{
    int centerX =
        col * 200 + 100;

    int centerY =
        row * 200 + 100;

    int radius = 60;

    for (int angle = 0;
         angle < 360;
         angle++)
    {
        double rad =
            angle * 3.14159265 / 180.0;

        int x =
            centerX +
            radius * cos(rad);

        int y =
            centerY +
            radius * sin(rad);

        SDL_RenderPoint(
            renderer,
            x,
            y
        );
    }
}

void Game::render()
{
    SDL_SetRenderDrawColor(
        renderer,
        255,
        255,
        255,
        255
    );

    SDL_RenderClear(renderer);

    SDL_SetRenderDrawColor(
        renderer,
        0,
        0,
        0,
        255
    );

    SDL_RenderLine(
        renderer,
        200,
        0,
        200,
        600
    );

    SDL_RenderLine(
        renderer,
        400,
        0,
        400,
        600
    );

    SDL_RenderLine(
        renderer,
        0,
        200,
        600,
        200
    );

    SDL_RenderLine(
        renderer,
        0,
        400,
        600,
        400
    );

    for(int row=0; row<3; row++)
    {
        for(int col=0; col<3; col++)
        {
            if(board[row][col] == 1)
                drawX(row,col);

            if(board[row][col] == 2)
                drawO(row,col);
        }
    }

    SDL_RenderPresent(renderer);
}

int Game::checkWinner()
{
    for(int i=0;i<3;i++)
    {
        if(board[i][0] &&
           board[i][0]==board[i][1] &&
           board[i][1]==board[i][2])
            return board[i][0];

        if(board[0][i] &&
           board[0][i]==board[1][i] &&
           board[1][i]==board[2][i])
            return board[0][i];
    }

    if(board[0][0] &&
       board[0][0]==board[1][1] &&
       board[1][1]==board[2][2])
        return board[0][0];

    if(board[0][2] &&
       board[0][2]==board[1][1] &&
       board[1][1]==board[2][0])
        return board[0][2];

    return 0;
}

void Game::resetGame()
{
    memset(board,0,sizeof(board));

    currentPlayer = 1;

    winner = 0;

    SDL_SetWindowTitle(
        window,
        "Tic Tac Toe"
    );
}

void Game::clean()
{
    SDL_DestroyRenderer(renderer);

    SDL_DestroyWindow(window);

    SDL_Quit();
}

void Game::run()
{
    while(running)
    {
        handleEvents();

        if(winner == 1)
        {
            SDL_SetWindowTitle(
                window,
                "X Wins! Press R"
            );
        }

        if(winner == 2)
        {
            SDL_SetWindowTitle(
                window,
                "O Wins! Press R"
            );
        }

        update();

        render();
    }

    clean();
}
