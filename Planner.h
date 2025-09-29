//
// Created by 차유현 on 25. 9. 25.
//

// permits the user to select a seq. of dates for planning
// permits the user to edit an existing plan
// associates with date object

#ifndef PLANNER_H
#define PLANNER_H


#include <string>
#include <vector>
#include <memory>
#include <map>
#include "GlobalType.h"

class Date;

class Planner {
  std::string planName;
  std::map<std::string, std::shared_ptr<Date>> planDates;
  std::vector<std::string> dateKeys;

public:
  Planner();

  ReturnCode createPlan(const std::string& planName);
  ReturnCode loadPlan();
  ReturnCode loadPlan(const std::string& fileName);
  ReturnCode savePlan() const;
  ReturnCode savePlan(const std::string& fileName) const;

  std::shared_ptr<Date> selectDate(const std::string& dateString);
  std::shared_ptr<Date> selectDate();


  ReturnCode generateGroceryItemsList() const;
  std::vector<std::string> generateGroceryList() const;


  void displayPlan() const;
  void displayDateList() const;

  const std::string& getPlanName() const;
  size_t getDateCount() const;

  std::string getStartDate() const;
  std::string getEndDate() const;
  std::vector<std::string> getAllDates() const;

  ReturnCode reviewExistingPlan();

  void printWeeklyMenu() const;

};

#endif //PLANNER_H