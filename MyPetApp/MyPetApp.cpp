// MyPetApp.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

#include <iostream>
#include <SDL.h>
#include <SDL_ttf.h>
#include "Game.h"
#include "SDL_Game.h"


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


//SDL2 ONLY BELOW

    Game game("save0");


    SDL_Init(SDL_INIT_VIDEO);
    TTF_Init();
    SDL_Game sdl(game);

//Font
    TTF_Font * font = TTF_OpenFont("../fonts/comic_sans.ttf", sdl.TEXT_SIZE);


    SDL_Event event;
    bool quit = false;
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
                    sdl.prev_room();
                    break;
                case SDLK_RIGHT:
                    sdl.next_room();
                    break;
                case SDLK_i:
                    if(sdl.inv_open == false)
                    {
                        sdl.open_inv();
                    }
                    else
                    {
                        sdl.close_inv();
                    }
                    break;
                }
            case SDL_MOUSEBUTTONUP: // when mouse button is up reset selected rectangle
                if (sdl.leftMouseButtonDown && event.button.button == SDL_BUTTON_LEFT)
                {

                    sdl.item_pet_collision = SDL_HasIntersection(sdl.selectedRect, &sdl.pet_rect);
                    if (sdl.item_pet_collision == SDL_TRUE)
                    {
                        game.pet.set_clean(10);//simple getter doesn't return reference
                        //once methods are ready call them, no point in doing anything more
                        //until inventory works

                        //have to make structure which matches square to item
                        //game.use_item()
                    }

                    sdl.leftMouseButtonDown = false;
                    sdl.selectedRect = NULL;
                }
                break;


            case SDL_MOUSEBUTTONDOWN:
                if (!sdl.leftMouseButtonDown && event.button.button == SDL_BUTTON_LEFT)
                {
                    sdl.leftMouseButtonDown = true;

                    for (auto rect : sdl.inv_rectangles)
                    {
                        if (SDL_PointInRect(&sdl.mousePos, rect))
                        {
                            sdl.selectedRect = rect;
                            sdl.clickOffset.x = sdl.mousePos.x - rect->x;
                            sdl.clickOffset.y = sdl.mousePos.y - rect->y;

                            break;
                        }
                    }
                }
                break;
            case SDL_MOUSEMOTION:
                sdl.mousePos = { event.motion.x, event.motion.y };

                if (sdl.leftMouseButtonDown && sdl.selectedRect != NULL)
                {
                    sdl.selectedRect->x = sdl.mousePos.x - sdl.clickOffset.x;
                    sdl.selectedRect->y = sdl.mousePos.y - sdl.clickOffset.y;
                }

                break;
        }

        //swapping to sdl.texture
        SDL_SetRenderTarget(sdl.renderer, sdl.texture);
        SDL_RenderClear(sdl.renderer);


