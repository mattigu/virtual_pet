#include "gtest/gtest.h"
#include "../PetLib/Pet.h"
#include "../RoomLib/Attribute.h"
#include "../RoomLib/ListOfAttributes.h"
#include "../RoomLib/Room.h"
#include "../RoomLib/Rooms/Kitchen.h"
#include "../RoomLib/Rooms/Bathroom.h"
#include "../RoomLib/Rooms/Wardrobe.h"
// #include "../RoomLib/Rooms/Playroom.h"
#include "../RoomLib/Rooms/Bedroom.h"
#include "../GameLib//Game.h"
#include "../RoomLib/Shop.h"
#include "../RoomLib/MiniGames/FoodDropGame.h"
/*
namespace PetTests{
TEST(TestConstructor, DefaultConstructor) {
  Pet pet;

  EXPECT_EQ(pet.get_name(), "MyPet");
  EXPECT_EQ(pet.get_money(), 0);
  EXPECT_EQ(pet.get_points(), 0);
  EXPECT_EQ(pet.get_level(), 0);
  EXPECT_EQ(pet.get_hunger(), 0);
  EXPECT_EQ(pet.get_bored(), 0);
  EXPECT_EQ(pet.get_energy(), 0);
  EXPECT_EQ(pet.get_clean(), 0);
  EXPECT_FALSE(pet.get_sleeping());
}

TEST(TestConstructor, Constructor) {
  Pet pet("Cat", 50, 150, 10, 20, 30, 40, true);

  EXPECT_EQ(pet.get_name(), "Cat");
  EXPECT_EQ(pet.get_money(), 50);
  EXPECT_EQ(pet.get_points(), 150);
  EXPECT_EQ(pet.get_level(), 1);
  EXPECT_EQ(pet.get_hunger(), 10);
  EXPECT_EQ(pet.get_bored(), 20);
  EXPECT_EQ(pet.get_energy(), 30);
  EXPECT_EQ(pet.get_clean(), 40);
  EXPECT_TRUE(pet.get_sleeping());
}

TEST(TestConstructor, ConstructorIncorrectMoney) {
  EXPECT_THROW(Pet pet("Cat", -10, 150, 10, 20, 30, 40, true), std::invalid_argument);
}

TEST(TestConstructor, ConstructorIncorrectPoints) {
  EXPECT_THROW(Pet pet("Cat", 10, -150, 10, 20, 30, 40, true), std::invalid_argument);
}

TEST(TestConstructor, ConstructorIncorrectHunger) {
  EXPECT_THROW(Pet pet("Cat", 10, 150, -10, 20, 30, 40, true), std::invalid_argument);
}

TEST(TestConstructor, ConstructorIncorrectBored) {
  EXPECT_THROW(Pet pet("Cat", 10, 150, 10, -20, 30, 40, true), std::invalid_argument);
}

TEST(TestConstructor, ConstructorIncorrectEnergy) {
  EXPECT_THROW(Pet pet("Cat", 10, 150, 10, 20, -30, 40, true), std::invalid_argument);
}

TEST(TestConstructor, ConstructorIncorrectClean) {
  EXPECT_THROW(Pet pet("Cat", 10, 150, 10, 20, 30, -40, true), std::invalid_argument);
}

TEST(TestSetters, IncreaseMoney) {
  Pet pet("Cat", 50, 150, 10, 20, 30, 40, false);
  EXPECT_EQ(pet.get_money(), 50);
  pet.set_money(50);
  EXPECT_EQ(pet.get_money(), 100);
}

TEST(TestSetters, DecreaseMoney) {
  Pet pet("Cat", 50, 150, 10, 20, 30, 40, false);
  EXPECT_EQ(pet.get_money(), 50);
  pet.set_money(-50);
  EXPECT_EQ(pet.get_money(), 0);
}

TEST(TestSetters, DecreaseMoneyIncorrectData) {
  Pet pet("Cat", 50, 150, 10, 20, 30, 40, false);
  EXPECT_EQ(pet.get_money(), 50);
  EXPECT_THROW(pet.set_money(-100), std::invalid_argument);
}

TEST(TestSetters, IncreasePoints) {
  Pet pet("Cat", 50, 150, 10, 20, 30, 40, false);
  EXPECT_EQ(pet.get_points(), 150);
  EXPECT_EQ(pet.get_level(), 1);
  pet.increase_points(50);
  EXPECT_EQ(pet.get_points(), 200);
  EXPECT_EQ(pet.get_level(), 2);
}

TEST(TestSetters, IncreaseHunger) {
  Pet pet("Cat", 50, 150, 10, 20, 30, 40, false);
  EXPECT_EQ(pet.get_hunger(), 10);
  pet.set_hunger(50);
  EXPECT_EQ(pet.get_hunger(), 60);
  pet.set_hunger(50);
  EXPECT_EQ(pet.get_hunger(), 100);
}

TEST(TestSetters, DecreaseHunger) {
  Pet pet("Cat", 50, 150, 50, 20, 30, 40, false);
  EXPECT_EQ(pet.get_hunger(), 50);
  pet.set_hunger(-40);
  EXPECT_EQ(pet.get_hunger(), 10);
  pet.set_hunger(-30);
  EXPECT_EQ(pet.get_hunger(), 0);
}

TEST(TestSetters, IncreaseBored) {
  Pet pet("Cat", 50, 150, 10, 20, 30, 40, false);
  EXPECT_EQ(pet.get_bored(), 20);
  pet.set_bored(50);
  EXPECT_EQ(pet.get_bored(), 70);
  pet.set_bored(50);
  EXPECT_EQ(pet.get_bored(), 100);
}

TEST(TestSetters, DecreaseBored) {
  Pet pet("Cat", 50, 150, 10, 40, 30, 40, false);
  EXPECT_EQ(pet.get_bored(), 40);
  pet.set_bored(-30);
  EXPECT_EQ(pet.get_bored(), 10);
  pet.set_bored(-20);
  EXPECT_EQ(pet.get_bored(), 0);
}

TEST(TestSetters, IncreaseEnergy) {
  Pet pet("Cat", 50, 150, 10, 20, 30, 40, false);
  EXPECT_EQ(pet.get_energy(), 30);
  pet.set_energy(50);
  EXPECT_EQ(pet.get_energy(), 80);
  pet.set_energy(50);
  EXPECT_EQ(pet.get_energy(), 100);
}

TEST(TestSetters, DecreaseEnergy) {
  Pet pet("Cat", 50, 150, 10, 20, 40, 40, false);
  EXPECT_EQ(pet.get_energy(), 40);
  pet.set_energy(-30);
  EXPECT_EQ(pet.get_energy(), 10);
  pet.set_energy(-20);
  EXPECT_EQ(pet.get_energy(), 0);
}

TEST(TestSetters, IncreaseClean) {
  Pet pet("Cat", 50, 150, 10, 20, 30, 40, false);
  EXPECT_EQ(pet.get_clean(), 40);
  pet.set_clean(50);
  EXPECT_EQ(pet.get_clean(), 90);
  pet.set_clean(50);
  EXPECT_EQ(pet.get_clean(), 100);
}

TEST(TestSetters, DecreaseClean) {
  Pet pet("Cat", 50, 150, 10, 20, 30, 40, false);
  EXPECT_EQ(pet.get_clean(), 40);
  pet.set_clean(-30);
  EXPECT_EQ(pet.get_clean(), 10);
  pet.set_clean(-20);
  EXPECT_EQ(pet.get_clean(), 0);
}

TEST(TestSetters, SetSleeping) {
  Pet pet("Cat", 50, 150, 10, 20, 30, 40, false);
  EXPECT_EQ(pet.get_sleeping(), false);
  pet.set_sleeping(true);
  EXPECT_EQ(pet.get_sleeping(), true);
}
}

namespace TestAttribute{
TEST(TestAttribute, Constructor) {
    Attribute a("apple", 20, 30);
    EXPECT_EQ(a.get_name(), "apple");
    EXPECT_EQ(a.get_price(), 20);
    EXPECT_EQ(a.get_points(), 30);

}

TEST(TestAttribute, OperatorEqaulTrue) {
    Attribute a("apple", 20, 30);
    Attribute b("apple", 20, 30);
    EXPECT_EQ (a==b, true);
}

TEST(TestAttribute, OperatorEqaulFalse) {
    Attribute a("apple", 20, 30);
    Attribute b("banana", 20, 30);
    EXPECT_EQ(a==b, false);
}

TEST(TestAttribute, Assign) {
    Attribute a("apple", 20, 30);
    Attribute b("banana", 20, 30);
    b = a;
    EXPECT_EQ(a==b, true);
}
}
*/
namespace TestListOfAttributes{
TEST(TestListOfAttribute, Constructor) {
    Attribute* a_ptr = new Attribute("apple", 20, 30);
    std::vector<Attribute*> vec;
    vec.push_back(a_ptr);
    ListOfAttributes list(vec);

    EXPECT_EQ(list.get_pointer(), a_ptr);
    EXPECT_EQ(list.get_attribute(), *a_ptr);
    EXPECT_EQ(list.size(), 1);
}
//
//test konstuktora bez arg
//


TEST(TestListOfAttribute, AddElement) {
    Attribute* a_ptr = new Attribute("apple", 20, 30);
    std::vector<Attribute*> vec;
    vec.push_back(a_ptr);
    ListOfAttributes list(vec);
    EXPECT_EQ(list.size(), 1);

    Attribute* b_ptr = new Attribute("banana", 30, 40);
    list.add(b_ptr);
    EXPECT_EQ(list.size(), 2);
}


TEST(TestListOfAttribute, Next) {
    Attribute* a_ptr = new Attribute("apple", 20, 30);
    std::vector<Attribute*> vec = {a_ptr};
    ListOfAttributes list(vec);
    EXPECT_EQ(list.size(), 1);

    Attribute* b_ptr = new Attribute("banana", 30, 40);
    list.add(b_ptr);

    EXPECT_EQ(list.get_pointer(), a_ptr);
    list.next();
    EXPECT_EQ(list.get_pointer(), b_ptr);
}


TEST(TestListOfAttribute, Previous) {
    Attribute* a_ptr = new Attribute("apple", 20, 30);
    std::vector<Attribute*> vec = {a_ptr};
    ListOfAttributes list(vec);
    EXPECT_EQ(list.size(), 1);

    Attribute* b_ptr = new Attribute("banana", 30, 40);
    list.add(b_ptr);

    EXPECT_EQ(list.get_pointer(), a_ptr);
    list.next();
    EXPECT_EQ(list.get_pointer(), b_ptr);
    list.prev();
    EXPECT_EQ(list.get_pointer(), a_ptr);
}

TEST(TestListOfAttribute, NextThroughAllList) {
    Attribute* a_ptr = new Attribute("apple", 20, 30);
    Attribute* b_ptr = new Attribute("banana", 30, 40);
    Attribute* m_ptr = new Attribute ("mango", 10, 40);
    std::vector<Attribute*> vec = {a_ptr, b_ptr, m_ptr};
    ListOfAttributes list(vec);

    EXPECT_EQ(list.get_pointer(), a_ptr);
    list.next();
    EXPECT_EQ(list.get_pointer(), b_ptr);
    list.next();
    EXPECT_EQ(list.get_pointer(), m_ptr);
    list.next();
    EXPECT_EQ(list.get_pointer(), a_ptr);
    list.next();
    EXPECT_EQ(list.get_pointer(), b_ptr);
    list.next();
    EXPECT_EQ(list.get_pointer(), m_ptr);
    list.next();
    EXPECT_EQ(list.get_pointer(), a_ptr);
    list.next();
    EXPECT_EQ(list.get_pointer(), b_ptr);
}

TEST(TestListOfAttribute, PreviousThroughAllList) {
    Attribute* a_ptr = new Attribute("apple", 20, 30);
    Attribute* b_ptr = new Attribute("banana", 30, 40);
    Attribute* m_ptr = new Attribute ("mango", 10, 40);
    std::vector<Attribute*> vec = {a_ptr, b_ptr, m_ptr};
    ListOfAttributes list(vec);

    EXPECT_EQ(list.get_pointer(), a_ptr);
    list.prev();
    EXPECT_EQ(list.get_pointer(), m_ptr);
    list.prev();
    EXPECT_EQ(list.get_pointer(), b_ptr);
    list.prev();
    EXPECT_EQ(list.get_pointer(), a_ptr);
    list.prev();
    EXPECT_EQ(list.get_pointer(), m_ptr);
    list.prev();
    EXPECT_EQ(list.get_pointer(), b_ptr);
    list.prev();
    EXPECT_EQ(list.get_pointer(), a_ptr);
    list.prev();
    EXPECT_EQ(list.get_pointer(), m_ptr);
}

TEST(TestListOfAttribute, NextAndPrev) {
    Attribute* a_ptr = new Attribute("apple", 20, 30);
    Attribute* b_ptr = new Attribute("banana", 30, 40);
    Attribute* m_ptr = new Attribute ("mango", 10, 40);
    std::vector<Attribute*> vec = {a_ptr, b_ptr, m_ptr};
    ListOfAttributes list(vec);

    EXPECT_EQ(list.get_pointer(), a_ptr);
    list.prev();
    EXPECT_EQ(list.get_pointer(), m_ptr);
    list.next();
    EXPECT_EQ(list.get_pointer(), a_ptr);
    list.next();
    EXPECT_EQ(list.get_pointer(), b_ptr);
    list.next();
    EXPECT_EQ(list.get_pointer(), m_ptr);
    list.next();
    EXPECT_EQ(list.get_pointer(), a_ptr);
    list.next();
    EXPECT_EQ(list.get_pointer(), b_ptr);
    list.prev();
    EXPECT_EQ(list.get_pointer(), a_ptr);
}

TEST(TestListOfAttribute, Remove) {
    Attribute* a_ptr = new Attribute("apple", 20, 30);
    Attribute* b_ptr = new Attribute("banana", 30, 40);
    Attribute* m_ptr = new Attribute ("mango", 10, 40);
    std::vector<Attribute*> vec = {a_ptr, b_ptr, m_ptr};
    ListOfAttributes list(vec);

    EXPECT_EQ(list.get_pointer(), a_ptr);
    list.remove();
    EXPECT_EQ(list.get_pointer(), b_ptr);
    list.next();
    EXPECT_EQ(list.get_pointer(), m_ptr);
    list.remove();
    EXPECT_EQ(list.get_pointer(), b_ptr);
}

}

