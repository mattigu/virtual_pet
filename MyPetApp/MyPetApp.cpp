// MyPetApp.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

#include <iostream>
#include <Game.h>
#include <SDL.h>
#include <SDL_ttf.h>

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


    //CONST MIGHT MOVE TO CLASS
    std::string room_images_dir = "../images/rooms/";

    //SDL2 ONLY BELOW
    int test = 0;
    std::vector<std::string> status_names{"hunger","bored","energy","clean"};

    bool quit = false;
    SDL_Event event;


    int TEXT_SIZE1 = 25;

    SDL_Init(SDL_INIT_VIDEO);
    TTF_Init();


    int SCREEN_WIDTH = 800;
    int SCREEN_HEIGHT = 800;
    SDL_Window * window = SDL_CreateWindow("My SDL Empty Window",
        SDL_WINDOWPOS_UNDEFINED, SDL_WINDOWPOS_UNDEFINED, SCREEN_WIDTH, SCREEN_HEIGHT, 0);

    SDL_Renderer * renderer = SDL_CreateRenderer(window, -1, 0);
    SDL_Texture* texture = SDL_CreateTexture(renderer, SDL_PIXELFORMAT_RGBA8888, SDL_TEXTUREACCESS_TARGET, SCREEN_WIDTH, SCREEN_HEIGHT);


    //font stuff

    TTF_Font * font = TTF_OpenFont("../fonts/comic_sans.ttf", 25);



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
                    game.prev_room();
                    break;
                case SDLK_RIGHT:
                    game.next_room();
                    break;
                }
        }

        //swapping to texture
        SDL_SetRenderTarget(renderer, texture);
        SDL_RenderClear(renderer);


    // DO THINGS HERE TO TEXTURE

        // Draw room background

        // very inefficient change once it works
        //needs a data struct that changes already preloaded textures like rooms
        std::string room_im_path = room_images_dir+game.get_current_room().name+".bmp";
        SDL_Surface * room_im = SDL_LoadBMP(room_im_path.c_str());
        SDL_Texture * room_texture = SDL_CreateTextureFromSurface(renderer, room_im);
        SDL_FreeSurface(room_im);

        SDL_Rect room_rect = { 0, 0, SCREEN_WIDTH, SCREEN_HEIGHT};
        SDL_RenderCopy(renderer, room_texture, NULL, &room_rect);
        SDL_DestroyTexture(room_texture);



        // Draw status bars
        std::vector<int> pet_status{game.get_pet().get_status()};

        for (int i=0; i<4;++i) // 4 boxes
        {
            //render empty recangle B5E61D
            SDL_SetRenderDrawColor( renderer, 0xB5, 0xE6, 0x1D, 0xFF );
            SDL_Rect outlineRect = { (1+i*4) * SCREEN_WIDTH / 16, SCREEN_HEIGHT / 16, SCREEN_WIDTH * 1/8, SCREEN_HEIGHT * 1/32 };
            SDL_RenderDrawRect( renderer, &outlineRect );

            //render text above rectangle
            SDL_Color color = { 0, 0, 0 };
            SDL_Surface * font_surface = TTF_RenderText_Solid(font, status_names.at(i).c_str(), color);

            SDL_Texture * font_texture = SDL_CreateTextureFromSurface(renderer, font_surface);
            SDL_FreeSurface(font_surface);

            int texW = 0;
            int texH = 0;
            SDL_QueryTexture(font_texture, NULL, NULL, &texW, &texH);

            SDL_Rect text_rect = { (1+i*4) * SCREEN_WIDTH / 16, SCREEN_HEIGHT / 64, texW, texH};
            SDL_RenderCopy(renderer, font_texture, NULL, &text_rect);
            SDL_DestroyTexture(font_texture);

            //fill rectangle to show status
            SDL_SetRenderDrawColor( renderer, 0xFF, 0xAE, 0xC9, 0xFF );
            SDL_Rect fill = { (1+i*4) * SCREEN_WIDTH / 16, SCREEN_HEIGHT / 16,  (pet_status.at(i)) * SCREEN_WIDTH * 1/800, SCREEN_HEIGHT * 1/32 };
            SDL_RenderFillRect( renderer, &fill );
        }


    // DO THINGS ABOVE

        //swapping to render and clearing it
        SDL_SetRenderTarget(renderer, NULL);
        SDL_SetRenderDrawColor( renderer, 0xFF, 0xFF, 0xFF, 0xFF );
        SDL_RenderClear(renderer);

        //writing the changes from texture to renderer
        SDL_RenderCopy(renderer, texture, NULL, NULL);
        SDL_RenderPresent( renderer );


        // Game updates
        game.update_status();


    }

    SDL_DestroyTexture(texture);
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    TTF_CloseFont(font);


    TTF_Quit();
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
