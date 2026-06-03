#include "Game.h"

#include <cstring>
#include <cmath>
#include <cstdlib>
#include <ctime>

void Game::drawText(
    const char* text,
    int x,
    int y
)
{
    SDL_Color color =
    {
        0,
        0,
        0,
        255
    };

    SDL_Surface* surface =
        TTF_RenderText_Blended(
            font,
            text,
            strlen(text),
            color
        );

    if(!surface)
        return;

    SDL_Texture* texture =
        SDL_CreateTextureFromSurface(
            renderer,
            surface
        );

    SDL_FRect dst =
    {
        (float)x,
        (float)y,
        (float)surface->w,
        (float)surface->h
    };

    SDL_RenderTexture(
        renderer,
        texture,
        nullptr,
        &dst
    );

    SDL_DestroyTexture(texture);
    SDL_DestroySurface(surface);
}

bool Game::init()
{
    if (!SDL_Init(SDL_INIT_VIDEO))
        return false;

    window = SDL_CreateWindow(
        "Tic Tac Toe",
        600,
        600,
        0);

    if (!window)
        return false;

    renderer =
        SDL_CreateRenderer(window, NULL);

    if (!renderer)
        return false;

    if (!TTF_Init())
        return false;

    font = TTF_OpenFont(
        "assets/font.ttf",
        32);

    if (!font)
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

        if (event.type == SDL_EVENT_KEY_DOWN)
        {
            if (event.key.key == SDLK_R)
            {
                resetGame();
                state = Menu;
            }
        }

        if (event.type != SDL_EVENT_MOUSE_BUTTON_DOWN)
            continue;

        int x = event.button.x;
        int y = event.button.y;

        if (state == Menu)
        {
            if (x >= 150 && x <= 450 &&
                y >= 180 && y <= 260)
            {
                vsComputer = false;

                resetGame();

                state = Playing;
            }

            if (x >= 150 && x <= 450 &&
                y >= 320 && y <= 400)
            {
                vsComputer = true;

                resetGame();

                state = Playing;
            }

            if (x >= 150 && x <= 450 &&
                y >= 460 && y <= 540)
            {
                state = Exit;
                running = false;
            }

            continue;
        }

        if (state != Playing)
            continue;

        if (winner != 0)
            continue;

        int row = y / 200;
        int col = x / 200;

        if (row < 0 || row > 2 ||
            col < 0 || col > 2)
            continue;

        if (board[row][col] != 0)
            continue;

        board[row][col] = currentPlayer;

        winner = checkWinner();

        if (winner != 0)
        {
            state = GameOver;
            continue;
        }

        if (isDraw())
        {
            state = GameOver;
            continue;
        }

        if (vsComputer)
        {
            currentPlayer = 2;

            computerMove();

            winner = checkWinner();

            if (winner != 0 ||
                isDraw())
            {
                state = GameOver;
            }
        }
        else
        {
            currentPlayer =
                (currentPlayer == 1)
                    ? 2
                    : 1;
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
        y + 170);

    SDL_RenderLine(
        renderer,
        x + 170,
        y + 30,
        x + 30,
        y + 170);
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
            y);
    }
}

void Game::render()
{
    SDL_SetRenderDrawColor(
        renderer,
        255,
        255,
        255,
        255);

    SDL_RenderClear(renderer);

    switch (state)
    {
    case Menu:
        renderMenu();
        break;

    case Playing:
    case GameOver:
        renderBoard();
        break;

    default:
        break;
    }

    SDL_RenderPresent(renderer);
}

void Game::renderMenu()
{
    SDL_SetRenderDrawColor(
        renderer,
        0,
        0,
        0,
        255);

    SDL_FRect pvp =
        {
            150,
            180,
            300,
            80};

    SDL_FRect pve =
        {
            150,
            320,
            300,
            80};

    SDL_FRect exitButton =
        {
            150,
            460,
            300,
            80};

    drawText(
        "Player vs Player",
        170,
        205);

    drawText(
        "Player vs Computer",
        145,
        345);

    drawText(
        "Exit",
        260,
        485);

    SDL_RenderRect(
        renderer,
        &exitButton);

    SDL_RenderRect(
        renderer,
        &pvp);

    SDL_RenderRect(
        renderer,
        &pve);
}

void Game::renderBoard()
{
    SDL_SetRenderDrawColor(
        renderer,
        0,
        0,
        0,
        255);

    SDL_RenderLine(
        renderer,
        200,
        0,
        200,
        600);

    SDL_RenderLine(
        renderer,
        400,
        0,
        400,
        600);

    SDL_RenderLine(
        renderer,
        0,
        200,
        600,
        200);

    SDL_RenderLine(
        renderer,
        0,
        400,
        600,
        400);

    for (int row = 0; row < 3; row++)
    {
        for (int col = 0; col < 3; col++)
        {
            if (board[row][col] == 1)
                drawX(row, col);

            if (board[row][col] == 2)
                drawO(row, col);
        }
    }
}

void Game::computerMove()
{
    int empty[9][2];
    int count = 0;

    for (int row = 0; row < 3; row++)
    {
        for (int col = 0; col < 3; col++)
        {
            if (board[row][col] == 0)
            {
                empty[count][0] = row;
                empty[count][1] = col;
                count++;
            }
        }
    }

    if (count == 0)
        return;

    int choice = rand() % count;

    int row = empty[choice][0];
    int col = empty[choice][1];

    board[row][col] = 2;

    currentPlayer = 1;
}

int Game::checkWinner()
{
    for (int i = 0; i < 3; i++)
    {
        if (board[i][0] &&
            board[i][0] == board[i][1] &&
            board[i][1] == board[i][2])
            return board[i][0];

        if (board[0][i] &&
            board[0][i] == board[1][i] &&
            board[1][i] == board[2][i])
            return board[0][i];
    }

    if (board[0][0] &&
        board[0][0] == board[1][1] &&
        board[1][1] == board[2][2])
        return board[0][0];

    if (board[0][2] &&
        board[0][2] == board[1][1] &&
        board[1][1] == board[2][0])
        return board[0][2];

    return 0;
}

bool Game::isDraw()
{
    for (int row = 0; row < 3; row++)
    {
        for (int col = 0; col < 3; col++)
        {
            if (board[row][col] == 0)
                return false;
        }
    }

    return winner == 0;
}

void Game::resetGame()
{
    memset(board, 0, sizeof(board));

    currentPlayer = 1;

    winner = 0;
}

void Game::clean()
{
    if(font)
    {
        TTF_CloseFont(font);
    }

    TTF_Quit();

    SDL_DestroyRenderer(renderer);

    SDL_DestroyWindow(window);

    SDL_Quit();
}

void Game::run()
{
    while (running)
    {
        handleEvents();

        update();

        render();
    }

    clean();
}