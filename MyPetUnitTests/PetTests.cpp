#include "gtest/gtest.h"
#include "../PetLib/Pet.h"
#include "../RoomLib/Attribute.h"
#include "../RoomLib/ListOfAttributes.h"
#include "../RoomLib/Room.h"
#include "../RoomLib/Rooms/Kitchen.h"
#include "../RoomLib/Rooms/Bathroom.h"
#include "../RoomLib/Rooms/Wardrobe.h"
#include "../RoomLib/Rooms/Bedroom.h"
#include "../GameLib//Game.h"
#include "../RoomLib/Shop.h"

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

namespace TestListOfAttributes{
TEST(TestListOfAttribute, Constructor) {
    Attribute* a_ptr = new Attribute("apple", 20, 30);
    std::vector<Attribute*> vec;
    vec.push_back(a_ptr);
    ListOfAttributes list(vec);

    EXPECT_EQ(list.get_pointer(), a_ptr);
    EXPECT_EQ(list.size(), 1);
}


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
  TEST(TestKitchen, ConstuctorEmpty) {
    Pet pet;
    std::vector<Attribute*> inventory{};
    Kitchen kitchen(inventory);

    // EXPECT_THROW(kitchen.get_attribute_pointer(), std::out_of_range);
}

  TEST(TestKitchen, Constuctor) {
    Attribute*banana = new Attribute("banana", 20, 15);
    Attribute*egg = new Attribute("egg", 30, 30);
    Pet pet;
    std::vector<Attribute*> inventory{banana, egg};
    Kitchen kitchen(inventory);

    EXPECT_EQ(kitchen.get_attribute_pointer(), banana);
}

  TEST(TestKitchen, ChooseAttribute) {
    Attribute*banana = new Attribute("banana", 20, 15);
    Attribute*egg = new Attribute("egg", 30, 30);
    Pet pet;
    std::vector<Attribute*> inventory{banana, egg};
    Kitchen kitchen(inventory);

    EXPECT_EQ(kitchen.get_attribute_pointer(), banana);
    kitchen.next();
    EXPECT_EQ(kitchen.get_attribute_pointer(), egg);
    kitchen.next();
    EXPECT_EQ(kitchen.get_attribute_pointer(), banana);
    kitchen.prev();
    EXPECT_EQ(kitchen.get_attribute_pointer(), egg);
}

  TEST(TestKitchen, FeedPet) {
    //items read from json
    Attribute*banana = new Attribute("banana", 20, 15);
    Attribute*egg = new Attribute("egg", 30, 30);
    Pet pet;
    std::vector<Attribute*> inventory{banana, egg};//this will be created from json using game

  //debugger certified
    Kitchen kitchen(inventory);
    kitchen.use_attribute(pet);
    EXPECT_EQ(pet.get_hunger(), 15);

    kitchen.use_attribute(pet);
    EXPECT_EQ(pet.get_hunger(), 45);
}

  TEST(TestKitchen, AddItem) {
    //items read from json
    Pet pet;
    std::vector<Attribute*> inventory{};//this will be created from json using game
    Kitchen kitchen(inventory);

    // EXPECT_THROW(kitchen.get_attribute_pointer(), std::out_of_range);
    Attribute*banana = new Attribute("banana", 20, 15);
    kitchen.add_item(banana);
    EXPECT_EQ(kitchen.get_attribute_pointer(), banana);
    kitchen.next();
    EXPECT_EQ(kitchen.get_attribute_pointer(), banana);
}

  TEST(TestKitchen, RemoveItem) {
    //items read from json
    Pet pet;
    std::vector<Attribute*> inventory{};//this will be created from json using game
    Kitchen kitchen(inventory);

    // EXPECT_THROW(kitchen.get_attribute_pointer(), std::out_of_range);
    Attribute*banana = new Attribute("banana", 20, 15);
    kitchen.add_item(banana);
    EXPECT_EQ(kitchen.get_attribute_pointer(), banana);

    kitchen.remove_attribute();
    // EXPECT_THROW(kitchen.get_attribute_pointer(), std::out_of_range);
}

//   TEST(TestKitchen, RemoveItemFromEmptyList) {
//     Pet pet;
//     std::vector<Attribute*> inventory{};
//     Kitchen kitchen(inventory);

//     EXPECT_THROW(kitchen.get_attribute_pointer(), std::out_of_range);
//     // EXPECT_THROW(kitchen.remove_attribute(), std::out_of_range);
// }

