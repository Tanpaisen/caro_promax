#include <SDL3/SDL.h>
#include <iostream>

int main(int argc, char* argv[])
{
    if (!SDL_Init(SDL_INIT_VIDEO))
    {
        std::cout << "SDL Init Failed\n";
        return 1;
    }

    SDL_Window* window = SDL_CreateWindow(
        "Tic Tac Toe",
        600,
        600,
        0
    );

    if (!window)
    {
        std::cout << "Window Failed\n";
        return 1;
    }

    SDL_Renderer* renderer =
        SDL_CreateRenderer(window, NULL);

    bool running = true;

    while (running)
    {
        SDL_Event event;

        while (SDL_PollEvent(&event))
        {
            if (event.type == SDL_EVENT_QUIT)
            {
                running = false;
            }
        }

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

        SDL_RenderLine(renderer, 200, 0, 200, 600);
        SDL_RenderLine(renderer, 400, 0, 400, 600);

        SDL_RenderLine(renderer, 0, 200, 600, 200);
        SDL_RenderLine(renderer, 0, 400, 600, 400);

        SDL_RenderPresent(renderer);
    }

    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);

    SDL_Quit();

    return 0;
}