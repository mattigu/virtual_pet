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


Game::Game()
{

}

    // needs to be checked outside if savefile exists so that it doesn't overwrite
void Game::save_to_json(std::string path)
{
    using json = nlohmann::json;
    auto time_point_now = std::chrono::high_resolution_clock::now();
    // fill out later when getters are ready
    json j = {
        {"Pet", {
            {"hunger", 31},
            {"bored", 50}
        }},
        {"money", money},
        {"time", time_point_now}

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
    using json = nlohmann::json;
    // this needs other classes to work obv
    std::ifstream f(path, std::ifstream::in);

    if (!f.is_open())
    {
        std::cout << "Invalid savefile path"; //throw exception later?
        return;
    }

    json j;
    f >> j;
    long int t_seconds = j.at("time").at("since_epoch"); // printing tests

    std::chrono::system_clock::time_point last_time_online{std::chrono::seconds{t_seconds}};

    decrement_status(last_time_online);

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


void Game::decrement_status(std::chrono::system_clock::time_point last_time_online)
{
    //might take current action as argument to change weights(sleeping -> no decrease in being tired)


     // every tickrate seconds status gets updated
    //some tickrate const
    long int time_away = seconds_passed(last_time_online);
    int ticks = time_away / TICKRATE;

    //pet.decrease_status(ticks*weight)

}


long int Game::seconds_passed(std::chrono::time_point<std::chrono::system_clock> start) const
{
    std::chrono::time_point<std::chrono::system_clock> end;

    end = std::chrono::system_clock::now();
    auto duration = std::chrono::duration_cast<std::chrono::seconds>(end-start);
    return duration.count();
}