namespace TestKitchen
{
  TEST(TestKitchen, Constructor) {
    //items read from json
    Attribute*banana = new Attribute("banana", 20, 15);
    Attribute*egg = new Attribute("egg", 30, 30);
    Pet pet;

    std::vector<Attribute*> inventory{banana, egg};//this will be created from json using game

//debugger certified(improve the test)
    Kitchen kitchen(inventory);
    kitchen.use_attribute(pet);
    EXPECT_EQ(pet.get_hunger(), 15);

    kitchen.use_attribute(pet);
    EXPECT_EQ(pet.get_hunger(), 45);
}

// TEST(TestKitchen, Constructor2) {
//     Attribute a("apple", 20, 30);
//     Attribute b("banana", 30, 40);
//     Attribute m("mango", 10, 40);
//     ListOfAttributes list(a);
//     list.add(b);
//     list.add(m);

//     Pet pet("Cat", 50, 150, 10, 20, 30, 40, false);
//     EXPECT_EQ(pet.get_hunger(), 10);
//     Kitchen room(list);
//     //EXPECT_EQ(room.get_attribute(), a);
//     room.use_attribute(pet);
//     EXPECT_EQ(pet.get_hunger(), 40);
// }
}

namespace TestBathroom{
  TEST(TestBathroom, Constructor)
  {
    Attribute*soap = new Attribute("soap", 20, 15);
    Attribute*shampoo = new Attribute("shampoo", 30, 30);
    Pet pet;

    std::vector<Attribute*> inventory{soap, shampoo};//this will be created from json using game


//debugger certified(improve the test)
    Bathroom bathroom(inventory);
    bathroom.use_attribute(pet);
    EXPECT_EQ(pet.get_clean(), 15);

    bathroom.use_attribute(pet);
    EXPECT_EQ(pet.get_clean(), 45);
  }
}

