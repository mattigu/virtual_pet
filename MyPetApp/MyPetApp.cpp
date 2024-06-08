// MyPetApp.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

#include <iostream>
#include <SDL.h>
#include <SDL_ttf.h>
#include "Game.h"
#include "SDL_Game.h"

// MOVED CLASS IMPLEMENTATION HERE DUE TO UNRESOLVABLE sdl.font LOADING ISSUES

SDL_Game::SDL_Game(Game& game) : game(game)
{
    //create general objects


    this->window = SDL_CreateWindow("My SDL Empty Window",
        SDL_WINDOWPOS_UNDEFINED, SDL_WINDOWPOS_UNDEFINED, SCREEN_WIDTH, SCREEN_HEIGHT, 0);
    this->renderer = SDL_CreateRenderer(window, -1, 0);
    this->texture = SDL_CreateTexture(renderer, SDL_PIXELFORMAT_RGBA8888, SDL_TEXTUREACCESS_TARGET, SCREEN_WIDTH, SCREEN_HEIGHT);
    this->empty_status_bars_texture = SDL_CreateTexture(renderer, SDL_PIXELFORMAT_RGBA8888, SDL_TEXTUREACCESS_TARGET, SCREEN_WIDTH, SCREEN_HEIGHT);
    this->font = TTF_OpenFont("../fonts/comic_sans.ttf", TEXT_SIZE);
    this->shop_texture = SDL_CreateTexture(renderer, SDL_PIXELFORMAT_RGBA8888, SDL_TEXTUREACCESS_TARGET, SCREEN_WIDTH, SCREEN_HEIGHT);
    this->shop_outline = SDL_CreateTexture(renderer, SDL_PIXELFORMAT_RGBA8888, SDL_TEXTUREACCESS_TARGET, SCREEN_WIDTH, SCREEN_HEIGHT);
    render_target_texture(texture);
    //pet objects

    //drag and drop

    //initializing some textures
    update_level_texture();
    update_money_texture();
    preload_room_textures();
    preload_pet_texture();
    preload_empty_status_bars_with_labels();
    update_current_item_texture();
    update_pet_clothes();
    create_shop_boxes();
    prerender_shop();
    update_shop();


}

void SDL_Game::close_game()
{
    //destroy pet
    SDL_DestroyTexture(pet_sleeping_texture);
    SDL_DestroyTexture(pet_texture);

    //destroy general
    SDL_DestroyTexture(texture);
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);

    TTF_CloseFont(font);
}

void SDL_Game::next_room()
{
    game.next_room();
    shop_open = false;

    if(++current_room_texture==room_textures.end())
    {
        current_room_texture = room_textures.begin();
    }
    update_current_item_texture();
    update_shop();

}
void SDL_Game::prev_room()
{
    game.prev_room();
    shop_open = false;

    if(current_room_texture-- ==room_textures.begin())
    {
        current_room_texture = room_textures.end() - 1;
    }
    update_current_item_texture();
    update_shop();

}


void SDL_Game::prerender_shop()
{
    render_target_texture(shop_outline);
    SDL_SetTextureBlendMode(shop_outline, SDL_BLENDMODE_BLEND);
    SDL_SetRenderDrawColor(renderer, 0,0,0,0);
    SDL_RenderClear(renderer);

    SDL_SetRenderDrawColor( renderer, 0x0, 0x0, 0x0, 0xaF );
    SDL_RenderFillRect( renderer, &shop_box);

    SDL_Surface * pet_im = SDL_LoadBMP("../images/rooms/deski.bmp");
    SDL_SetColorKey( pet_im, SDL_TRUE, SDL_MapRGB( pet_im->format, 0x0, 0x0, 0x0 ) );
    SDL_Texture * board_texture = SDL_CreateTextureFromSurface(renderer, pet_im);
    render_to_target(board_texture, &shop_box);

    // for(auto i : shop_rectangles)
    // {
    //     SDL_SetRenderDrawColor( renderer, 0xAf, 0xcd, 0x2a, 0xF );
    //     SDL_RenderFillRect( renderer, &(i.first));

    // }
    render_target_texture(texture);
}

