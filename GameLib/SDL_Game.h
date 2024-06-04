#pragma once
#include <SDL.h>
#include <SDL_ttf.h>
#include <Game.h>
#include <string>
#include <vector>


//This class stores information used for gui
class SDL_Game
{
private:

public:
    Game& game;
    int SCREEN_WIDTH = 800;
    int SCREEN_HEIGHT = 800;
    const std::string room_images_dir = "../images/rooms/";
    const std::string pet_images_dir = "../images/pet/";
    const std::vector<std::string> status_names{"hunger","bored","energy","clean"};
    const int TEXT_SIZE = 25;

    //pet
    std::string pet_im_path = pet_images_dir + "pet.bmp";
    SDL_Texture * pet_texture;
    SDL_Rect pet_rect = { SCREEN_WIDTH / 4, SCREEN_HEIGHT / 2, SCREEN_WIDTH / 3, SCREEN_HEIGHT / 2};

    //drag and drop
    SDL_Rect * selectedRect = NULL;
    bool leftMouseButtonDown = false;
    bool inv_open = false;
    SDL_Point mousePos;
    SDL_Point clickOffset;


    std::vector<SDL_Rect*> inv_rectangles;
    SDL_bool item_pet_collision = SDL_FALSE;
    std::vector<std::string >current_inv = game.get_current_room().inventory;

    //main renderer/texture/window
    SDL_Window * window;
    SDL_Renderer * renderer;
    SDL_Texture* texture;
    SDL_Game(Game& game);
    ~SDL_Game();



    void clear_inv_boxes();
    void next_room();
    void prev_room();
    void open_inv();
    void close_inv();
};
