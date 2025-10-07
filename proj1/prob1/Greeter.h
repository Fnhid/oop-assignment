//
// Created by 차유현 on 25. 9. 25.
//

// init func
// browse the database of recipes
// add a new recipe
// edit | annotate a recipe
// review a plan for meals
// create a plan of meals

#ifndef GREETER_H
#define GREETER_H

#include <string>
#include <memory>
#include "GlobalType.h"

class Planner;
class Database;

class Greeter {
  std::unique_ptr<Database> database;
  std::unique_ptr<Planner> planner;


  // Greeter.iikhMain() calls this methods itself

  // with no args browse() calls every recipe (call display())
  ReturnCode browse();
  ReturnCode browse(std::string name);

  ReturnCode makePlan();
  ManagerOptions selectOptions();
  // print options to select & get input
  // & return manager class to transfer control
  // (main loops)


public:
  Greeter() = default;

  ReturnCode iikhMain();
  // entry point of my iikh program;
  // it prints initial greeting messages
  // & loops until terminate signal
  // & offer user to select options
  // & collaborates with db manager, plan manager
  // in normal case, it will return 0


};

#endif //GREETER_H