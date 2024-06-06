// #include "SDL_Game.h"


// !! CURRENTLY IN MAIN DUE TO UNRESOLVABLE FONT ISSUES !!




// SDL_Game::SDL_Game(Game& game) : game(game)
// {
//     //create general objects
//     // SDL_Init(SDL_INIT_VIDEO);
//     // TTF_Init();


//     // TTF_Quit();
//     // SDL_Quit();

//     this->window = SDL_CreateWindow("My SDL Empty Window",
//         SDL_WINDOWPOS_UNDEFINED, SDL_WINDOWPOS_UNDEFINED, SCREEN_WIDTH, SCREEN_HEIGHT, 0);
//     this->renderer = SDL_CreateRenderer(window, -1, 0);
//     this->texture = SDL_CreateTexture(renderer, SDL_PIXELFORMAT_RGBA8888, SDL_TEXTUREACCESS_TARGET, SCREEN_WIDTH, SCREEN_HEIGHT);

//     //pet objects
//     SDL_Surface * pet_im = SDL_LoadBMP(pet_im_path.c_str());
//     SDL_SetColorKey( pet_im, SDL_TRUE, SDL_MapRGB( pet_im->format, 0xFF, 0xFF, 0xFF ) );
//     this->pet_texture = SDL_CreateTextureFromSurface(renderer, pet_im);
//     SDL_FreeSurface(pet_im);
//     //drag and drop


//     //initializing some textures
//     update_level_texture();
//     update_money_texture();

// }

// SDL_Game::~SDL_Game()
// {

//     //destroy pet
//     SDL_DestroyTexture(pet_texture);

//     //destroy general
//     SDL_DestroyTexture(texture);
//     SDL_DestroyRenderer(renderer);
//     SDL_DestroyWindow(window);




// }

// void SDL_Game::next_room()
// {
//     game.next_room();
//     inv_open = false;
//     clear_inv_boxes();
//     current_inv = game.get_current_room().inventory;

// }
// void SDL_Game::prev_room()
// {
//     game.prev_room();
//     inv_open = false;
//     clear_inv_boxes();
//     current_inv = game.get_current_room().inventory;
// }

// void SDL_Game::clear_inv_boxes()
// {
//     for (auto i : inv_rectangles)
//     {
//         delete i;
//     }
//     inv_rectangles.clear();
// }

// void SDL_Game::open_inv()
// {
//     inv_open = true;
//     for(const auto i: current_inv)
//     {
//         SDL_Rect* inv_test;
//         inv_test = new SDL_Rect;
//         inv_test->x =100;
//         inv_test->y =100;
//         inv_test->w =100;
//         inv_test->h =100;
//         inv_rectangles.push_back(inv_test);
//     }

// }

// void SDL_Game::close_inv()
// {
//     clear_inv_boxes();
//     inv_open = false;
// }


// void SDL_Game::clear_render_target()
// {
//     SDL_SetRenderDrawColor(renderer, 0xFF, 0xFF, 0xFF, 0xFF );
//     SDL_RenderClear(renderer);
// }

// void SDL_Game::render_target_screen()
// {
//     SDL_SetRenderTarget(renderer, NULL);
// }

// void SDL_Game::render_target_texture()
// {
//     SDL_SetRenderTarget(renderer, texture);
// }

// void SDL_Game::render_to_target(SDL_Texture * texture, SDL_Rect * rectangle)
// {
//     SDL_RenderCopy(renderer, texture, NULL, rectangle);
// }

// void SDL_Game::update_level_texture()
// {
//     // SDL_Color level_text_colour = { 0, 0, 0 };
//     // int texW2 = 0;
//     // int texH2 = 0;

//     // std::string level_text = "level: " + std::to_string(game.get_pet().get_level());
//     // SDL_Surface * level_text_surf = TTF_RenderText_Solid(font, level_text.c_str(), level_text_colour);
//     // level_texture = SDL_CreateTextureFromSurface(renderer, level_text_surf);
//     // SDL_QueryTexture(level_texture, NULL, NULL, &texW2, &texH2);
//     // level_rect = SDL_Rect {SCREEN_WIDTH /4, SCREEN_HEIGHT * 15/16, texW2, texH2};

//     // SDL_FreeSurface(level_text_surf);
// }

// void SDL_Game::render_pet_level()
// {
//     // render_to_target(level_texture, &level_rect);
// }


// void SDL_Game::update_money_texture()
// {

// }
// void SDL_Game::render_money()
// {

// }