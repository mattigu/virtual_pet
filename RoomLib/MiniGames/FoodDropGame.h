#include <iostream>
#include <vector>

class FoodDropGame
{
private:
    std::string curr_food;
    int food_x_pos;
    int money = 0;
    std::string game_state;
    std::vector <std::string> food_list;
    int pet_width = 50; // it depends on how big is pet image
    int food_width = 30; // it depends on how big are food images
    int food_height = 30; // it depends on how big are food images
    int pet_y_pos = 50; // it depends on how big is pet image

public:
    FoodDropGame();
    ~FoodDropGame() = default;

    void set_food();
    void set_food_x_pos(int pos);  // for tests

    std::string get_curr_food_name() const noexcept;
    int get_food_x_pos() const noexcept;
    int get_money() const noexcept;
    std::string get_game_state() const noexcept;

    void check_positions(int pet_x_pos, int food_y_pos) noexcept;
};
