// MyPetApp.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

#include <iostream>
#include <SDL.h>
#include <SDL_ttf.h>
#include <cstdlib>
#include "Game.h"
#include "SDL_Game.h"
#include <ctime>

// MOVED CLASS IMPLEMENTATION HERE DUE TO UNRESOLVABLE sdl.font LOADING ISSUES

SDL_Game::SDL_Game(Game& game) : game(game)
{
    //create general objects


    this->window = SDL_CreateWindow("My SDL Empty Window",
        SDL_WINDOWPOS_UNDEFINED, SDL_WINDOWPOS_UNDEFINED, SCREEN_WIDTH, SCREEN_HEIGHT, 0);
    this->renderer = SDL_CreateRenderer(window, -1, 0);
    this->texture = SDL_CreateTexture(renderer, SDL_PIXELFORMAT_RGBA8888, SDL_TEXTUREACCESS_TARGET, SCREEN_WIDTH, SCREEN_HEIGHT);
    this->empty_status_bars_texture = SDL_CreateTexture(renderer, SDL_PIXELFORMAT_RGBA8888, SDL_TEXTUREACCESS_TARGET, SCREEN_WIDTH, SCREEN_HEIGHT);
    this->minigame_texture = SDL_CreateTexture(renderer, SDL_PIXELFORMAT_RGBA8888, SDL_TEXTUREACCESS_TARGET, SCREEN_WIDTH, SCREEN_HEIGHT);
    this->font = TTF_OpenFont("../fonts/comic_sans.ttf", TEXT_SIZE);
    this->shop_texture = SDL_CreateTexture(renderer, SDL_PIXELFORMAT_RGBA8888, SDL_TEXTUREACCESS_TARGET, SCREEN_WIDTH, SCREEN_HEIGHT);
    this->shop_outline = SDL_CreateTexture(renderer, SDL_PIXELFORMAT_RGBA8888, SDL_TEXTUREACCESS_TARGET, SCREEN_WIDTH, SCREEN_HEIGHT);
    this->minigame_font = TTF_OpenFont("../fonts/comic_sans.ttf", 36);
    render_target_texture(texture);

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


    // minigame
    preload_background_texture();
    preload_pet_texture2();
    new_food();
    load_food_texture();

}

void SDL_Game::close_game()
{
    //destroy pet
    SDL_DestroyTexture(pet_sleeping_texture);
    SDL_DestroyTexture(pet_texture);

    // destroy minigame
    SDL_DestroyTexture(food_texture);
    SDL_DestroyTexture(background_texture);
    SDL_DestroyTexture(pet_texture2);
    SDL_DestroyTexture(minigame_texture);

    //destroy general
    SDL_DestroyTexture(texture);
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);

    TTF_CloseFont(minigame_font);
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

void SDL_Game::preload_background_texture()
{
    std::string food_drop_im_path = room_images_dir + "food_drop_background.bmp";
    SDL_Surface * food_drop_im = SDL_LoadBMP(food_drop_im_path.c_str());
    background_texture = SDL_CreateTextureFromSurface(renderer, food_drop_im);
    SDL_FreeSurface(food_drop_im);
    SDL_Rect background_rect = { 0, 0, SCREEN_WIDTH, SCREEN_HEIGHT};
}

void SDL_Game::render_background()
{
    render_to_target(background_texture, &backgroud_rect);
}

void SDL_Game::render_food()
{
    if (food_x_pos == -1 && food_y_pos != -1)
        food_x_pos = rand() % ((SCREEN_WIDTH / 8) * 7);
    food_rect.x = food_x_pos;
    food_rect.y = food_y_pos;
    render_to_target(food_texture, &food_rect);
}

void SDL_Game::load_food_texture()
{
    SDL_Surface * food_im = SDL_LoadBMP(food_im_path.c_str());
    SDL_SetColorKey( food_im, SDL_TRUE, SDL_MapRGB( food_im->format, 0xFF, 0xFF, 0xFF ) );
    SDL_DestroyTexture(food_texture);
    this->food_texture = SDL_CreateTextureFromSurface(renderer, food_im);
    SDL_FreeSurface(food_im);
}

void SDL_Game::new_food()
{
    srand(static_cast<unsigned int>(time(0)));
    std::vector <std::string> food_list = {"apple", "banana", "pizza", "ice_cream", "donut", "burger", "milkshake", "cake", "hammer", "book"};
    int random_nb = rand() % food_list.size();
    std::string curr_food = food_list[random_nb];
    food_im_path = minigame_images_dir + curr_food + ".bmp";
    food_x_pos = rand() % ((SCREEN_WIDTH / 8) * 7);
    food_y_pos = 0;
}

