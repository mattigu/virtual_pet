#include "gtest/gtest.h"
#include "../PetLib/Pet.h"
#include "../RoomLib/Attribute.h"
//#include "../RoomLib/ListOfAttributes.h"
#include "../RoomLib/ListOfAttributesIterator.h"
#include "../RoomLib/Room.h"
#include "../RoomLib/Rooms/Kitchen.h"
#include "../RoomLib/Attributes/Food.h"
#include "../RoomLib/Attributes/Clothes.h"
// #include "../GameLib//Game.h"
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
    Attribute a("apple", 10, "path", 20);
    EXPECT_EQ(a.get_name(), "apple");
    EXPECT_EQ(a.get_id(), 10);
    EXPECT_EQ(a.get_path(), "path");
    EXPECT_EQ(a.get_price(), 20);

}

TEST(TestAttribute, OperatorEqaulTrue) {
    Attribute a("apple", 10, "path", 20);
    Attribute b("apple", 10, "path", 20);
    EXPECT_EQ (a==b, true);
}

TEST(TestAttribute, OperatorEqaulFalse) {
    Attribute a("apple", 10, "path", 20);
    Attribute b("apple", 11, "path", 20);
    EXPECT_EQ(a==b, false);
}

TEST(TestAttribute, Assign) {
    Attribute a("apple", 10, "path", 20);
    Attribute b("apple", 11, "path", 20);
    b = a;
    EXPECT_EQ(a==b, true);
}
}

namespace TestListOfAttributes{
TEST(TestListOfAttribute, Constructor) {
    Attribute a("apple", 10, "path", 20);
    ListOfAttributes list(a);
    EXPECT_EQ(list.get_attribute(), a);
    EXPECT_EQ(list.size(), 1);
}

TEST(TestListOfAttribute, AddFirstElement) {
    Attribute a("apple", 10, "path", 20);
    ListOfAttributes list(a);
    Attribute b("banana", 20, "path", 30);
    list.add(b);
    EXPECT_EQ(list.size(), 2);
}

TEST(TestListOfAttribute, Next) {
    Attribute a("apple", 10, "path", 20);
    ListOfAttributes list(a);
    Attribute b("banana", 20, "path", 30);
    list.add(b);
    EXPECT_EQ(list.get_attribute(), a);
    list.next();
    EXPECT_EQ(list.get_attribute(), b);
}

TEST(TestListOfAttribute, Previous) {
    Attribute a("apple", 10, "path", 20);
    ListOfAttributes list(a);
    Attribute b("banana", 20, "path", 30);
    list.add(b);
    EXPECT_EQ(list.get_attribute(), a);
    list.prev();
    EXPECT_EQ(list.get_attribute(), b);
}

TEST(TestListOfAttribute, NextThroughAllList) {
    Attribute a("apple", 10, "path", 20);
    ListOfAttributes list(a);
    Attribute b("banana", 20, "path", 30);
    Attribute m("mango", 30, "path", 40 );
    list.add(b);
    list.add(m);
    EXPECT_EQ(list.get_attribute(), a);
    list.next();
    EXPECT_EQ(list.get_attribute(), b);
    list.next();
    EXPECT_EQ(list.get_attribute(), m);
    list.next();
    EXPECT_EQ(list.get_attribute(), a);
    list.next();
    EXPECT_EQ(list.get_attribute(), b);
    list.next();
    EXPECT_EQ(list.get_attribute(), m);
}

TEST(TestListOfAttribute, PreviousThroughAllList) {
    Attribute a("apple", 10, "path", 20);
    ListOfAttributes list(a);
    Attribute b("banana", 20, "path", 30);
    Attribute m("mango", 30, "path", 40 );
    list.add(b);
    list.add(m);
    EXPECT_EQ(list.get_attribute(), a);
    list.prev();
    EXPECT_EQ(list.get_attribute(), m);
    list.prev();
    EXPECT_EQ(list.get_attribute(), b);
    list.prev();
    EXPECT_EQ(list.get_attribute(), a);
    list.prev();
    EXPECT_EQ(list.get_attribute(), m);
    list.prev();
    EXPECT_EQ(list.get_attribute(), b);
}

TEST(TestListOfAttribute, NextAndPrev) {
    Attribute a("apple", 10, "path", 20);
    ListOfAttributes list(a);
    Attribute b("banana", 20, "path", 30);
    Attribute m("mango", 30, "path", 40 );
    list.add(b);
    list.add(m);
    EXPECT_EQ(list.get_attribute(), a);
    list.next();
    EXPECT_EQ(list.get_attribute(), b);
    list.next();
    EXPECT_EQ(list.get_attribute(), m);
    list.prev();
    EXPECT_EQ(list.get_attribute(), b);
    list.prev();
    EXPECT_EQ(list.get_attribute(), a);
    list.next();
    EXPECT_EQ(list.get_attribute(), b);
}

TEST(TestListOfAttribute, Remove) {
    Attribute a("apple", 10, "path", 20);
    ListOfAttributes list(a);
    Attribute b("banana", 20, "path", 30);
    Attribute m("mango", 30, "path", 40 );
    list.add(b);
    list.add(m);
    EXPECT_EQ(list.get_attribute(), a);
    list.remove();
    EXPECT_EQ(list.get_attribute(), b);
    list.next();
    EXPECT_EQ(list.get_attribute(), m);
    list.remove();
    EXPECT_EQ(list.get_attribute(), b);
}
}

