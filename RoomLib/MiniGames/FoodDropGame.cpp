#include <cstdlib>
#include "FoodDropGame.h"

FoodDropGame::FoodDropGame()
{
    food_list = {"apple", "banana", "pizza", "ice_cream", "donut", "burger", "milkshake", "cake"};
    set_food();
}

void FoodDropGame::set_food()
{
    int random_nb = rand() % food_list.size();
    curr_food = food_list[random_nb];

    random_nb = 5 + rand() % 770;   // it depends on how big are food images
    food_x_pos = random_nb;

    game_state = "new food generated";
}

void FoodDropGame::set_food_x_pos(int pos)
{
    food_x_pos = pos;
}

std::string FoodDropGame::get_curr_food_name() const noexcept
{
    return curr_food;
}

int FoodDropGame::get_food_x_pos() const noexcept
{
    return food_x_pos;
}

int FoodDropGame::get_money() const noexcept
{
    return money;
}

std::string FoodDropGame::get_game_state() const noexcept
{
    return game_state;
}

void FoodDropGame::check_positions(int pet_x_pos, int food_y_pos) noexcept
{
    if (food_y_pos - food_height <= 0)
        game_state = "game over";
    else if (food_y_pos - food_height > pet_y_pos)
        game_state = "no change";
    else
    {
        if (food_x_pos >= pet_x_pos && food_x_pos <= pet_x_pos + pet_width)
        {
            money += 1;
            set_food();
        }
        else if (food_x_pos + food_width >= pet_x_pos && food_x_pos + food_width <= pet_x_pos + pet_width)
        {
            money += 1;
            set_food();
        }
        else
            game_state = "no change";
    }
}  
