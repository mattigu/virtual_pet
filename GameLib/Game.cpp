#include "Game.h"

using json = nlohmann::json;


Game::Game()
{

}

    // needs to be checked outside if savefile exists so that it doesn't overwrite
void Game::save_to_json(std::string path)
{
    // fill out later when getters are ready
    json j = {
        {"Pet", {
            {"hunger", 31},
            {"bored", 50}
        }},
        {"money", money}

    };
    std::ofstream o(path);
    if (!o.is_open())
    {
        std::cout << "Invalid savefile path"; //throw exception later?
    }
    else
    {
        o << std::setw(4) << j << std::endl;
        //o.close(); apparently closing is done automatically
    }

}


void Game::load_from_json(std::string path)
{
    // this needs other classes to work obv
    std::ifstream f(path, std::ifstream::in);

    if (!f.is_open())
    {
        std::cout << "Invalid savefile path"; //throw exception later?
        return;
    }

    json j;
    f >> j;
    std::cout << j; // printing tests


    //once setters are ready assign new values with the j.at as below
    //std::cout << j.at("money");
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
            save_files.push_back(file.path().filename().string());
        }
    }

    return save_files;
}