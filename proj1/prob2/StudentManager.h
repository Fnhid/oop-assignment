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
  std::vector<Student> students;

public:
  StudentManager(std::vector<std::vector<std::string>> fileInfo);
  void insert(FileHandler& f);
  void search() const;
  void sort();

};
#endif //STUDENTMANAGER_H
