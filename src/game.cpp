#include "game.h"

#include <cstdlib>
#include <ctime>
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

    hoverButton = -1;

    vsComputer = false;

    gameState = Menu;
}

bool Game::init()
{

    srand((unsigned)time(NULL));

    if (!SDL_Init(SDL_INIT_VIDEO))
        return false;

    if (!TTF_Init())
    {
        return false;
    }

    font = TTF_OpenFont("public/font.ttf", 24);
    if (!font)
    {
        SDL_Log(
            "Font error: %s",
            SDL_GetError());

        return false;
    }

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

    return true;
}

void Game::handleEvents()
{
    SDL_Event event;

    while (SDL_PollEvent(&event))
    {
        if (gameState == Menu)
        {
            if (event.type == SDL_EVENT_MOUSE_MOTION)
            {
                int x = event.motion.x;
                int y = event.motion.y;

                hoverButton = -1;

                if (x >= 150 && x <= 450 &&
                    y >= 150 && y <= 230)
                {
                    hoverButton = 0;
                }

                if (x >= 150 && x <= 450 &&
                    y >= 270 && y <= 350)
                {
                    hoverButton = 1;
                }

                if (x >= 150 && x <= 450 &&
                    y >= 390 && y <= 470)
                {
                    hoverButton = 2;
                }
            }

            continue;
        }

        if (event.type == SDL_EVENT_QUIT)
        {
            running = false;
        }

        if (event.type == SDL_EVENT_MOUSE_BUTTON_DOWN)
        {
            if (winner != 0 || draw)
                continue;

            int x = event.button.x;
            int y = event.button.y;

            int row = y / 200;
            int col = x / 200;

            if (board[row][col] == 0)
            {
                if (vsComputer)
                {
                    board[row][col] = 1;

                    winner = checkWinner();

                    if (winner == 0)
                    {
                        draw = checkDraw();
                    }
                    if (winner == 0 && !draw)
                    {
                        computerMove();
                    }
                }
                else
                {
                    board[row][col] = currentPlayer;

                    winner = checkWinner();

                    if (winner == 0)
                    {
                        draw = checkDraw();

                        currentPlayer =
                            (currentPlayer == 1)
                                ? 2
                                : 1;
                    }
                }
            }
        }

        if (event.type == SDL_EVENT_KEY_DOWN)
        {
            if (event.key.key == SDLK_R)
            {
                resetGame();
            }

            if (event.key.key == SDLK_ESCAPE)
            {
                gameState = Menu;

                SDL_SetWindowTitle(
                    window,
                    "Tic Tac Toe");
            }
        }
    }
}

void Game::computerMove()
{
    int row;
    int col;

    do
    {
        row = rand() % 3;
        col = rand() % 3;
    } while (board[row][col] != 0);

    board[row][col] = 2;

    winner = checkWinner();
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

void drawText(
    SDL_Renderer *renderer,
    TTF_Font *font,
    const char *text,
    int x,
    int y)
{
    SDL_Color color =
        {
            0,
            0,
            0,
            255};

    SDL_Surface *surface =
        TTF_RenderText_Blended(
            font,
            text,
            0,
            color);

    SDL_Texture *texture =
        SDL_CreateTextureFromSurface(
            renderer,
            surface);

    SDL_FRect dst =
        {
            (float)x,
            (float)y,
            (float)surface->w,
            (float)surface->h};

    SDL_RenderTexture(
        renderer,
        texture,
        NULL,
        &dst);

    SDL_DestroyTexture(texture);

    SDL_DestroySurface(surface);
}

void Game::render()
{
    if (gameState == Menu)
    {
        renderMenu();
        return;
    }

    renderBoard();
}

void Game::renderMenu()
{
    SDL_SetRenderDrawColor(
        renderer,
        255,
        255,
        255,
        255);

    SDL_RenderClear(renderer);

    SDL_FRect pvp =
        {
            150,
            150,
            300,
            80};

    SDL_FRect pvc =
        {
            150,
            270,
            300,
            80};

    SDL_FRect exitBtn =
        {
            150,
            390,
            300,
            80};

    SDL_SetRenderDrawColor(
        renderer,
        0,
        0,
        0,
        255);

    drawText(
        renderer,
        font,
        "TIC TAC TOE",
        180,
        50);

    drawText(
        renderer,
        font,
        "Player vs Player",
        170,
        170);

    drawText(
        renderer,
        font,
        "Player vs Computer",
        160,
        290);

    drawText(
        renderer,
        font,
        "Exit",
        260,
        410);

    if (hoverButton == 0)
    {
        SDL_SetRenderDrawColor(
            renderer,
            100, 100, 255, 255);
    }
    else
    {
        SDL_SetRenderDrawColor(
            renderer,
            0, 0, 0, 255);
    }

    SDL_RenderRect(renderer, &pvp);
    SDL_RenderRect(renderer, &pvc);
    SDL_RenderRect(renderer, &exitBtn);

    SDL_RenderPresent(renderer);
}

void Game::renderBoard()
{
    SDL_SetRenderDrawColor(
        renderer,
        255,
        255,
        255,
        255);

    SDL_RenderClear(renderer);

    SDL_SetRenderDrawColor(
        renderer,
        0,
        0,
        0,
        255);

    SDL_RenderLine(renderer, 200, 0, 200, 600);
    SDL_RenderLine(renderer, 400, 0, 400, 600);

    SDL_RenderLine(renderer, 0, 200, 600, 200);
    SDL_RenderLine(renderer, 0, 400, 600, 400);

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

    SDL_RenderPresent(renderer);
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

bool Game::checkDraw()
{
    for (int row = 0; row < 3; row++)
    {
        for (int col = 0; col < 3; col++)
        {
            if (board[row][col] == 0)
            {
                return false;
            }
        }
    }

    return true;
}

void Game::resetGame()
{
    memset(board, 0, sizeof(board));

    currentPlayer = 1;

    draw = false;
    winner = 0;

    SDL_SetWindowTitle(
        window,
        "Tic Tac Toe");
}

void Game::clean()
{
    SDL_DestroyRenderer(renderer);

    SDL_DestroyWindow(window);

    TTF_CloseFont(font);

    TTF_Quit();

    SDL_Quit();
}

void Game::run()
{
    while (running)
    {
        handleEvents();

        if (gameState == Playing && winner == 0 && !draw)
        {
            if (vsComputer)
            {
                SDL_SetWindowTitle(
                    window,
                    "Player vs Computer - Your Turn");
            }
            else
            {
                if (currentPlayer == 1)
                {
                    SDL_SetWindowTitle(
                        window,
                        "Player vs Player - X's Turn");
                }
                else
                {
                    SDL_SetWindowTitle(
                        window,
                        "Player vs Player - O's Turn");
                }
            }
        }
        if (draw)
        {
            SDL_SetWindowTitle(
                window,
                "Draw! Press R");
        }

        if (winner == 1)
        {
            SDL_SetWindowTitle(
                window,
                "X Wins! Press R");
        }

        if (winner == 2)
        {
            SDL_SetWindowTitle(
                window,
                "O Wins! Press R");
        }

        update();

        render();
    }

    clean();
}