void SDL_Game::update_shop()
{
    SDL_Rect temp {0,0,SCREEN_WIDTH,SCREEN_HEIGHT};

    render_target_texture(shop_texture);

    SDL_SetTextureBlendMode(shop_texture, SDL_BLENDMODE_BLEND);
    SDL_SetRenderDrawColor(renderer, 0,0,0,0);
    SDL_RenderClear(renderer);

    auto begin = game.get_current_room()->shop_begin_it();
    auto end = game.get_current_room()->shop_end_it();

    int i = 0; //rectangle counter
    for(auto it =begin; it!=end; ++it)
    {
        shop_rectangles.at(i).second = it->first;
        std::string path = item_images_directory + it->first + ".bmp";
        SDL_Surface * item_surf = SDL_LoadBMP(path.c_str());
        if (item_surf != nullptr)
        {
            SDL_SetColorKey( item_surf, SDL_TRUE, SDL_MapRGB( item_surf->format, 0x0, 0x0, 0x0 ) );
        }

        SDL_Texture * item_texture = SDL_CreateTextureFromSurface(renderer, item_surf);
        SDL_FreeSurface(item_surf);
        render_to_target(item_texture, &(shop_rectangles.at(i).first));
        SDL_DestroyTexture(item_texture);

        ++i;
    }

    render_target_texture(texture);
}

void SDL_Game::render_shop()
{
    SDL_Rect temp{0,0,SCREEN_WIDTH,SCREEN_HEIGHT};

    render_to_target(shop_outline, &temp);
    render_to_target(shop_texture, &temp);

}

void SDL_Game::create_shop_boxes()
{
    for(int i= 1; i<5; ++i)
    {
        SDL_Rect temp {SCREEN_WIDTH * (i)/6  , SCREEN_HEIGHT * 10/40 , SCREEN_WIDTH /8, SCREEN_HEIGHT /8};
        shop_rectangles.push_back(std::pair <SDL_Rect, std::string>(temp, "temp"));
    }
    for(int i= 1; i<5; ++i)
    {
        SDL_Rect temp {SCREEN_WIDTH * (i)/6  , SCREEN_HEIGHT * 19/40 , SCREEN_WIDTH /8, SCREEN_HEIGHT /8};
        shop_rectangles.push_back(std::pair <SDL_Rect, std::string>(temp, "temp"));
    }
    for(int i= 1; i<5; ++i)
    {
        SDL_Rect temp {SCREEN_WIDTH * (i)/6  , SCREEN_HEIGHT * 28/40 , SCREEN_WIDTH /8, SCREEN_HEIGHT /8};
        shop_rectangles.push_back(std::pair <SDL_Rect, std::string>(temp, "temp"));
    }

}

void SDL_Game::buy_item(std::string name)
{
    if(name != "temp")
    {
        game.buy_item(name);
        update_money_texture();
        update_current_item_texture();
    }
}

void SDL_Game::open_shop()
{
    if(game.get_current_room()->get_name() != "Bedroom")
    {
        shop_open = true;
    }
}

void SDL_Game::close_shop()
{
    shop_open = false;
}


void SDL_Game::clear_render_target()
{
    SDL_SetRenderDrawColor(renderer, 0xFF, 0xFF, 0xFF, 0xFF );
    SDL_RenderClear(renderer);
}

void SDL_Game::render_target_screen()
{
    SDL_SetRenderTarget(renderer, NULL);
}

void SDL_Game::render_target_texture(SDL_Texture* target)
{
    SDL_SetRenderTarget(renderer, target);
}

void SDL_Game::render_to_target(SDL_Texture * texture, SDL_Rect * rectangle)
{
    SDL_RenderCopy(renderer, texture, NULL, rectangle);
}

void SDL_Game::update_level_texture()
{
    SDL_Color level_text_colour = { 0, 0, 0 };
    int texW = 0;
    int texH = 0;

    std::string level_text = "level: " + std::to_string(game.get_pet().get_level());
    SDL_Surface * level_text_surf = TTF_RenderText_Solid(font, level_text.c_str(), level_text_colour);
    level_texture = SDL_CreateTextureFromSurface(renderer, level_text_surf);
    SDL_QueryTexture(level_texture, NULL, NULL, &texW, &texH);
    level_rect = SDL_Rect {SCREEN_WIDTH /4, SCREEN_HEIGHT * 15/16, texW, texH};

    SDL_FreeSurface(level_text_surf);
}

void SDL_Game::render_pet_level()
{
    render_to_target(level_texture, &level_rect);
}


void SDL_Game::update_money_texture()
{
    int texW = 0;
    int texH = 0;

    std::string money_text = "money: " + std::to_string(game.get_pet().get_money());
    SDL_Surface * money_surf = TTF_RenderText_Solid(font, money_text.c_str(), money_text_colour);
    money_texture = SDL_CreateTextureFromSurface(renderer, money_surf);
    SDL_QueryTexture(money_texture, NULL, NULL, &texW, &texH);
    money_rect = SDL_Rect {SCREEN_WIDTH * 1/32, SCREEN_HEIGHT * 15/16, texW, texH};


    SDL_FreeSurface(money_surf);

}
void SDL_Game::render_money()
{
    render_to_target(money_texture, &money_rect);
}

