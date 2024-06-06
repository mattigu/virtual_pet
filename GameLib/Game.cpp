#include "Game.h"

using json = nlohmann::json;

namespace nlohmann
{
    template<typename Clock, typename Duration>
    struct adl_serializer<std::chrono::time_point<Clock, Duration>>
    {
        static void to_json(json& j, const std::chrono::time_point<Clock, Duration>& tp)
        {
            j["since_epoch"] = std::chrono::duration_cast<std::chrono::seconds>(tp.time_since_epoch()).count();
            j["t_unit"] = "seconds";
        }
    };
}

Game::Game(std::string name, bool new_game)
{
    std::string path = "../savefiles/" + name + ".json";
    this->save_path = path;

    if (new_game == false)
    {
        load_from_json(path); // load room and pets from save
    }
    else
    {
        //set pet name here(no constructor for that rn)
        this->pet = Pet();
    }

}

Game::~Game()
{
    save_to_json(save_path);
}


Pet Game::get_pet()
{
    return pet;
}

void Game::save_to_json(std::string path) const noexcept
{
    using json = nlohmann::json;
    auto time_point_now = std::chrono::system_clock::now();

    json j = {
        {"Pet", {
            {"name", pet.get_name()},
            {"hunger", pet.get_hunger()},
            {"bored", pet.get_bored()},
            {"energy", pet.get_energy()},
            {"clean", pet.get_clean()},
            {"money", pet.get_money()},
            {"points", pet.get_points()},
            {"sleeping", pet.get_sleeping()}

        }},
        {"time", time_point_now},
        {"Rooms", { //placeholder
            {"Kitchen", "blablabla"},
            {"Bathroom", "blablabla"},
            {"Bedroom", "blablabla"},
            {"Playroom", "blablabla"}

        }}


    };
    std::ofstream o(path);
    if (!o.is_open())
    {
        std::cout << "Invalid savefile path"; //throw exception later?
    }
    else
    {
        o << std::setw(4) << j << std::endl;
    }

}

void Game::load_from_json(std::string path) noexcept
{
    using json = nlohmann::json;

    std::ifstream f(path, std::ifstream::in);

    if (!f.is_open())
    {
        std::cout << "Invalid savefile path"; //throw exception later?
        return;
    }

    json j;
    f >> j;

    std::string name = j.at("Pet").at("name");
    int hunger = j.at("Pet").at("hunger");
    int bored = j.at("Pet").at("bored");
    int energy = j.at("Pet").at("energy");
    int clean = j.at("Pet").at("clean");
    int money = j.at("Pet").at("money");
    int points = j.at("Pet").at("points");
    int sleeping = j.at("Pet").at("sleeping");
    //json doens't save bools normally, but ints get casted correctly by pet's contructor anyway


    //might change so that this function returns a pet
    this->pet = Pet(name, money, points, hunger, bored, energy, clean, sleeping);

    long int t_seconds = j.at("time").at("since_epoch");
    // only sets this property when logging in, afterwards it gets set automatically in update status
    this->last_updated_status = std::chrono::system_clock::time_point {std::chrono::seconds{t_seconds}};

    update_status();

}

std::vector<std::string> Game::save_files(std::string directory_path)
{
    namespace fs = std::filesystem;

    const fs::path& path = directory_path;
    std::vector<std::string> save_files;

    for(const auto &file : fs::recursive_directory_iterator(path))
    {
        if(fs::is_regular_file(file))
        {
            save_files.push_back(file.path().stem().string());
        }
    }
    return save_files;
}

void Game::update_status() noexcept
{

    long int time_away = seconds_passed(last_updated_status);
    int ticks = time_away / TICKRATE;
    if(ticks == 0) {return;}     //every tickrate seconds status gets updated

    this->last_updated_status = std::chrono::system_clock::now();

    pet.set_bored(-ticks);
    pet.set_clean(-ticks);
    pet.set_hunger(-ticks);

    if (pet.get_sleeping() == true)
    {
        pet.set_energy(ticks);
    }
    else
    {
        pet.set_energy(-ticks);
    }
}


long int Game::seconds_passed(std::chrono::system_clock::time_point start) const noexcept
{
    std::chrono::system_clock::time_point end;

    end = std::chrono::system_clock::now();
    auto duration = std::chrono::duration_cast<std::chrono::seconds>(end-start);
    return duration.count();
}

void Game::use_item()
{
    //*current_room.use_item(pet);
}


Room2 Game::get_current_room() const noexcept
{
    return *current_room;
}

void Game::next_room()
{
    if(++current_room==rooms.end())
    {
        current_room = rooms.begin();
    }
}

void Game::prev_room()
{
    if(current_room-- ==rooms.begin())
    {
        current_room = rooms.end() - 1;
    }
}