namespace TestWardrobe{

  TEST(TestWardrobe, Constructor) {
    Attribute*dress = new Attribute("dress", 20, 15);
    Attribute*skirt = new Attribute("skirt", 30, 30);
    Pet pet("Cat", 50, 150, 10, 20, 30, 40, false);

    std::vector<Attribute*> inventory{dress, skirt};
    Wardrobe wardrobe(inventory);
    EXPECT_EQ(wardrobe.get_attribute_pointer(), dress);
  }

  TEST(TestWardrobe, DressPet) {

    //items read from json
    Attribute*dress = new Attribute("dress", 20, 15);
    Attribute*skirt = new Attribute("skirt", 30, 30);
    Pet pet("Cat", 50, 150, 10, 20, 30, 40, false);

    std::vector<Attribute*> inventory{dress, skirt};//this will be created from json using game

// YOU CAN IMPROVE THE TEST, I CHECKED WITH THE DEBUGGER
    Wardrobe wardrobe(inventory);
    wardrobe.use_attribute(pet);
    EXPECT_EQ(pet.get_clothes(), *dress);

    wardrobe.use_attribute(pet);
    EXPECT_EQ(pet.get_clothes(), *skirt);
}
  TEST(TestWardrobe, DressPetFewTimes) {
    Attribute*dress = new Attribute("dress", 20, 15);
    Attribute*skirt = new Attribute("skirt", 30, 30);
    Pet pet("Cat", 50, 150, 10, 20, 30, 40, false);

    std::vector<Attribute*> inventory{dress, skirt};
    Wardrobe wardrobe(inventory);
    EXPECT_EQ(wardrobe.get_attribute_pointer(), dress);

    wardrobe.use_attribute(pet);
    EXPECT_EQ(pet.get_clothes(), *dress);
    EXPECT_EQ(wardrobe.get_attribute_pointer(), skirt);

    wardrobe.use_attribute(pet);
    EXPECT_EQ(pet.get_clothes(), *skirt);
    EXPECT_EQ(wardrobe.get_attribute_pointer(), dress);

    wardrobe.use_attribute(pet);
    EXPECT_EQ(pet.get_clothes(), *dress);
    EXPECT_EQ(wardrobe.get_attribute_pointer(), skirt);

    wardrobe.use_attribute(pet);
    EXPECT_EQ(pet.get_clothes(), *skirt);
    EXPECT_EQ(wardrobe.get_attribute_pointer(), dress);
  }