void SDL_Game::preload_room_textures()
{
    //ONLY CALL ONCE AT THE START
    for(const auto i: {"Bedroom", "Bathroom", "Kitchen", "Wardrobe"})
    {
        std::string room_im_path = room_images_dir + i + ".bmp";
        SDL_Surface * room_im = SDL_LoadBMP(room_im_path.c_str());
        SDL_Texture * room_texture = SDL_CreateTextureFromSurface(renderer, room_im);
        SDL_FreeSurface(room_im);
        SDL_Rect room_rect = { 0, 0, SCREEN_WIDTH, SCREEN_HEIGHT};
        room_textures.push_back(std::pair<SDL_Texture*, SDL_Rect> (room_texture, room_rect));
    }
    current_room_texture = room_textures.begin();
}

void SDL_Game::render_current_room()
{
    render_to_target(current_room_texture->first, &current_room_texture->second);
}

void SDL_Game::preload_pet_texture()
{
    SDL_Surface * pet_im = SDL_LoadBMP(pet_im_path.c_str());
    SDL_SetColorKey( pet_im, SDL_TRUE, SDL_MapRGB( pet_im->format, 0xFF, 0xFF, 0xFF ) );
    this->pet_texture = SDL_CreateTextureFromSurface(renderer, pet_im);


    SDL_Surface * pet_sleeping_im = SDL_LoadBMP(pet_sleeping_path.c_str());;
    SDL_SetColorKey( pet_sleeping_im, SDL_TRUE, SDL_MapRGB( pet_sleeping_im->format, 0xFF, 0xFF, 0xFF ) );
    this->pet_sleeping_texture = SDL_CreateTextureFromSurface(renderer, pet_sleeping_im);

    SDL_FreeSurface(pet_im);
    SDL_FreeSurface(pet_sleeping_im);
}

void SDL_Game::render_pet()
{
    // using this method since texture is
    if(game.pet.get_sleeping() == true)
    {
        render_to_target(pet_sleeping_texture, &pet_rect);
    }
    else
    {
        render_to_target(pet_texture, &pet_rect);
    }
}

void SDL_Game::preload_empty_status_bars_with_labels()
{

    render_target_texture(empty_status_bars_texture);
    SDL_SetTextureBlendMode(empty_status_bars_texture, SDL_BLENDMODE_BLEND);
    SDL_Rect temp {0,0,SCREEN_WIDTH,SCREEN_HEIGHT};
    SDL_SetTextureAlphaMod(empty_status_bars_texture, 255);
    SDL_RenderCopy(renderer, empty_status_bars_texture, NULL, &temp);
    render_to_target(empty_status_bars_texture, &temp);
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
        }
    render_target_texture(texture);

}

void SDL_Game::render_fill_bars()
{
    for (int i=0; i<4;++i) // 4 boxes
    {
        //fill rectangle to show status
        SDL_SetRenderDrawColor( renderer, 0xFF, 0xAE, 0xC9, 0xFF );
        SDL_Rect fill = { (1+i*4) * SCREEN_WIDTH / 16, SCREEN_HEIGHT / 16,  (pet_status.at(i)) * SCREEN_WIDTH * 1/800, SCREEN_HEIGHT * 1/32 };
        SDL_RenderFillRect( renderer, &fill );
    }
}
void SDL_Game::render_status_bars()
{
    render_fill_bars();
    render_to_target(empty_status_bars_texture);
}

void SDL_Game::next_item()
{
    game.next_item();
    update_current_item_texture();
}

void SDL_Game::prev_item()
{
    game.prev_item();
    update_current_item_texture();
}

void SDL_Game::use_item()
{
    game.use_item();
    update_current_item_texture();
    update_pet_clothes();
}

void SDL_Game::update_current_item_texture()
{
    if (game.current_item() != nullptr)
    {
        std::string path = item_images_directory + game.current_item()->get_name() + ".bmp";
        SDL_Surface * current_item_surface = SDL_LoadBMP(path.c_str());
        if (current_item_surface != nullptr)
        {
            SDL_SetColorKey( current_item_surface, SDL_TRUE, SDL_MapRGB( current_item_surface->format, 0x00, 0x00, 0x00 ) );
        }
        current_item_texture = SDL_CreateTextureFromSurface(renderer, current_item_surface);
    }
    else
    {
        current_item_texture = nullptr;
    }
}

