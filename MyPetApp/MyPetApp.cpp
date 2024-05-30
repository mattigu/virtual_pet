// MyPetApp.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

#include <iostream>
#include <Game.h>
#include <SDL.h>

int main()
{
    std::cout << "Hello World!\n";
    Game a;

    // unimportant tests
    // a.save_to_json("../savefiles/save0.json");
    a.load_from_json("../savefiles/save0.json");


    // choosing savefiles will look like this
    unsigned int idx = 0;
    for(const auto i: a.save_files("../savefiles"))
    {
        ++idx;
        std::cout << idx << ". " << i << std::endl;
    }

    // chosen path will be "..dir/ + chosen savefile"



    //SDL2 ONLY BELOW
    bool quit = false;
    SDL_Event event;

    SDL_Init(SDL_INIT_VIDEO);

    SDL_Window * screen = SDL_CreateWindow("My SDL Empty Window",
        SDL_WINDOWPOS_UNDEFINED, SDL_WINDOWPOS_UNDEFINED, 640, 480, 0);

    while (!quit)
    {
        SDL_WaitEvent(&event);

        switch (event.type)
        {
            case SDL_QUIT:
                quit = true;
                break;
        }
    }

    SDL_Quit();

    return 0;
}

// Run program: Ctrl + F5 or Debug > Start Without Debugging menu
// Debug program: F5 or Debug > Start Debugging menu

// Tips for Getting Started:
//   1. Use the Solution Explorer window to add/manage files
//   2. Use the Team Explorer window to connect to source control
//   3. Use the Output window to see build output and other messages
//   4. Use the Error List window to view errors
//   5. Go to Project > Add New Item to create new code files, or Project > Add Existing Item to add existing code files to the project
//   6. In the future, to open this project again, go to File > Open > Project and select the .sln file
