#include "SDL_Game.h"


SDL_Game::SDL_Game(Game& game) : game(game)
{
    //create general objects
    this->window = SDL_CreateWindow("My SDL Empty Window",
        SDL_WINDOWPOS_UNDEFINED, SDL_WINDOWPOS_UNDEFINED, SCREEN_WIDTH, SCREEN_HEIGHT, 0);
    this->renderer = SDL_CreateRenderer(window, -1, 0);
    this->texture = SDL_CreateTexture(renderer, SDL_PIXELFORMAT_RGBA8888, SDL_TEXTUREACCESS_TARGET, SCREEN_WIDTH, SCREEN_HEIGHT);

    //pet objects
    SDL_Surface * pet_im = SDL_LoadBMP(pet_im_path.c_str());
    SDL_SetColorKey( pet_im, SDL_TRUE, SDL_MapRGB( pet_im->format, 0xFF, 0xFF, 0xFF ) );
    this->pet_texture = SDL_CreateTextureFromSurface(renderer, pet_im);
    SDL_FreeSurface(pet_im);

    //drag and drop

}

SDL_Game::~SDL_Game()
{

    //destroy pet
    SDL_DestroyTexture(pet_texture);

    //destroy general
    SDL_DestroyTexture(texture);
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);

}

void SDL_Game::next_room()
{
    game.next_room();
    inv_open = false;
    clear_inv_boxes();
    current_inv = game.get_current_room().inventory;

}
void SDL_Game::prev_room()
{
    game.prev_room();
    inv_open = false;
    clear_inv_boxes();
    current_inv = game.get_current_room().inventory;
}

void SDL_Game::clear_inv_boxes()
{
    for (auto i : inv_rectangles)
    {
        delete i;
    }
    inv_rectangles.clear();
}

void SDL_Game::open_inv()
{
    inv_open = true;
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

void SDL_Game::close_inv()
{
    clear_inv_boxes();
    inv_open = false;
}