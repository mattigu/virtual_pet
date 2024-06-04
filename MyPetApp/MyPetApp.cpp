// MyPetApp.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

#include <iostream>
#include <Game.h>
#include <SDL.h>
#include <SDL_ttf.h>

void clear_vector(std::vector<SDL_Rect*>& inv_rectangles)
{
    for (auto i : inv_rectangles)
    {
        delete i;
    }
    inv_rectangles.clear();
}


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
    std::string pet_images_dir = "../images/pet/";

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

//Pet stuff
    std::string pet_im_path = pet_images_dir + "pet.bmp";
    SDL_Surface * pet_im = SDL_LoadBMP(pet_im_path.c_str());

    //hopefully ignores white colour in parenthesis
    SDL_SetColorKey( pet_im, SDL_TRUE, SDL_MapRGB( pet_im->format, 0xFF, 0xFF, 0xFF ) );
    SDL_Texture * pet_texture = SDL_CreateTextureFromSurface(renderer, pet_im);
    SDL_FreeSurface(pet_im);

    SDL_Rect pet_rect = { SCREEN_WIDTH / 4, SCREEN_HEIGHT / 2, SCREEN_WIDTH / 3, SCREEN_HEIGHT / 2};


//Inventory drag and drop
    SDL_Rect * selectedRect = NULL;
    bool leftMouseButtonDown = false;
    bool inventory_open = false;
    SDL_Point mousePos;
    SDL_Point clickOffset;
    auto current_inv = game.get_current_room().inventory;
    std::vector<SDL_Rect*> inv_rectangles;
    SDL_bool item_pet_collision = SDL_FALSE;

    while (!quit)
    {
        SDL_Delay(2);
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
                    inventory_open = false;
                    clear_vector(inv_rectangles);
                    current_inv = game.get_current_room().inventory;

                    break;
                case SDLK_RIGHT:
                    game.next_room();
                    inventory_open = false;
                    clear_vector(inv_rectangles);
                    current_inv = game.get_current_room().inventory;
                    break;
                case SDLK_i:
                    if(inventory_open == false)
                    {
                        for(const auto i: current_inv)
                        {
                            SDL_Rect* inv_test;
                            inv_test = new SDL_Rect;
                            inv_test->x =100;
                            inv_test->y =100;
                            inv_test->w =100;
                            inv_test->h =100;
                            inv_rectangles.push_back(inv_test);
                        }

                    }
                    else
                    {
                        clear_vector(inv_rectangles);

                    }
                    inventory_open = !inventory_open;
                    break;
                }
            case SDL_MOUSEBUTTONUP: // when mouse button is up reset selected rectangle
                if (leftMouseButtonDown && event.button.button == SDL_BUTTON_LEFT)
                {

                    item_pet_collision = SDL_HasIntersection(selectedRect, &pet_rect);
                    if (item_pet_collision == SDL_TRUE)
                    {
                        game.pet.set_bored(10);//simple getter doesn't return reference
                        //once methods are ready call them, no point in doing anything more
                        //until inventory works
                    }


                    leftMouseButtonDown = false;
                    selectedRect = NULL;
                }
                break;


            case SDL_MOUSEBUTTONDOWN:
                if (!leftMouseButtonDown && event.button.button == SDL_BUTTON_LEFT)
                {
                    leftMouseButtonDown = true;

                    for (auto rect : inv_rectangles)
                    {
                        if (SDL_PointInRect(&mousePos, rect))
                        {
                            selectedRect = rect;
                            clickOffset.x = mousePos.x - rect->x;
                            clickOffset.y = mousePos.y - rect->y;

                            break;
                        }
                    }
                }
                break;
            case SDL_MOUSEMOTION:
                mousePos = { event.motion.x, event.motion.y };

                if (leftMouseButtonDown && selectedRect != NULL)
                {
                    selectedRect->x = mousePos.x - clickOffset.x;
                    selectedRect->y = mousePos.y - clickOffset.y;
                }

                break;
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

        // Draw pet
        SDL_RenderCopy(renderer, pet_texture, NULL, &pet_rect);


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

    // Draw money/level
        SDL_Color level_text_colour = { 0, 0, 0 };

        int texW2 = 0;
        int texH2 = 0;

        std::string level_text = "level: " + std::to_string(game.get_pet().get_level());
        SDL_Surface * level_text_surf = TTF_RenderText_Solid(font, level_text.c_str(), level_text_colour);
        SDL_Texture * level_text_texture = SDL_CreateTextureFromSurface(renderer, level_text_surf);
        SDL_QueryTexture(level_text_texture, NULL, NULL, &texW2, &texH2);
        SDL_Rect level = {SCREEN_WIDTH /6, SCREEN_HEIGHT * 15/16, texW2, texH2};

        std::string money_text = "money: " + std::to_string(game.get_pet().get_money());
        SDL_Surface * money_text_surf = TTF_RenderText_Solid(font, money_text.c_str(), level_text_colour);
        SDL_Texture * money_text_texture = SDL_CreateTextureFromSurface(renderer, money_text_surf);
        SDL_QueryTexture(level_text_texture, NULL, NULL, &texW2, &texH2);
        SDL_Rect money = {SCREEN_WIDTH * 1/32, SCREEN_HEIGHT * 15/16, texW2, texH2};

        //destroy
        SDL_FreeSurface(level_text_surf);
        SDL_FreeSurface(money_text_surf);

        SDL_RenderCopy(renderer, level_text_texture, NULL, &level);
        SDL_RenderCopy(renderer, money_text_texture, NULL, &money);

        SDL_DestroyTexture(level_text_texture);
        SDL_DestroyTexture(money_text_texture);

    //draw inventory
        if(inventory_open == true)
        {
            for (auto const& rect : inv_rectangles)
            {
                if (rect == selectedRect)
                    SDL_SetRenderDrawColor(renderer, 0, 0, 255, 255);
                else
                    SDL_SetRenderDrawColor(renderer, 0, 255, 0, 255);

                SDL_RenderFillRect(renderer, rect);

            }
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
// Destroy pet
    SDL_DestroyTexture(pet_texture);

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