  TEST(TestKitchen, AddAndRemoveMoreItems) {
    Pet pet;
    std::vector<Attribute*> inventory{};
    Kitchen kitchen(inventory);

    // EXPECT_THROW(kitchen.get_attribute_pointer(), std::out_of_range);

    Attribute*banana = new Attribute("banana", 20, 15);
    Attribute*egg = new Attribute("egg", 10, 10);
    Attribute*apple = new Attribute("apple", 30, 15);

    kitchen.add_item(banana);
    EXPECT_EQ(kitchen.get_attribute_pointer(), banana);

    kitchen.add_item(egg);
    kitchen.next();
    EXPECT_EQ(kitchen.get_attribute_pointer(), egg);


    kitchen.add_item(apple);
    kitchen.next();
    EXPECT_EQ(kitchen.get_attribute_pointer(), apple);

    kitchen.remove_attribute();
    EXPECT_EQ(kitchen.get_attribute_pointer(), egg);

    kitchen.prev();
    EXPECT_EQ(kitchen.get_attribute_pointer(), banana);
    kitchen.remove_attribute();
    EXPECT_EQ(kitchen.get_attribute_pointer(), egg);
}

  TEST(TestKitchen, UseMethodFeedPet) {
    Pet pet;
    Attribute*banana = new Attribute("banana", 20, 15);
    Attribute*egg = new Attribute("egg", 10, 10);
    Attribute*apple = new Attribute("apple", 30, 15);
    std::vector<Attribute*> inventory{banana, egg, apple};
    Kitchen kitchen(inventory);

    EXPECT_EQ(pet.get_hunger(), 0);
    EXPECT_EQ(kitchen.get_attribute_pointer(), banana);

    kitchen.use_attribute(pet);
    EXPECT_EQ(pet.get_hunger(), 15);
    EXPECT_EQ(kitchen.get_attribute_pointer(), egg);

    kitchen.prev();
    EXPECT_EQ(kitchen.get_attribute_pointer(), apple);
    kitchen.use_attribute(pet);
    EXPECT_EQ(pet.get_hunger(), 30);
    EXPECT_EQ(kitchen.get_attribute_pointer(), egg);
}

  TEST(TestKitchen, UseMethodEmptyInventory) {
    Pet pet;
    std::vector<Attribute*> inventory{};
    Kitchen kitchen(inventory);

    // EXPECT_THROW(kitchen.get_attribute_pointer(), std::out_of_range);
    // EXPECT_THROW(kitchen.use_attribute(pet), std::out_of_range);
}

}

namespace TestBathroom{
  TEST(TestBathroom, ConstuctorEmpty) {
    Pet pet;
    std::vector<Attribute*> inventory{};
    Bathroom bathroom(inventory);

    // EXPECT_THROW(bathroom.get_attribute_pointer(), std::out_of_range);
}

  TEST(TestBathroom, Constuctor) {
    Attribute*white_soap = new Attribute("white soap", 15, 10);
    Pet pet;
    std::vector<Attribute*> inventory{white_soap};
    Bathroom bathroom(inventory);

    EXPECT_EQ(bathroom.get_attribute_pointer(), white_soap);
}

  TEST(TestBathroom, UseMethodCleanPet) {
    Pet pet;
    Attribute*red_soap= new Attribute("red soap", 25, 20);
    Attribute*orange_soap= new Attribute("orange soap", 10, 10);
    std::vector<Attribute*> inventory{red_soap, orange_soap};
    Bathroom bathroom(inventory);

    EXPECT_EQ(pet.get_clean(), 0);
    EXPECT_EQ(bathroom.get_attribute_pointer(), red_soap);

    bathroom.use_attribute(pet);
    EXPECT_EQ(pet.get_clean(), 20);
    EXPECT_EQ(bathroom.get_attribute_pointer(), orange_soap);

    bathroom.use_attribute(pet);
    EXPECT_EQ(pet.get_clean(), 30);
    // EXPECT_THROW(bathroom.use_attribute(pet), std::out_of_range);
}

  TEST(TestBathroom, UseMethodEmptyInventory) {
    Pet pet;
    std::vector<Attribute*> inventory{};
    Kitchen bathroom(inventory);

    // EXPECT_THROW(bathroom.get_attribute_pointer(), std::out_of_range);
    // EXPECT_THROW(bathroom.use_attribute(pet), std::out_of_range);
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
  }

}

