//
// Created by 차유현 on 25. 9. 25.
//

// holds info bout a single meal
// allows user to interact with the recipe database to select indiv recipes for meals
// user sets number of people to be present at meal, recipes are automatically scaled
// can produce grocery list for entire meal, by combining grocery lists from indiv. scaled recipes

#pragma once

#ifndef MEAL_H
#define MEAL_H
#include <vector>
#include <memory>

class Recipe; // avoid circular reference, .cpp file will include "Recipe.h"

class Meal {
  std::string mealName;
  std::vector<std::shared_ptr<Recipe>> recipes;

public:
  explicit Meal(const std::string& name);
  ~Meal(); // delete it's pointer from every linked recipes

  void addRecipe(std::shared_ptr<Recipe> recipe);
  void removeRecipe(std::shared_ptr<Recipe> recipe);
  void removeRecipe(const std::string& recipeName);

  void displayMeal();
  void printMealInformation() const;

  std::string& getName();
  std::vector<std::string> getGroceryItems(int servings) const;


  void onRecipeDestroyed(Recipe* recipe);
  // when remove recipe from meal, it will notify this action to that recipe
};

#endif //MEAL_H