void SDL_Game::render_current_item()
{
    if(current_item_texture != nullptr)
    {
        render_to_target(current_item_texture, &current_item_rect);
    }
}

void SDL_Game::update_pet_clothes()
{
    if(game.pet.get_clothes_ptr() == nullptr)
    {
        clothes_texture = nullptr;
    }
    else
    {
        std::string path = pet_images_dir + game.pet.get_clothes().get_name();
        if(game.pet.get_sleeping() == true)
        {
            path += "_sleeping";
        }
        path += "_texture.bmp";
        SDL_Surface * clothes_im = SDL_LoadBMP(path.c_str());
        SDL_SetColorKey( clothes_im, SDL_TRUE, SDL_MapRGB( clothes_im->format, 0x0, 0x0, 0x0 ) );
        clothes_texture = SDL_CreateTextureFromSurface(renderer, clothes_im);
        SDL_FreeSurface(clothes_im);
    }
}

void SDL_Game::render_pet_clothes()
{
    render_to_target(clothes_texture, &pet_rect);
}


void SDL_Game::next_frame()
{
    game.update_status();
    pet_status = {game.get_pet().get_status()};
}


int main()
{
    std::cout << "Hello World!\n";

//SDL2 ONLY BELOW

    SDL_Init(SDL_INIT_VIDEO);
    TTF_Init();

    Game game("save0");
    SDL_Game sdl(game);


    SDL_Event event;
    bool quit = false;
    while (!quit)
    {
        SDL_Delay(1);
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
                    if(sdl.shop_open == false)
                    {
                        sdl.open_shop();
                    }
                    else
                    {
                        sdl.close_shop();
                    }
                    break;
                case SDLK_a:
                    sdl.prev_item();
                    break;
                case SDLK_d:
                    sdl.next_item();
                    break;

                }
            case SDL_MOUSEBUTTONUP: // when mouse button is up reset selected rectangle
                if (sdl.leftMouseButtonDown && event.button.button == SDL_BUTTON_LEFT)
                {

                    sdl.item_pet_collision = SDL_HasIntersection(sdl.selectedRect, &sdl.pet_hitbox);
                    if (sdl.item_pet_collision == SDL_TRUE)
                    {
                        sdl.use_item();
                    }
                    sdl.current_item_rect.x = sdl.item_box_x;
                    sdl.current_item_rect.y = sdl.item_box_y;

                    sdl.leftMouseButtonDown = false;
                    sdl.selectedRect = NULL;
                }
                break;


            case SDL_MOUSEBUTTONDOWN:
                if (!sdl.leftMouseButtonDown && event.button.button == SDL_BUTTON_LEFT)
                {
                    sdl.leftMouseButtonDown = true;

                    if (SDL_PointInRect(&sdl.mousePos, &sdl.current_item_rect))
                        {
                            sdl.selectedRect = &sdl.current_item_rect;
                            sdl.clickOffset.x = sdl.mousePos.x - sdl.current_item_rect.x;
                            sdl.clickOffset.y = sdl.mousePos.y - sdl.current_item_rect.y;
                        }

                    for (auto rect : sdl.shop_rectangles)
                    {
                        if (SDL_PointInRect(&sdl.mousePos, &rect.first) && sdl.shop_open == true)
                        {
                            sdl.buy_item(rect.second);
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
        sdl.render_target_texture(sdl.texture);
        sdl.clear_render_target();

// DO THINGS HERE TO sdl.texture

        // Draw room background
        sdl.render_current_room();
        // Draw pet
        sdl.render_pet();
        sdl.render_pet_clothes();

        // Draw status bars
        sdl.render_status_bars();

    // Draw money/level
        sdl.render_pet_level();
        sdl.render_money();

    // current item
        sdl.render_current_item();


    //draw inventory
        if(sdl.shop_open == true)
        {
            sdl.render_shop();
        }

// DO THINGS ABOVE
        //swapping to render and clearing it
        sdl.render_target_screen();
        sdl.clear_render_target();

        //writing the changes from sdl.texture to sdl.renderer
        sdl.render_to_target(sdl.texture);
        SDL_RenderPresent(sdl.renderer);

        //swapping back render target (NEVER RENDER DIRECTLY TO SCREEN)
        sdl.render_target_texture(sdl.texture);

        // Game updates
        sdl.next_frame();

    }
    sdl.close_game();

    TTF_Quit();
    SDL_Quit();

    return 0;
}