namespace TestBedroom{
  TEST(TestBedroom, Constructor)
  {
    Attribute*lamp = new Attribute("lamp", 0, 0);
    //there will always be lamp
    Pet pet;
    EXPECT_EQ(pet.get_sleeping(), false);
    std::vector<Attribute*> inventory{lamp};//this will be created from json using game
    Bedroom bedroom(inventory);

    EXPECT_EQ(bedroom.get_attribute_pointer(), lamp);
  }

    TEST(TestBedroom, UseMethodSleep)
  {
    Attribute*lamp = new Attribute("lamp", 0, 0);
    Pet pet;
    EXPECT_EQ(pet.get_sleeping(), false);
    std::vector<Attribute*> inventory{lamp};//this will be created from json using game
    Bedroom bedroom(inventory);

    EXPECT_EQ(bedroom.get_attribute_pointer(), lamp);

    bedroom.use_attribute(pet);
    EXPECT_EQ(pet.get_sleeping(), true);
    EXPECT_EQ(bedroom.get_attribute_pointer(), lamp);

    bedroom.use_attribute(pet);
    EXPECT_EQ(pet.get_sleeping(), false);
    EXPECT_EQ(bedroom.get_attribute_pointer(), lamp);
  }
}

namespace TestGame{

  TEST(TestGame, next_room_general)
  {
    //placeholder room breaks build currently, since there are 2 copies
  }

}

namespace TestShop{

TEST(TestShop, ConstructorKitchen) {
    Shop shop("Kitchen");

    EXPECT_EQ(shop.get_item("apple")->get_name(), "apple");
    EXPECT_EQ(shop.get_item("apple")->get_price(), 15);
    EXPECT_EQ(shop.get_item("apple")->get_points(), 10);

    EXPECT_EQ(shop.size(), 8);
}

TEST(TestShop, ConstructorBathroom) {
    Shop shop("Bathroom");

    EXPECT_EQ(shop.get_item("blue soap")->get_name(), "blue soap");
    EXPECT_EQ(shop.get_item("blue soap")->get_price(), 20);
    EXPECT_EQ(shop.get_item("blue soap")->get_points(), 25);

    EXPECT_EQ(shop.size(), 8);
}

TEST(TestShop, ConstructorWardrobe) {
    Shop shop("Wardrobe");

    EXPECT_EQ(shop.get_item("dress")->get_name(), "dress");
    EXPECT_EQ(shop.get_item("dress")->get_price(), 20);
    EXPECT_EQ(shop.get_item("dress")->get_points(), 15);

    EXPECT_EQ(shop.size(), 8);
}

TEST(TestShop, BuyApple) {
    Pet pet("cat", 100, 10, 10, 10, 10, 10, 0);
    Shop shop("Kitchen");
    EXPECT_EQ(pet.get_money(), 100);
    Attribute* item = shop.buy_item(pet, "apple");
    EXPECT_EQ(item->get_name(), "apple");
    EXPECT_EQ(item->get_price(), 15);
    EXPECT_EQ(item->get_points(), 10);
    EXPECT_EQ(pet.get_money(), 85);
}

TEST(TestShop, BuyMilkshake) {
    Pet pet("cat", 100, 10, 10, 10, 10, 10, 0);
    Shop shop("Kitchen");
    EXPECT_EQ(pet.get_money(), 100);
    Attribute* item = shop.buy_item(pet, "cake");
    EXPECT_EQ(item->get_name(), "cake");
    EXPECT_EQ(item->get_price(), 25);
    EXPECT_EQ(item->get_points(), 20);
    EXPECT_EQ(pet.get_money(), 75);
}

TEST(TestShop, BuySoap) {
    Pet pet("cat", 100, 10, 10, 10, 10, 10, 0);
    Shop shop("Bathroom");
    EXPECT_EQ(pet.get_money(), 100);
    Attribute* item = shop.buy_item(pet, "red soap");
    EXPECT_EQ(item->get_name(), "red soap");
    EXPECT_EQ(item->get_price(), 25);
    EXPECT_EQ(item->get_points(), 20);
    EXPECT_EQ(pet.get_money(), 75);
}

TEST(TestShop, BuyHat) {
    Pet pet("cat", 100, 10, 10, 10, 10, 10, 0);
    Shop shop("Wardrobe");
    EXPECT_EQ(pet.get_money(), 100);
    Attribute* item = shop.buy_item(pet, "hat");
    EXPECT_EQ(item->get_name(), "hat");
    EXPECT_EQ(item->get_price(), 10);
    EXPECT_EQ(item->get_points(), 10);
    EXPECT_EQ(pet.get_money(), 90);
}
}