  TEST(TestWardrobe, DressPetChoosenAttribute) {
    Attribute*dress = new Attribute("dress", 20, 15);
    Attribute*skirt = new Attribute("skirt", 30, 30);
    Attribute*shoes = new Attribute("shoes", 25, 20);
    Attribute*hat = new Attribute("hat", 10, 10);
    Pet pet("Cat", 50, 150, 10, 20, 30, 40, false);

    std::vector<Attribute*> inventory{dress, skirt, shoes, hat};
    Wardrobe wardrobe(inventory);
    EXPECT_EQ(wardrobe.get_attribute_pointer(), dress);
    wardrobe.next();
    EXPECT_EQ(wardrobe.get_attribute_pointer(), skirt);

    wardrobe.use_attribute(pet);
    EXPECT_EQ(pet.get_clothes(), *skirt);

    EXPECT_EQ(wardrobe.get_attribute_pointer(), shoes);
    wardrobe.use_attribute(pet);
    EXPECT_EQ(pet.get_clothes(), *shoes);
    EXPECT_EQ(wardrobe.get_attribute_pointer(), hat);

    wardrobe.prev();
    EXPECT_EQ(wardrobe.get_attribute_pointer(), dress);
    wardrobe.prev();
    EXPECT_EQ(wardrobe.get_attribute_pointer(), skirt);

    wardrobe.use_attribute(pet);
    EXPECT_EQ(pet.get_clothes(), *skirt);
  }

