//
// Created by 차유현 on 25. 10. 4.
//

#ifndef STUDENTMANAGER_H
#define STUDENTMANAGER_H
#include <algorithm>
#include <iostream>
#include <vector>
#include <string>
#include "Student.h"
#include "InsertionValidator.h"
#include "FileHandler.h"
class StudentManager : public InsertionValidator {
  enum class SortMode: int { ByName=1, ByStudentId=2, ByBirthYear=3, ByDept=4 };
  std::vector<Student> students;
  SortMode currentSortMode;

  void sort();

public:
  explicit StudentManager(const std::vector<std::vector<std::string>>& fileInfo);
  void insert(FileHandler& f);
  void search() const;
  void setSortMode();

};
#endif //STUDENTMANAGER_H