void SDL_Game::preload_pet_texture2()
{
    SDL_Surface * pet_im = SDL_LoadBMP(pet_im_path2.c_str());
    SDL_SetColorKey( pet_im, SDL_TRUE, SDL_MapRGB( pet_im->format, 0xFF, 0xFF, 0xFF ) );
    this->pet_texture2 = SDL_CreateTextureFromSurface(renderer, pet_im);
    SDL_FreeSurface(pet_im);
}

void SDL_Game::render_pet2()
{
    if (moving_left)
        pet_x_pos = std::max(0, pet_x_pos - PET_SPEED);
    if (moving_right)
        pet_x_pos = std::min((SCREEN_WIDTH / 5) * 4, pet_x_pos + PET_SPEED);
    pet_rect2.x = pet_x_pos;
    SDL_RenderFillRect( renderer, &pet_rect2 );
    render_to_target(pet_texture2, &pet_rect2);
}

void SDL_Game::render_floor()
{
    SDL_SetRenderDrawBlendMode(renderer, SDL_BLENDMODE_BLEND);
    SDL_SetRenderDrawColor( renderer, 0xFF, 0xAE, 0xC9, 0x00 );
    SDL_RenderFillRect( renderer, &floor_rect );
}

void SDL_Game::render_game_over()
{
    SDL_SetRenderDrawColor( renderer, 0xED, 0x6B, 0x44, 0xFF );
    SDL_RenderFillRect( renderer, &game_over_rect );
    SDL_RenderFillRect( renderer, &play_again_rect );
    SDL_RenderFillRect( renderer, &exit_rect );

    SDL_Color color = { 0, 0, 0 };

    // game over
    SDL_Surface * font_surface1 = TTF_RenderText_Solid(minigame_font, "GAME OVER", color);

    SDL_Texture * font_texture1 = SDL_CreateTextureFromSurface(renderer, font_surface1);
    SDL_FreeSurface(font_surface1);

    int texW = 0;
    int texH = 0;
    SDL_QueryTexture(font_texture1, NULL, NULL, &texW, &texH);

    SDL_Rect text_rect1 = { 3 * SCREEN_WIDTH / 8, 3 * SCREEN_HEIGHT / 32, texW, texH};
    SDL_RenderCopy(renderer, font_texture1, NULL, &text_rect1);
    SDL_DestroyTexture(font_texture1);

    // play again
    SDL_Surface * font_surface2 = TTF_RenderText_Solid(minigame_font, "PLAY AGAIN", color);

    SDL_Texture * font_texture2 = SDL_CreateTextureFromSurface(renderer, font_surface2);
    SDL_FreeSurface(font_surface2);

    SDL_QueryTexture(font_texture2, NULL, NULL, &texW, &texH);

    SDL_Rect text_rect2 = { 23 * SCREEN_WIDTH / 64, 9 * SCREEN_HEIGHT / 32, texW, texH};
    SDL_RenderCopy(renderer, font_texture2, NULL, &text_rect2);
    SDL_DestroyTexture(font_texture2);

    // exit
    SDL_Surface * font_surface3 = TTF_RenderText_Solid(minigame_font, "EXIT", color);

    SDL_Texture * font_texture3 = SDL_CreateTextureFromSurface(renderer, font_surface3);
    SDL_FreeSurface(font_surface3);

    SDL_QueryTexture(font_texture3, NULL, NULL, &texW, &texH);

    SDL_Rect text_rect3 = { 7 * SCREEN_WIDTH / 16, 15 * SCREEN_HEIGHT / 32, texW, texH};
    SDL_RenderCopy(renderer, font_texture3, NULL, &text_rect3);
    SDL_DestroyTexture(font_texture3);
}

void SDL_Game::move_food()
{
    float avgFPS = countedFrames / ( (SDL_GetTicks() - mStartTicks ) / 1000.0f);
    food_y_pos += 800 / avgFPS;
}

void SDL_Game::new_game()
{
    end_game = false;
    new_food();
    load_food_texture();
}

