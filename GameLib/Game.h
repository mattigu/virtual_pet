#pragma once
#include "../PetLib/Pet.h"
#include "../RoomLib/Room.h"
#include <nlohmann/json.hpp>
#include <iostream>
#include <fstream>
#include <filesystem>
#include <chrono>
#include <vector>



class Game
{
private: //testing with pet only for now
    Pet pet;
    // rooms in the future
    const unsigned int TICKRATE = 60;
    std::string save_path;

    void save_to_json(std::string path);
    void load_from_json(std::string path);
    void update_status(std::chrono::system_clock::time_point last_time_online);
    long int seconds_passed(std::chrono::system_clock::time_point t) const;

public:
    Game(std::string name, bool new_game = false);
    ~Game();
    Pet get_pet();

    static std::vector<std::string> save_files(std::string directory_path = "../savefiles");

};