namespace TestShopInRoom{
TEST(TestShopInRoom, ConstructorKitchenEmptyInventory) {
    std::vector<Attribute*> inventory{};
    Kitchen kitchen(inventory);
    EXPECT_EQ(kitchen.shop.get_item("banana")->get_name(), "banana");
    EXPECT_EQ(kitchen.shop.get_item("banana")->get_price(), 20);
    EXPECT_EQ(kitchen.shop.get_item("banana")->get_points(), 15);

    //bo w konstruktorze shop jest tworzonych 8 obiektów
    EXPECT_EQ(kitchen.shop.size(), 8);
}

TEST(TestShopInRoom, ConstructorBathroom) {
    std::vector<Attribute*> inventory{};
    Bathroom bathroom(inventory);

    EXPECT_EQ(bathroom.shop.get_item("blue soap")->get_name(), "blue soap");
    EXPECT_EQ(bathroom.shop.get_item("blue soap")->get_price(), 20);
    EXPECT_EQ(bathroom.shop.get_item("blue soap")->get_points(), 25);

    EXPECT_EQ(bathroom.shop.size(), 8);
}

TEST(TestShopInRoom, ConstructorWardrobe) {
    std::vector<Attribute*> inventory{};
    Wardrobe wardrobe(inventory);

    EXPECT_EQ(wardrobe.shop.get_item("dress")->get_name(), "dress");
    EXPECT_EQ(wardrobe.shop.get_item("dress")->get_price(), 20);
    EXPECT_EQ(wardrobe.shop.get_item("dress")->get_points(), 15);

    EXPECT_EQ(wardrobe.shop.size(), 8);
}

TEST(TestShopInRoom, BuyOneAttributeKitchen) {
    Attribute*banana = new Attribute("banana", 20, 15);
    Pet pet("cat", 100, 10, 10, 10, 10, 10, 0);

    std::vector<Attribute*> inventory{};
    Kitchen kitchen(inventory);
    EXPECT_EQ(kitchen.shop.size(), 8);

    EXPECT_EQ(pet.get_money(), 100);
    kitchen.buy_attribute(pet, "banana");
    EXPECT_EQ(pet.get_money(), 80);

    EXPECT_EQ(*(kitchen.get_attribute_pointer()), *banana);
}


TEST(TestShopInRoom, BuyMoreAttributesKitchen) {
    Attribute*banana = new Attribute("banana", 20, 15);
    Attribute*apple = new Attribute("apple", 15, 10);
    Pet pet("cat", 100, 10, 10, 10, 10, 10, 0);

    std::vector<Attribute*> inventory{};
    Kitchen kitchen(inventory);
    EXPECT_EQ(kitchen.shop.size(), 8);

    EXPECT_EQ(pet.get_money(), 100);
    kitchen.buy_attribute(pet, "banana");
    EXPECT_EQ(pet.get_money(), 80);
    kitchen.buy_attribute(pet, "apple");
    EXPECT_EQ(pet.get_money(), 65);
    kitchen.buy_attribute(pet, "apple");
    EXPECT_EQ(pet.get_money(), 50);
    EXPECT_EQ(*(kitchen.get_attribute_pointer()), *banana);
    kitchen.next();
    EXPECT_EQ(*(kitchen.get_attribute_pointer()), *apple);
    kitchen.next();
    EXPECT_EQ(*(kitchen.get_attribute_pointer()), *apple);
}


TEST(TestShopInRoom, BuyOneAttributeBathroom) {
    Attribute*red_soap= new Attribute("red soap", 25, 20);
    Pet pet("cat", 100, 10, 10, 10, 10, 10, 0);

    std::vector<Attribute*> inventory{};
    Bathroom bathroom(inventory);
    EXPECT_EQ(bathroom.shop.size(), 8);

    EXPECT_EQ(pet.get_money(), 100);
    bathroom.buy_attribute(pet, "red soap");
    EXPECT_EQ(pet.get_money(), 75);

    EXPECT_EQ(*(bathroom.get_attribute_pointer()), *red_soap);
}


TEST(TestShopInRoom, BuyMoreAttributesBathroom) {
    Attribute*red_soap= new Attribute("red soap", 25, 20);
    Attribute*orange_soap= new Attribute("orange soap", 10, 10);
    Pet pet("cat", 100, 10, 10, 10, 10, 10, 0);

    std::vector<Attribute*> inventory{};
    Bathroom bathroom(inventory);
    EXPECT_EQ(bathroom.shop.size(), 8);

    EXPECT_EQ(pet.get_money(), 100);
    bathroom.buy_attribute(pet, "orange soap");
    EXPECT_EQ(pet.get_money(), 90);
    bathroom.buy_attribute(pet, "red soap");
    EXPECT_EQ(pet.get_money(), 65);
    bathroom.buy_attribute(pet, "orange soap");
    EXPECT_EQ(pet.get_money(), 55);
    EXPECT_EQ(*(bathroom.get_attribute_pointer()), *orange_soap);
    bathroom.next();
    EXPECT_EQ(*(bathroom.get_attribute_pointer()), *red_soap);
    bathroom.next();
    EXPECT_EQ(*(bathroom.get_attribute_pointer()), *orange_soap);
    bathroom.next();
    EXPECT_EQ(*(bathroom.get_attribute_pointer()), *orange_soap);
    bathroom.next();
    EXPECT_EQ(*(bathroom.get_attribute_pointer()), *red_soap);
}

TEST(TestShopInRoom, BuyAttributeNotInShop) {
    Pet pet("cat", 100, 10, 10, 10, 10, 10, 0);

    std::vector<Attribute*> inventory{};
    Bathroom bathroom(inventory);
    EXPECT_EQ(bathroom.shop.size(), 8);

    EXPECT_EQ(pet.get_money(), 100);
    EXPECT_THROW(bathroom.buy_attribute(pet, "apple"), std::invalid_argument);
    EXPECT_EQ(pet.get_money(), 100);
}

TEST(TestShopInRoom, BuyAttributeAndUse) {
    Attribute*banana = new Attribute("banana", 20, 15);
    Pet pet("cat", 100, 10, 10, 10, 10, 10, 0);

    std::vector<Attribute*> inventory{};
    Kitchen kitchen(inventory);
    EXPECT_EQ(kitchen.shop.size(), 8);

    EXPECT_EQ(pet.get_money(), 100);
    kitchen.buy_attribute(pet, "banana");
    EXPECT_EQ(pet.get_money(), 80);

    EXPECT_EQ(*(kitchen.get_attribute_pointer()), *banana);
    EXPECT_EQ(pet.get_hunger(), 10);
    kitchen.use_attribute(pet);
    EXPECT_EQ(pet.get_hunger(), 25);

    // EXPECT_THROW(kitchen.use_attribute(pet), std::out_of_range);
}


}

