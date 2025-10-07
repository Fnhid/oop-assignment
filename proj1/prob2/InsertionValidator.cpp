//
// Created by 차유현 on 25. 10. 5.
//

#include "InsertionValidator.h"


// name, studentId, admissionYear, birthYear, tel, dept
bool InsertionValidator::validate(const std::vector<std::string>& line) {
  if (line[0].length() > 15) {
    std::cout << "Invalid Name: the length of name should be lower than 16.\n";
    return false;
  }
  if (line[1].length() != 10) {
    std::cout << "Invalid Student ID: it should be exactly 10 characters.\n";
    return false;
  }
  if (std::stoi(line[1].substr(0, 4)) > 2025 ||
    std::stoi(line[1].substr(0, 4)) <= 0) {
    std::cout << "Invalid Student ID: Admission year part should be between 1 and 2025.\n";
    return false;
  }
  if (line[2].length() != 4 || std::stoi(line[2]) > 2025 || std::stoi(line[2]) < 0) {
    std::cout << std::stoi(line[2]);
    std::cout << "Invalid Admission Year.\n";
    return false;
  }
  if (std::stoi(line[1].substr(0, 4)) != std::stoi(line[2])) {
    std::cout << "Admission year does not match with Student ID.";
    return false;
  }
  if (line[3].length() != 4 || std::stoi(line[3]) > 2025 || std::stoi(line[3]) < 0) {
    std::cout << "Invalid Birth Year.\n";
    return false;
  }
  if (line[4].length() > 12) {
    std::cout << "Invalid Tel: length should be less than or equal to 12.\n";
    return false;
  }
  return true;
}
