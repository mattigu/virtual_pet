#pragma once
#include "../PetLib/Pet.h"
// #include "../RoomLib/Room2.h"
#include <nlohmann/json.hpp>
#include <iostream>
#include <fstream>
#include <filesystem>
#include <chrono>
#include <vector>
#include <array>

struct Room2
    {
        Room2(std::string name, std::vector<std::string> inventory= {"jajo", "chleb"})
        {
            this->name = name;
            this->inventory = inventory;
        }
        std::string name;
        std::vector<std::string> inventory;
    };

class Game
{
private:

    std::array<Room2, 4> rooms{Room2("Bedroom"), Room2("Bathroom"), Room2("Kitchen"), Room2("Playroom")};
    std::array<Room2, 4>::iterator current_room = rooms.begin();

    unsigned int TICKRATE = 1; //seconds
    std::string save_path;
    std::chrono::system_clock::time_point last_updated_status;


    void save_to_json(std::string path) const noexcept;
    void load_from_json(std::string path) noexcept;

    long int seconds_passed(std::chrono::system_clock::time_point t) const noexcept;

public:
    Pet pet;
    Game(std::string name, bool new_game = false);
    ~Game();
    Pet get_pet();
    void update_status() noexcept;
    void next_room();
    void prev_room();

    Room2 get_current_room() const noexcept;
    void use_item();

    static std::vector<std::string> save_files(std::string directory_path = "../savefiles");

};