// namespace TestFoodDropGame{

// TEST(TestFoodDropGame, Constructor){
//     FoodDropGame game;
//     EXPECT_EQ(game.get_money(), 0);
//     EXPECT_EQ(game.get_game_state(), "new food generated");
// }

// TEST(TestFoodDropGame, ValidFoodName) {
//     FoodDropGame game;
//     game.set_food();
//     std::string curr_food = game.get_curr_food_name();
//     std::vector<std::string> valid_foods = {"apple", "banana", "pizza", "ice_cream", "donut", "burger", "milkshake", "cake"};
//     EXPECT_NE(std::find(valid_foods.begin(), valid_foods.end(), curr_food), valid_foods.end());
// }

// TEST(TestFoodDropGame, ValidFoodPosition) {
//     FoodDropGame game;
//     game.set_food();
//     int curr_food_pos = game.get_food_x_pos();
//     EXPECT_GE(curr_food_pos, 5);
//     EXPECT_LE(curr_food_pos, 774);
// }

// TEST(TestFoodDropGame, CheckPositionGameOver) {
//     FoodDropGame game;
//     game.check_positions(10, 30);
//     EXPECT_EQ(game.get_game_state(), "game over");
// }

// TEST(TestFoodDropGame, FoodAbovePet) {
//     FoodDropGame game;
//     game.check_positions(10, 40);
//     EXPECT_EQ(game.get_game_state(), "no change");
// }

// TEST(TestFoodDropGame, FoodNextToPet) {
//     FoodDropGame game;
//     game.set_food_x_pos(70);
//     game.check_positions(10, 35);
//     EXPECT_EQ(game.get_game_state(), "no change");
// }

// TEST(TestFoodDropGame, CatchFoodLeft) {
//     FoodDropGame game;
//     game.set_food_x_pos(15);
//     game.check_positions(40, 35);
//     EXPECT_EQ(game.get_game_state(), "new food generated");
//     EXPECT_EQ(game.get_money(), 1);
// }

// TEST(TestFoodDropGame, CatchFoodRight) {
//     FoodDropGame game;
//     game.set_food_x_pos(60);
//     game.check_positions(20, 35);
//     EXPECT_EQ(game.get_game_state(), "new food generated");
//     EXPECT_EQ(game.get_money(), 1);
// }
// }
