//
// Created by 차유현 on 25. 9. 25.
//

// can edit specific meals
// can annotate info about dates
// can print out grocery list for entire set of meals

#ifndef DATE_H
#define DATE_H
#include <vector>
#include <memory>
#include "Meal.h"

class Date
{
    int year;
    int month;
    int day;

    std::vector<std::unique_ptr<Meal>> meals;
    std::vector<std::string> annotations;

public:
    Date(int year, int month, int day): year(year), month(month), day(day) {}

    void displayAndEdit();

};

#endif //DATE_H
