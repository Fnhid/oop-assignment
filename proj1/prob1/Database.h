//
// Created by 차유현 on 25. 9. 25.
//

// maintain the database of recipes
// allows the user to browse the database
// permit the user to edit or annotate an existing recipe
// permit the user to add a new recipe

#ifndef DATABASE_H
#define DATABASE_H

#include <string>
#include <vector>
#include <memory>
#include "../../GlobalType.h"


class Recipe; // avoid circular reference

class Database {
  std::vector<std::shared_ptr<Recipe>> recipes;

public:
  Database();

  std::shared_ptr<Recipe> searchRecipe();

  // display every recipe stored in vector
  void display() const;
  void display(std::string name) const;

  // in 'noargs method' case,
  // it will show every recipe name so that user can choose which recipe to handle

  ReturnCode edit();
  ReturnCode edit(std::string name);

  ReturnCode add();
  ReturnCode add(std::string name);

  ReturnCode remove();
  ReturnCode remove(std::string name);

};
#endif //DATABASE_H