  TEST(TestWardrobe, DressPetOnlyOneAttribute) {
    Attribute*dress = new Attribute("dress", 20, 15);
    Pet pet("Cat", 50, 150, 10, 20, 30, 40, false);

    std::vector<Attribute*> inventory{dress};
    Wardrobe wardrobe(inventory);
    EXPECT_EQ(wardrobe.get_attribute_pointer(), dress);

    wardrobe.next();
    EXPECT_EQ(wardrobe.get_attribute_pointer(), dress);

    wardrobe.prev();
    EXPECT_EQ(wardrobe.get_attribute_pointer(), dress);

    wardrobe.use_attribute(pet);
    EXPECT_EQ(pet.get_clothes(), *dress);

    wardrobe.next();
    //EXPECT_EQ(wardrobe.get_attribute_pointer(), nullptr);
    // zwraca error że size 0 czyli jest git

    // wardrobe.use_attribute(pet);
    // EXPECT_EQ(pet.get_clothes(), *dress);

  }

}

// namespace TestPlayroom{
//   TEST(TestPlayroom, Constructor)
//   {
//     Attribute*falling_fruits = new Attribute("fallingfruits", 0, 20);
//     Pet pet;

//     std::vector<Attribute*> inventory{falling_fruits};//this will be created from json using game