// DO THINGS HERE TO sdl.texture

        // Draw room background

        // very inefficient change once it works
        //needs a data struct that changes already preloaded textures like rooms
        std::string room_im_path = sdl.room_images_dir + game.get_current_room().name+".bmp";
        SDL_Surface * room_im = SDL_LoadBMP(room_im_path.c_str());
        SDL_Texture * room_texture = SDL_CreateTextureFromSurface(sdl.renderer, room_im);
        SDL_FreeSurface(room_im);

        SDL_Rect room_rect = { 0, 0, sdl.SCREEN_WIDTH, sdl.SCREEN_HEIGHT};
        SDL_RenderCopy(sdl.renderer, room_texture, NULL, &room_rect);
        SDL_DestroyTexture(room_texture);

        // Draw pet
        SDL_RenderCopy(sdl.renderer, sdl.pet_texture, NULL, &sdl.pet_rect);


        // Draw status bars
        std::vector<int> pet_status{game.get_pet().get_status()};


        for (int i=0; i<4;++i) // 4 boxes
        {
            //render empty recangle B5E61D
            SDL_SetRenderDrawColor( sdl.renderer, 0xB5, 0xE6, 0x1D, 0xFF );
            SDL_Rect outlineRect = { (1+i*4) * sdl.SCREEN_WIDTH / 16, sdl.SCREEN_HEIGHT / 16, sdl.SCREEN_WIDTH * 1/8, sdl.SCREEN_HEIGHT * 1/32 };
            SDL_RenderDrawRect( sdl.renderer, &outlineRect );

            //render text above rectangle
            SDL_Color color = { 0, 0, 0 };
            SDL_Surface * font_surface = TTF_RenderText_Solid(font, sdl.status_names.at(i).c_str(), color);

            SDL_Texture * font_texture = SDL_CreateTextureFromSurface(sdl.renderer, font_surface);
            SDL_FreeSurface(font_surface);

            int texW = 0;
            int texH = 0;
            SDL_QueryTexture(font_texture, NULL, NULL, &texW, &texH);

            SDL_Rect text_rect = { (1+i*4) * sdl.SCREEN_WIDTH / 16, sdl.SCREEN_HEIGHT / 64, texW, texH};
            SDL_RenderCopy(sdl.renderer, font_texture, NULL, &text_rect);
            SDL_DestroyTexture(font_texture);

            //fill rectangle to show status
            SDL_SetRenderDrawColor( sdl.renderer, 0xFF, 0xAE, 0xC9, 0xFF );
            SDL_Rect fill = { (1+i*4) * sdl.SCREEN_WIDTH / 16, sdl.SCREEN_HEIGHT / 16,  (pet_status.at(i)) * sdl.SCREEN_WIDTH * 1/800, sdl.SCREEN_HEIGHT * 1/32 };
            SDL_RenderFillRect( sdl.renderer, &fill );
        }

    // Draw money/level
        SDL_Color level_text_colour = { 0, 0, 0 };

        int texW2 = 0;
        int texH2 = 0;

        std::string level_text = "level: " + std::to_string(game.get_pet().get_level());
        SDL_Surface * level_text_surf = TTF_RenderText_Solid(font, level_text.c_str(), level_text_colour);
        SDL_Texture * level_text_texture = SDL_CreateTextureFromSurface(sdl.renderer, level_text_surf);
        SDL_QueryTexture(level_text_texture, NULL, NULL, &texW2, &texH2);
        SDL_Rect level = {sdl.SCREEN_WIDTH /4, sdl.SCREEN_HEIGHT * 15/16, texW2, texH2};

        std::string money_text = "money: " + std::to_string(game.get_pet().get_money());
        SDL_Surface * money_text_surf = TTF_RenderText_Solid(font, money_text.c_str(), level_text_colour);
        SDL_Texture * money_text_texture = SDL_CreateTextureFromSurface(sdl.renderer, money_text_surf);
        SDL_QueryTexture(money_text_texture, NULL, NULL, &texW2, &texH2);
        SDL_Rect money = {sdl.SCREEN_WIDTH * 1/32, sdl.SCREEN_HEIGHT * 15/16, texW2, texH2};

        //destroy
        SDL_FreeSurface(level_text_surf);
        SDL_FreeSurface(money_text_surf);

        SDL_RenderCopy(sdl.renderer, level_text_texture, NULL, &level);
        SDL_RenderCopy(sdl.renderer, money_text_texture, NULL, &money);

        SDL_DestroyTexture(level_text_texture);
        SDL_DestroyTexture(money_text_texture);

    //draw inventory
        if(sdl.inv_open == true)
        {
            for (auto const& rect : sdl.inv_rectangles)
            {
                if (rect == sdl.selectedRect)
                    SDL_SetRenderDrawColor(sdl.renderer, 0, 0, 255, 255);
                else
                    SDL_SetRenderDrawColor(sdl.renderer, 0, 255, 0, 255);

                SDL_RenderFillRect(sdl.renderer, rect);

            }
        }

// DO THINGS ABOVE

        //swapping to render and clearing it
        SDL_SetRenderTarget(sdl.renderer, NULL);
        SDL_SetRenderDrawColor( sdl.renderer, 0xFF, 0xFF, 0xFF, 0xFF );
        SDL_RenderClear(sdl.renderer);

        //writing the changes from sdl.texture to sdl.renderer
        SDL_RenderCopy(sdl.renderer, sdl.texture, NULL, NULL);
        SDL_RenderPresent(sdl.renderer );


        // Game updates
        game.update_status();


    }
// Destroy pet
    TTF_CloseFont(font);

    TTF_Quit();
    SDL_Quit();


    return 0;
}


