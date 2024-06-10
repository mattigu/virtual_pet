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

void Game::inventory_to_json(nlohmann::json& j)
{
    using json = nlohmann::json;

    for(auto room: rooms)
    {
        std::string room_name = room->get_name();
        for(auto it = room->items_begin_it(); it != room->items_end_it(); ++it)
        {
            json temp = {{"name", (*it)->get_name()}, {"price", (*it)->get_price()}, {"points", (*it)->get_points()}};
            j["Rooms"][room_name].push_back(temp);
        }
    }
}

std::vector<Attribute*> Game::inventory_from_json(nlohmann::json& j, std::string room_name)
{
    std::vector<Attribute*> items;
    for(auto &i : j["Rooms"][room_name].items())
    {
        std::string name = i.value().at("name");
        int price = i.value().at("price");
        int points = i.value().at("points");
        items.push_back(new Attribute(name, price, points));
    }
    return items;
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
    for(auto room: rooms)
    {
        delete room;
    }

}


Pet Game::get_pet()
{
    return pet;
}

void Game::save_to_json(std::string path) noexcept
{
    using json = nlohmann::json;
    auto time_point_now = std::chrono::system_clock::now();

    //pet clothes
    std::string clothes_name = "none";
    if(pet.get_clothes_ptr() != nullptr)
    {
        clothes_name = pet.get_clothes().get_name();
    }

    json j = {
        {"Pet", {
            {"name", pet.get_name()},
            {"hunger", pet.get_hunger()},
            {"bored", pet.get_bored()},
            {"energy", pet.get_energy()},
            {"clean", pet.get_clean()},
            {"money", pet.get_money()},
            {"points", pet.get_points()},
            {"sleeping", pet.get_sleeping()},
            {"clothes", clothes_name}

        }},
        {"time", time_point_now},
        {"Rooms", { //placeholder
            {"Kitchen", {}},
            {"Bathroom", {}},
            {"Bedroom", {}},
            {"Wardrobe", {}}

        }}
    };
    //loads current items into slots above
    inventory_to_json(j);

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
    std::string clothes_name = j.at("Pet").at("clothes");

    Attribute* clothes = nullptr;
    if(clothes_name != "none")
    {
        clothes = new Attribute(clothes_name, 0, 0);
    }

    //json doens't save bools normally, but ints get casted correctly by pet's contructor anyway

    //might change so that this function returns a pet
    this->pet = Pet(name, money, points, hunger, bored, energy, clean, sleeping, clothes);

    //example
    Attribute* egg = new Attribute("jajo", 20, 15);
    Attribute* egg2 = new Attribute("jajo", 20, 30);
    Attribute* soap = new Attribute("mydło", 20, 15);
    Attribute* lamp = new Attribute("lampa", 20, 15);
    Attribute* ribbon = new Attribute("ribbon", 20, 20);

    std::vector<Attribute*> bedroom_items(inventory_from_json(j, "Bedroom"));
    std::vector<Attribute*> bathroom_items(inventory_from_json(j, "Bathroom"));
    // std::vector<Attribute*> kitchen_items{egg, egg2};
    std::vector<Attribute*> kitchen_items(inventory_from_json(j, "Kitchen"));
    std::vector<Attribute*> wardrobe_items(inventory_from_json(j, "Wardrobe"));

    Bedroom*bedroom = new Bedroom(bedroom_items);
    Bathroom*bathroom = new Bathroom(bathroom_items);
    Kitchen*kitchen = new Kitchen(kitchen_items);
    Wardrobe*wardrobe = new Wardrobe(wardrobe_items);


    rooms = std::array<Room*, 4> {bedroom, bathroom, kitchen, wardrobe};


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
    if(current_item() != nullptr)
    {
        (*current_room)->use_attribute(pet);
    }
}


Room* Game::get_current_room() const noexcept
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

void Game::next_item()
{
    (*current_room)->next();
}

void Game::prev_item()
{
    (*current_room)->prev();
}

Attribute* Game::current_item()
{
    return ((*current_room)->get_attribute_pointer());
}

void Game::buy_item(std::string name)
{
    get_current_room()->buy_attribute(pet, name);
}