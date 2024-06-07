cmake_minimum_required(VERSION 3.11.0)
project(MyPet VERSION 0.1.0)


set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED True)


enable_testing()


include(FetchContent)

FetchContent_Declare(
   googletest
   GIT_REPOSITORY      https://github.com/google/googletest.git
   GIT_TAG main
)
FetchContent_MakeAvailable(googletest)


FetchContent_Declare(json URL https://github.com/nlohmann/json/releases/download/v3.11.3/json.tar.xz)
FetchContent_MakeAvailable(json)

set(SDL2_TTF_INCLUDE_DIR /usr/include/SDL2/SDL_ttf.h)
set(SDL2_TTF_LIBRARY /usr/lib/x86_64-linux-gnu/libSDL2_ttf.so)

include_directories(${SDL2_TTF_INCLUDE_DIR})
link_directories(${SDL2_TTF_LIBRARY})

find_package(SDL2 REQUIRED)
#find_package(SDL2_ttf REQUIRED)


include_directories(MyPetApp ${SDL2_INCLUDE_DIRS})

include_directories(PetLib MyPetUnitTests GameLib)

set(PROJECT_SOURCES
   PetLib/Pet.cpp
   #PetLib/Pet.h
   # GameLib/Game.cpp
   # GameLib/SDL_Game.cpp
   #GameLib/Game.h
   MyPetUnitTests/PetTests.cpp
   RoomLib/Attribute.cpp
   RoomLib/ListOfAttributes.cpp
   RoomLib/Room.cpp
   RoomLib/Rooms/Kitchen.cpp
   RoomLib/Rooms/Bathroom.cpp
   RoomLib/Rooms/Wardrobe.cpp
   RoomLib/Rooms/Playroom.cpp
   RoomLib/Rooms/Bedroom.cpp
   RoomLib/Shop.cpp
   # RoomLib/MiniGames/FoodDropGame.cpp

)

# add_executable(app main.cpp ${PROJECT_SOURCES})

add_executable(testGoogle MyPetUnitTests/PetTests.cpp ${PROJECT_SOURCES})
target_link_libraries(testGoogle PUBLIC gtest_main)
target_link_libraries(testGoogle PRIVATE nlohmann_json::nlohmann_json ${SDL2_LIBRARIES})



add_executable(main MyPetApp/MyPetApp.cpp ${PROJECT_SOURCES})
target_link_libraries(main PUBLIC gtest_main)
#target_link_libraries(main PRIVATE nlohmann_json::nlohmann_json ${SDL2_LIBRARIES} SDL2_ttf::SDL2_ttf)
target_link_libraries(main PRIVATE nlohmann_json::nlohmann_json ${SDL2_LIBRARIES} ${SDL2_TTF_LIBRARY})