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

public:
    FoodDropGame();
    ~FoodDropGame() = default;

    void set_food();

    std::string get_curr_food_name() const noexcept;
    int get_food_x_pos() const noexcept;
    int get_money() const noexcept;
    std::string get_game_state() const noexcept;
};