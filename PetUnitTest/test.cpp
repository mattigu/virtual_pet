#include "gtest/gtest.h"
#include "../PetLib/Pet.h"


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
}

TEST(TestConstructor, Constructor) {
  Pet pet("Cat", 50, 150, 10, 20, 30, 40);

  EXPECT_EQ(pet.get_name(), "Cat");
  EXPECT_EQ(pet.get_money(), 50);
  EXPECT_EQ(pet.get_points(), 150);
  EXPECT_EQ(pet.get_level(), 1);
  EXPECT_EQ(pet.get_hunger(), 10);
  EXPECT_EQ(pet.get_bored(), 20);
  EXPECT_EQ(pet.get_energy(), 30);
  EXPECT_EQ(pet.get_clean(), 40);
}

TEST(TestConstructor, ConstructorIncorrectMoney) {
  EXPECT_THROW(Pet pet("Cat", -10, 150, 10, 20, 30, 40), std::invalid_argument);
}

TEST(TestConstructor, ConstructorIncorrectPoints) {
  EXPECT_THROW(Pet pet("Cat", 10, -150, 10, 20, 30, 40), std::invalid_argument);
}

TEST(TestConstructor, ConstructorIncorrectHunger) {
  EXPECT_THROW(Pet pet("Cat", 10, 150, -10, 20, 30, 40), std::invalid_argument);
}

TEST(TestConstructor, ConstructorIncorrectBored) {
  EXPECT_THROW(Pet pet("Cat", 10, 150, 10, -20, 30, 40), std::invalid_argument);
}

TEST(TestConstructor, ConstructorIncorrectEnergy) {
  EXPECT_THROW(Pet pet("Cat", 10, 150, 10, 20, -30, 40), std::invalid_argument);
}

TEST(TestConstructor, ConstructorIncorrectClean) {
  EXPECT_THROW(Pet pet("Cat", 10, 150, 10, 20, 30, -40), std::invalid_argument);
}