#pragma once
#include "../PetLib/Pet.h"
#include "../RoomLib/Rooms/Kitchen.h"
#include "../RoomLib/Rooms/Bathroom.h"
#include "../RoomLib/Rooms/Wardrobe.h"
#include "../RoomLib/Rooms/Bedroom.h"
#include "../RoomLib/Room.h"
#include <nlohmann/json.hpp>
#include <iostream>
#include <fstream>
#include <filesystem>
#include <chrono>
#include <vector>
#include <array>

// struct Room2
//     {
//         Room2(std::string name, std::vector<std::string> inventory= {"jajo", "chleb"})
//         {
//             this->name = name;
//             this->inventory = inventory;
//         }
//         std::string name;
//         std::vector<std::string> inventory;
//     };

class Game
{
private:

    std::array<Room*, 4> rooms;
    std::array<Room*, 4>::iterator current_room = rooms.begin();

    unsigned int TICKRATE = 1; //seconds
    std::string save_path;
    std::chrono::system_clock::time_point last_updated_status;

    void save_to_json(std::string path) noexcept;
    void load_from_json(std::string path) noexcept;


    void inventory_to_json(nlohmann::json& j);
    std::vector<Attribute*> inventory_from_json(nlohmann::json& j, std::string room_name);

    long int seconds_passed(std::chrono::system_clock::time_point t) const noexcept;

public:
    Pet pet;
    Game(std::string name, bool new_game = false);
    ~Game();
    Pet get_pet();
    void update_status() noexcept;
    void next_room();
    void prev_room();

    void next_item();
    void prev_item();

    Attribute* current_item();

    Room* get_current_room() const noexcept;
    void use_item();
    void buy_item(std::string name);

    static std::vector<std::string> save_files(std::string directory_path = "../savefiles");

};