//     EXPECT_EQ(pet.get_bored(), 0);
// //debugger certified(improve the test)
//     Playroom playroom(inventory);
//     playroom.use_attribute(pet);
//     EXPECT_EQ(pet.get_bored(), 20);
//     //pamiętać aby w game po uruchomieniu gry zrobić set_status

//     playroom.use_attribute(pet);
//     EXPECT_EQ(pet.get_bored(), 40);
//   }


namespace TestBedroom{
  TEST(TestBedroom, Constructor)
  {
    Attribute*eyeband = new Attribute("eyeband", 0, 0);
    Pet pet;
    EXPECT_EQ(pet.get_sleeping(), false);
    std::vector<Attribute*> inventory{eyeband};//this will be created from json using game

//debugger certified(improve the test)
    Bedroom bedroom(inventory);
    bedroom.use_attribute(pet);
    EXPECT_EQ(pet.get_sleeping(), true);

    bedroom.use_attribute(pet);
    EXPECT_EQ(pet.get_sleeping(), false);
  }

}

namespace TestPlayroom{
  TEST(TestPlayroom, Constructor)
  {
    Attribute*falling_fruits = new Attribute("fallingfruits", 0, 20);
    Pet pet;

    std::vector<Attribute*> inventory{falling_fruits};//this will be created from json using game

    EXPECT_EQ(pet.get_bored(), 0);
//debugger certified(improve the test)
    Playroom playroom(inventory);
    playroom.use_attribute(pet);
    EXPECT_EQ(pet.get_bored(), 20);
    //pamiętać aby w game po uruchomieniu gry zrobić set_status

    playroom.use_attribute(pet);
    EXPECT_EQ(pet.get_bored(), 40);
  }

}

namespace TestBedroom{
  TEST(TestBedroom, Constructor)
  {
    Attribute*eyeband = new Attribute("eyeband", 0, 0);
    Pet pet;
    EXPECT_EQ(pet.get_sleeping(), false);
    std::vector<Attribute*> inventory{eyeband};//this will be created from json using game

//debugger certified(improve the test)
    Bedroom bedroom(inventory);
    bedroom.use_attribute(pet);
    EXPECT_EQ(pet.get_sleeping(), true);

    bedroom.use_attribute(pet);
    EXPECT_EQ(pet.get_sleeping(), false);
  }

}

