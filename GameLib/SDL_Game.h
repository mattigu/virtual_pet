#pragma once
#include <SDL2/SDL.h>
#include <SDL2/SDL_ttf.h>
#include <string>
#include <vector>
#include <utility>
#include "Game.h"


//This class stores information used for gui

//rendering rules:


class SDL_Game
{
private:

public:
    Game& game;
    int SCREEN_WIDTH = 800;
    int SCREEN_HEIGHT = 800;
    const std::string room_images_dir = "../images/rooms/";
    const std::string pet_images_dir = "../images/pet/";
    const int TEXT_SIZE = 25;

//pet
    std::string pet_im_path = pet_images_dir + "pet.bmp";
    std::string pet_sleeping_path = pet_images_dir + "pet_sleeping.bmp";
    SDL_Texture * pet_texture;
    SDL_Texture * pet_sleeping_texture;
    SDL_Rect pet_rect = { SCREEN_WIDTH / 4, SCREEN_HEIGHT * 2 / 5 , SCREEN_WIDTH / 2, SCREEN_HEIGHT / 2};
    SDL_Rect pet_hitbox = { SCREEN_WIDTH / 3, SCREEN_HEIGHT / 2 , SCREEN_WIDTH * 6/ 21, SCREEN_HEIGHT * 6/ 21};

    SDL_Texture * clothes_texture;

    void preload_pet_texture();
    void render_pet();
//pet clothes
    void update_pet_clothes();
    void render_pet_clothes();


//drag and drop
    SDL_Rect * selectedRect = NULL;
    bool leftMouseButtonDown = false;
    SDL_Point mousePos;
    SDL_Point clickOffset;
    SDL_bool item_pet_collision = SDL_FALSE;

//shop
    SDL_Texture * shop_texture;
    SDL_Texture * shop_outline;
    SDL_Rect shop_box{SCREEN_WIDTH / 8, SCREEN_HEIGHT / 6, SCREEN_WIDTH * 3/4, SCREEN_HEIGHT *3/4};
    bool shop_open = false;
    std::vector<std::pair<SDL_Rect, std::string>> shop_rectangles;
    std::vector<std::string >current_inv;
    void update_shop();
    void create_shop_boxes();
    void render_shop();
    void prerender_shop();
    void buy_item(std::string name);



//main renderer/texture/window
    SDL_Window * window;
    SDL_Renderer * renderer;
    SDL_Texture* texture;
    SDL_Game(Game& game);
    void close_game();

//font texture
    TTF_Font * font;

    void clear_render_target();
    void render_target_screen();
    void render_target_texture(SDL_Texture* target); //targets main texture unless specified otherwise
    void render_to_target(SDL_Texture * texture, SDL_Rect * rectangle = NULL);

//money/level display handling
    SDL_Rect money_rect;
    SDL_Texture* money_texture;
    SDL_Color money_text_colour = { 0, 0, 0 };
    void update_money_texture();
    void render_money();

    SDL_Rect level_rect;
    SDL_Texture* level_texture;
    SDL_Color level_text_colour = { 0, 0, 0 };
    void update_level_texture();
    void render_pet_level();

//room handling
    std::vector<std::pair<SDL_Texture*, SDL_Rect>> room_textures;
    std::vector<std::pair<SDL_Texture*, SDL_Rect>>::iterator current_room_texture;
    void preload_room_textures();
    void render_current_room();

//status bars

    SDL_Texture * empty_status_bars_texture; //write to this texture before copying into main one
    void preload_empty_status_bars_with_labels();

    std::vector<int> pet_status = {game.get_pet().get_status()};
    const std::vector<std::string> status_names{"hunger","bored","energy","clean"};
    void render_fill_bars();
    void render_status_bars();

//item swapping
    const int item_box_x = SCREEN_WIDTH * 7 / 16;
    const int item_box_y = SCREEN_HEIGHT * 5 / 6;
    SDL_Rect current_item_rect{item_box_x, item_box_y, SCREEN_WIDTH / 8, SCREEN_HEIGHT / 8};
    SDL_Texture * current_item_texture;
    std::string item_images_directory = "../images/items/";
    void update_current_item_texture();
    void next_item();
    void prev_item();
    void use_item();
    void render_current_item();


    void next_room();
    void prev_room();
    void open_shop();
    void close_shop();

    void next_frame();



};
