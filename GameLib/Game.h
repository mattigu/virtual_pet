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
    int money = 0;
    const int TICKRATE = 60;

public:
    Game();
    void save_to_json(std::string path);
    void load_from_json(std::string path);
    std::vector<std::string> save_files(std::string directory_path = "../savefiles");
    void decrement_status(std::chrono::system_clock::time_point last_time_online);
    long int seconds_passed(std::chrono::time_point<std::chrono::system_clock> t) const;
};