namespace TestGame{

//   TEST(TestGame, next_room_general)
//   {
//     //placeholder room breaks build currently, since there are 2 copies
//   }

// }

// namespace TestShop{

// TEST(TestShop, ConstructorKitchen) {
//     ListOfAttributes list(Attribute("apple", 1, 2));
//     Kitchen kichen(list);
//     Shop shop("Kitchen");

//     EXPECT_EQ(shop.get_item("apple")->get_name(), "apple");
//     EXPECT_EQ(shop.get_item("apple")->get_price(), 15);
//     EXPECT_EQ(shop.get_item("apple")->get_points(), 10);

//     EXPECT_EQ(shop.size(), 8);
// }

// TEST(TestShop, ConstructorBathroom) {
//     ListOfAttributes list(Attribute("apple", 1, 2));
//     Bathroom bathroom(list);
//     Shop shop("Bathroom");

//     EXPECT_EQ(shop.get_item("blue_soap")->get_name(), "blue soap");
//     EXPECT_EQ(shop.get_item("blue_soap")->get_price(), 20);
//     EXPECT_EQ(shop.get_item("blue_soap")->get_points(), 25);

//     EXPECT_EQ(shop.size(), 8);
// }

// TEST(TestShop, ConstructorWardrobe) {
//     ListOfAttributes list(Attribute("apple", 1, 2));
//     Wardrobe wardrobe(list);
//     Shop shop("Wardrobe");

//     EXPECT_EQ(shop.get_item("dress")->get_name(), "dress");
//     EXPECT_EQ(shop.get_item("dress")->get_price(), 20);
//     EXPECT_EQ(shop.get_item("dress")->get_points(), 15);

//     EXPECT_EQ(shop.size(), 8);
// }

// TEST(TestShop, ConstructorCopy) {
//     ListOfAttributes list(Attribute("apple", 1, 2));
//     Kitchen kichen(list);
//     Shop shop("Kitchen");
//     Shop shop2;
//     shop2 = shop;

//     EXPECT_EQ(shop2.get_item("apple")->get_name(), "apple");
//     EXPECT_EQ(shop2.get_item("apple")->get_price(), 15);
//     EXPECT_EQ(shop2.get_item("apple")->get_points(), 10);

//     EXPECT_EQ(shop2.size(), 8);
// }

// TEST(TestShop, BuyApple) {
//     ListOfAttributes list(Attribute("apple", 1, 2));
//     Pet pet("cat", 100, 10, 10, 10, 10, 10, 0);
//     Kitchen kichen(list);
//     Shop shop("Kitchen");
//     EXPECT_EQ(pet.get_money(), 100);
//     Attribute* item = shop.buy_item(pet, "apple");
//     EXPECT_EQ(item->get_name(), "apple");
//     EXPECT_EQ(item->get_price(), 15);
//     EXPECT_EQ(item->get_points(), 10);
//     EXPECT_EQ(pet.get_money(), 85);
// }

// TEST(TestShop, BuyMilkshake) {
//     ListOfAttributes list(Attribute("apple", 1, 2));
//     Pet pet("cat", 100, 10, 10, 10, 10, 10, 0);
//     Kitchen kichen(list);
//     Shop shop("Kitchen");
//     EXPECT_EQ(pet.get_money(), 100);
//     Attribute* item = shop.buy_item(pet, "milkshake");
//     EXPECT_EQ(item->get_name(), "milkshake");
//     EXPECT_EQ(item->get_price(), 10);
//     EXPECT_EQ(item->get_points(), 10);
//     EXPECT_EQ(pet.get_money(), 90);
// }
}