void SDL_Game::exit_game()
{
    end_game = false;
    this->font = TTF_OpenFont("../fonts/comic_sans.ttf", TEXT_SIZE);
    new_food();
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
    bool minigame = false;
    sdl.mStartTicks = SDL_GetTicks();
    sdl.countedFrames = 0;
    while (!quit)
    {
        SDL_Delay(1);
        SDL_PollEvent(&event);

        sdl.countedFrames ++;

        if(minigame == false)
        {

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

                case SDLK_x:
                {
                    minigame = true;
                    break;
                }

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
        }
        //if (minigame == true)
        else
        {
        switch (event.type) // MINIGAME INPUT HERE
        {
            case SDL_QUIT:
                quit = true;
                break;
            case SDL_KEYDOWN:
                switch (event.key.keysym.sym)
                {
                    case SDLK_LEFT:
                        sdl.moving_left = true;
                        break;
                    case SDLK_RIGHT:
                        sdl.moving_right = true;
                        break;
                }
                break;
            case SDL_KEYUP:
                switch (event.key.keysym.sym)
                {
                    case SDLK_LEFT:
                        sdl.moving_left = false;
                        break;
                    case SDLK_RIGHT:
                        sdl.moving_right = false;
                        break;
                }
                break;
        }
        if (sdl.end_game == false)
            sdl.move_food();
        sdl.food_pet_collision = SDL_HasIntersection(&sdl.food_rect, &sdl.pet_rect2);
        if (sdl.food_pet_collision == SDL_TRUE)
        {
            if (sdl.food_im_path == sdl.minigame_images_dir + "hammer.bmp" || sdl.food_im_path == sdl.minigame_images_dir + "book.bmp")
            {
                sdl.food_y_pos = -100;
                sdl.food_x_pos = -100;
                sdl.end_game = true;
            }
            else
            {
                game.pet.set_bored(5);
                game.pet.set_money(1);
                game.pet.increase_points(1);
                sdl.new_food();
                sdl.load_food_texture();
            }
        }
        sdl.food_floor_collision = SDL_HasIntersection(&sdl.food_rect, &sdl.floor_rect);
        if (sdl.food_floor_collision == SDL_TRUE)
        {
            if (sdl.food_im_path == sdl.minigame_images_dir + "hammer.bmp" || sdl.food_im_path == sdl.minigame_images_dir + "book.bmp")
            {
                sdl.new_food();
                sdl.load_food_texture();
            }
            else
            {
                sdl.food_y_pos = -100;
                sdl.food_x_pos = -100;
                sdl.end_game = true;
            }
        }
        if (sdl.end_game == true)
        {
            switch (event.type)
            {
            case SDL_MOUSEBUTTONUP:
                sdl.leftMouseButtonDown = false;
                break;
            case SDL_MOUSEBUTTONDOWN:
                if (!sdl.leftMouseButtonDown && event.button.button == SDL_BUTTON_LEFT)
                {
                    sdl.leftMouseButtonDown = true;
                    if (SDL_PointInRect(&sdl.mousePos, &sdl.play_again_rect))
                        sdl.new_game();
                    if (SDL_PointInRect(&sdl.mousePos, &sdl.exit_rect))
                    {
                        sdl.exit_game();
                        minigame = false;
                    }
                }
                break;
            case SDL_MOUSEMOTION:
                sdl.mousePos = { event.motion.x, event.motion.y };
                break;
        }
        }
        }

        //swapping to sdl.texture

// DO THINGS HERE TO sdl.texture

        sdl.render_target_texture(sdl.texture);
        sdl.clear_render_target();

        if (minigame == false)
        {
            // Draw room background
            sdl.render_current_room();
            // Draw pet
            sdl.render_pet();
            sdl.render_pet_clothes();

            // Draw status bars
            sdl.render_status_bars();

            // Draw money/level
            sdl.update_money_texture();
            sdl.update_level_texture();
            sdl.render_pet_level();
            sdl.render_money();

            // current item
            sdl.render_current_item();


            //draw inventory
            if(sdl.shop_open == true)
            {
                sdl.render_shop();
            }

        }
        else //DO MINIGAME HERE
        {
            sdl.render_target_texture(sdl.minigame_texture);
            sdl.clear_render_target();

            // use render_to_target(texture, &rectangle)
            // texture is the thing you want to copy to screen
            sdl.render_background();
            sdl.render_food();
            sdl.render_floor();
            sdl.render_pet2();

            if (sdl.end_game == true)
            {
                sdl.render_game_over();
            }

            // copies your minigame texture to the main one which then gets displayed on screen

            sdl.render_target_texture(sdl.texture);
            sdl.render_to_target(sdl.minigame_texture);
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


