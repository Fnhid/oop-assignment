//
// Created by 차유현 on 25. 9. 25.
//

// maintains the list of ingredients and transformation algorithm
// know how to edit these data values
// know how to interactively display itself on the output device
// know how to print itself

#pragma once
#ifndef RECIPE_H
#define RECIPE_H


#include <string>
#include <vector>
#include <memory>

#include "GlobalType.h"

class Meal; // avoid circular reference, .cpp file will include "Meal.h"

class Recipe {
  int baseServing; // it store recipes base serving and when scaled by number of people
  std::vector<std::weak_ptr<Meal>> observerMeals;
  std::string recipeName; // each recipe have a unique name
  std::vector<std::string> ingredients;
  std::vector<std::string> instructions;
  std::vector<unsigned char> imageData;


public:
  explicit Recipe();
  // block implicit declaration of default constructor

  Recipe(std::string name, int serving, std::vector<std::string> ingredients,
         std::vector<unsigned char> imageData);

  std::vector<std::string> getScaledIngredients(int targetServings) const;
  std::vector<std::string> getScaledInstructions(int targetServings) const;


  ReturnCode addMeal(std::weak_ptr<Meal> meal);
  ReturnCode removeMeal(std::weak_ptr<Meal> meal);
  ReturnCode removeMeal(const std::string& mealName);

  ReturnCode editIngredients(const std::vector<std::string>& newIngredients);
  ReturnCode editIngredients(int serving);

  ReturnCode editInstructions(const std::vector<std::string>& newInstructions);
  ReturnCode editInstructions(int serving);

  ReturnCode addIngredient(const std::string& ingredient);
  ReturnCode addInstruction(const std::string& instruction);

  void displayRecipe() const;
  void printRecipe() const;
  void displayInteractive();
  void annotateRecipe(const std::string& annotation);

  const std::string& getRecipeName() const;
  int getBaseServing() const;
  void setBaseServing(int serving);

  ~Recipe(); // notice Meal that this recipe is deleted
};

#endif //RECIPE_H