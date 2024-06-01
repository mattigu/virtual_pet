// MyPetApp.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

#include <iostream>
#include <Game.h>
#include <SDL.h>

int main()
{
    std::cout << "Hello World!\n";

    // choosing savefiles will look like this
    unsigned int idx = 0;
    std::vector<std::string> save_files(Game::save_files());
    for(const auto i: save_files)
    {
        std::cout << idx << ". " << i << std::endl;
        ++idx;
    }

    //pass chosen element from save_files vector directly into Game constructor"

    Game game("save0");



    //SDL2 ONLY BELOW
    int test = 0;


    bool quit = false;
    SDL_Event event;

    SDL_Init(SDL_INIT_VIDEO);


    int SCREEN_WIDTH = 800;
    int SCREEN_HEIGHT = 800;
    SDL_Window * window = SDL_CreateWindow("My SDL Empty Window",
        SDL_WINDOWPOS_UNDEFINED, SDL_WINDOWPOS_UNDEFINED, SCREEN_WIDTH, SCREEN_HEIGHT, 0);

    SDL_Renderer * renderer = SDL_CreateRenderer(window, -1, 0);
    SDL_Texture* texture = SDL_CreateTexture(renderer, SDL_PIXELFORMAT_RGBA8888, SDL_TEXTUREACCESS_TARGET, SCREEN_WIDTH, SCREEN_HEIGHT);

    while (!quit)
    {
        SDL_Delay(20);
        SDL_PollEvent(&event);

        switch (event.type)
        {
            case SDL_QUIT:
                quit = true;
                break;
            case SDL_KEYDOWN:
                switch (event.key.keysym.sym)
                {
                case SDLK_LEFT:
                    test++;
                case SDLK_DOWN:
                    test++;
                }
        }

        //swapping to texture
        SDL_SetRenderTarget(renderer, texture);
        SDL_RenderClear(renderer);




    // DO THINGS HERE TO TEXTURE

        // Draw status bars

        //empty boxes
        SDL_SetRenderDrawColor( renderer, 0x00, 0xFF, 0x00, 0xFF );
        for (int i=0; i<4;++i)
        {
            SDL_Rect outlineRect = { (1+i*4) * SCREEN_WIDTH / 16, SCREEN_HEIGHT / 16, SCREEN_WIDTH * 1/8, SCREEN_HEIGHT * 1/32 };
            SDL_RenderDrawRect( renderer, &outlineRect );
        }


        std::vector<int> pet_status{game.get_pet().get_status()};

        SDL_SetRenderDrawColor( renderer, 0xFF, 0x00, 0x00, 0xFF );
        for (int i=0; i<4;++i)
        {
            SDL_Rect fill = { (1+i*4) * SCREEN_WIDTH / 16, SCREEN_HEIGHT / 16,  (pet_status.at(i)/100) * SCREEN_WIDTH * 1/8, SCREEN_HEIGHT * 1/32 };
            SDL_RenderFillRect( renderer, &fill );
        }

        // do text next




    // DO THINGS ABOVE




        //swapping to render and clearing it
        SDL_SetRenderTarget(renderer, NULL);
        SDL_SetRenderDrawColor( renderer, 0xFF, 0xFF, 0xFF, 0xFF );
        SDL_RenderClear(renderer);

        //writing the changes from texture to renderer
        SDL_RenderCopy(renderer, texture, NULL, NULL);
        SDL_RenderPresent( renderer );


    }
    SDL_DestroyTexture(texture);
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);

    SDL_Quit();

    return 0;
}

// Run program: Ctrl + F5 or Debug > Start Without Debugging menu
// Debug program: F5 or Debug > Start Debugging menu

// Tips for Getting Started:
//   1. Use the Solution Explorer window to add/manage files
//   2. Use the Team Explorer window to connect to source control
//   3. Use the Output window to see build output and other messages
//   4. Use the Error List window to view errors
//   5. Go to Project > Add New Item to create new code files, or Project > Add Existing Item to add existing code files to the project
//   6. In the future, to open this project again, go to File > Open > Project and select the .sln file
