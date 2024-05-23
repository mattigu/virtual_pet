#pragma once
#include "../PetLib/Pet.h"
#include "../RoomLib/Room.h"
#include <nlohmann/json.hpp>
#include <iostream>
#include <fstream>
#include <filesystem>



class Game
{
private: //testing with pet only for now
    Pet pet;
    int money = 0;

public:
    Game();
    void save_to_json(std::string path);
    void load_from_json(std::string path);
    std::vector<std::string> save_files(std::string directory_path = "../savefiles");
};