namespace TestShopInRoom{
// TEST(TestShopInRoom, ConstructorKitchen) {
//     ListOfAttributes list(Attribute("apple", 1, 2));
//     Kitchen kitchen(list);
//     //Shop shop("Kitchen");
//     //EXPECT_EQ(shop.get_item("apple")->get_name(), "apple");

//     EXPECT_EQ(kitchen.shop.get_item("apple")->get_name(), "apple");
//     EXPECT_EQ(kitchen.shop.get_item("apple")->get_price(), 15);
//     EXPECT_EQ(kitchen.shop.get_item("apple")->get_points(), 10);

//     EXPECT_EQ(kitchen.shop.size(), 8);
// }

// TEST(TestShopInRoom, ConstructorBathroom) {
//     ListOfAttributes list(Attribute("apple", 1, 2));
//     Bathroom bathroom(list);
//     //Shop shop("Bathroom");

//     EXPECT_EQ(bathroom.shop.get_item("blue_soap")->get_name(), "blue soap");
//     EXPECT_EQ(bathroom.shop.get_item("blue_soap")->get_price(), 20);
//     EXPECT_EQ(bathroom.shop.get_item("blue_soap")->get_points(), 25);

//     EXPECT_EQ(bathroom.shop.size(), 8);
// }

// TEST(TestShopInRoom, ConstructorWardrobe) {
//     ListOfAttributes list(Attribute("apple", 1, 2));
//     Wardrobe wardrobe(list);
//     //Shop shop("Wardrobe");

//     EXPECT_EQ(wardrobe.shop.get_item("dress")->get_name(), "dress");
//     EXPECT_EQ(wardrobe.shop.get_item("dress")->get_price(), 20);
//     EXPECT_EQ(wardrobe.shop.get_item("dress")->get_points(), 15);

//     EXPECT_EQ(wardrobe.shop.size(), 8);
// }

// TEST(TestShopInRoom, BuyApple) {
//     Attribute apple ("apple", 1, 2);
//     ListOfAttributes list(apple);
//     Pet pet("cat", 100, 10, 10, 10, 10, 10, 0);
//     Kitchen kitchen(list);


//     EXPECT_EQ(pet.get_money(), 100);
//     kitchen.buy_attribute(pet, "apple");
//     EXPECT_EQ(pet.get_money(), 85);
//     EXPECT_EQ(kitchen.get_attribute(), apple);
//     kitchen.next();
//     Attribute apple2("apple", 15, 10);
//     EXPECT_EQ(kitchen.get_attribute(), apple2);
// }

// TEST(TestShopInRoom, BuyMilkshake) {
//     Attribute apple ("apple", 1, 2);
//     ListOfAttributes list(apple);
//     Pet pet("cat", 100, 10, 10, 10, 10, 10, 0);
//     Kitchen kitchen(list);

//     kitchen.buy_attribute(pet, "milkshake");
//     EXPECT_EQ(pet.get_money(), 90);
//     EXPECT_EQ(kitchen.get_attribute(), apple);
//     kitchen.next();
//     Attribute mshake("milkshake", 10, 10);
//     EXPECT_EQ(kitchen.get_attribute(), mshake);
// }
}


namespace TestFoodDropGame{

TEST(TestFoodDropGame, Constructor){
    FoodDropGame game;
    EXPECT_EQ(game.get_money(), 0);
    EXPECT_EQ(game.get_game_state(), "new food generated");
}

TEST(TestFoodDropGame, ValidFoodName) {
    FoodDropGame game;
    game.set_food();
    std::string curr_food = game.get_curr_food_name();
    std::vector<std::string> valid_foods = {"apple", "banana", "pizza", "ice_cream", "donut", "burger", "milkshake", "cake"};
    EXPECT_NE(std::find(valid_foods.begin(), valid_foods.end(), curr_food), valid_foods.end());
}

TEST(TestFoodDropGame, ValidFoodPosition) {
    FoodDropGame game;
    game.set_food();
    int curr_food_pos = game.get_food_x_pos();
    EXPECT_GE(curr_food_pos, 5);
    EXPECT_LE(curr_food_pos, 774);
}

TEST(TestFoodDropGame, CheckPositionGameOver) {
    FoodDropGame game;
    game.check_positions(10, 30);
    EXPECT_EQ(game.get_game_state(), "game over");
}

TEST(TestFoodDropGame, FoodAbovePet) {
    FoodDropGame game;
    game.check_positions(10, 40);
    EXPECT_EQ(game.get_game_state(), "no change");
}

TEST(TestFoodDropGame, FoodNextToPet) {
    FoodDropGame game;
    game.set_food_x_pos(70);
    game.check_positions(10, 35);
    EXPECT_EQ(game.get_game_state(), "no change");
}

TEST(TestFoodDropGame, CatchFoodLeft) {
    FoodDropGame game;
    game.set_food_x_pos(15);
    game.check_positions(40, 35);
    EXPECT_EQ(game.get_game_state(), "new food generated");
    EXPECT_EQ(game.get_money(), 1);
}

TEST(TestFoodDropGame, CatchFoodRight) {
    FoodDropGame game;
    game.set_food_x_pos(60);
    game.check_positions(20, 35);
    EXPECT_EQ(game.get_game_state(), "new food generated");
    EXPECT_EQ(game.get_money(), 1);
}
}
