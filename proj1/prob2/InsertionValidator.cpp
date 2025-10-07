//
// Created by 차유현 on 25. 10. 5.
//

#include "InsertionValidator.h"

// name, studentId, admissionYear, birthYear, tel, dept

bool InsertionValidator::validate(const std::vector<std::string>& line) const {

  if (line[0].length() > 15) return false;

  if (line[1].length() != 10) return false;

  if (std::stoi(line[1].substr(0,3)) >2025 || std::stoi(line[1].substr(0,3)) <= 0) return false;

  if (line[2].length() != 4 || std::stoi(line[2]) > 2025 || std::stoi(line[2]) < 0) return false;
  if (line[3].length() != 4 || std::stoi(line[3]) > 2025 || std::stoi(line[3]) < 0) return false;
  if (line[4].length() > 12) return false;
    return true;

}