namespace TestFood{
TEST(TestFood, Constructor) {
    Food a("apple", 10, "path", 20, 30);
    EXPECT_EQ(a.get_name(), "apple");
    EXPECT_EQ(a.get_id(), 10);
    EXPECT_EQ(a.get_path(), "path");
    EXPECT_EQ(a.get_price(), 20);
    EXPECT_EQ(a.get_points(), 30);

}

TEST(TestFood, OperatorEqaulTrue) {
    Food a("apple", 10, "path", 20, 30);
    Food b("apple", 10, "path", 20, 30);
    EXPECT_EQ (a==b, true);
}

TEST(TestFood, OperatorEqaulFalse) {
    Food a("apple", 10, "path", 20, 30);
    Food b("banana", 11, "path", 20, 40);
    EXPECT_EQ(a==b, false);
}

TEST(TestFood, Assign) {
    Food a("apple", 10, "path", 20, 30);
    Food b("banana", 11, "path", 20, 40);
    b = a;
    EXPECT_EQ(a==b, true);
}
}

namespace TestClothes{
TEST(TestClothes, Constructor) {
    Clothes a("flip flops", 10, "path", 20, "shoes");
    EXPECT_EQ(a.get_name(), "flip flops");
    EXPECT_EQ(a.get_id(), 10);
    EXPECT_EQ(a.get_path(), "path");
    EXPECT_EQ(a.get_price(), 20);
    EXPECT_EQ(a.get_type(), "shoes");

}

TEST(TestClothes, OperatorEqaulTrue) {
    Clothes a("flip flops", 10, "path", 20, "shoes");
    Clothes b("flip flops", 10, "path", 20, "shoes");
    EXPECT_EQ (a==b, true);
}

TEST(TestClothes, OperatorEqaulFalse) {
    Clothes a("flip flops", 10, "path", 20, "shoes");
    Clothes b("trainers", 11, "path", 20, "shoes");
    EXPECT_EQ(a==b, false);
}

TEST(TestClothes, Assign) {
    Clothes a("flip flops", 10, "path", 20, "shoes");
    Clothes b("trainers", 11, "path", 20, "shoes");
    b = a;
    EXPECT_EQ(a==b, true);
}
}

namespace TestKitchen
{
  TEST(TestKitchen, Constructor) {
    Attribute a("apple", 10, "path", 20);
    Attribute b("banana", 20, "path", 30);
    Attribute m("mango", 30, "path", 40 );
    ListOfAttributes list(a);
    list.add(b);
    list.add(m);

    Kitchen room(list);
    EXPECT_EQ(room.get_attribute(), a);
}

  TEST(TestKitchen, Constructor2) {
    Attribute a("apple", 10, "path", 20);
    Attribute b("banana", 20, "path", 30);
    Attribute m("mango", 30, "path", 40 );
    ListOfAttributes list(a);
    list.add(b);
    list.add(m);

    Pet pet("Cat", 50, 150, 10, 20, 30, 40, false);
    EXPECT_EQ(pet.get_hunger(), 10);
    Kitchen room(list);
    //EXPECT_EQ(room.get_attribute(), a);
    room.use_special_method(pet);
    EXPECT_EQ(pet.get_hunger(), 20);
}
}

namespace TestGame{

  TEST(TestGame, next_room_general)
  {
    //placeholder room breaks build currently, since there are 2 copies
  }

}

namespace TestShop{
TEST(TestShop, ConstructorDefault) {
    Shop shop;

    EXPECT_EQ(shop.get_item()->get_name(), "apple");
    EXPECT_EQ(shop.get_item()->get_price(), 10);
    EXPECT_EQ(shop.get_item()->get_path(), "../images/items/apple.bmp");

    EXPECT_EQ(shop.size(), 1);
}

TEST(TestShop, ConstructorKitchen) {
    ListOfAttributes list(Food("apple", 1, "path", 1, 2));
    Kitchen kichen(list);
    Shop shop(kichen);

    EXPECT_EQ(shop.get_item()->get_name(), "apple");
    EXPECT_EQ(shop.get_item()->get_price(), 10);
    EXPECT_EQ(shop.get_item()->get_path(), "../images/items/apple.bmp");
    EXPECT_EQ(dynamic_cast<Food*>(shop.get_item())->get_points(), 10);

    EXPECT_EQ(shop.size(), 8);
}
}