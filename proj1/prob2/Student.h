//
// Created by 차유현 on 25. 10. 4.
//

#ifndef STUDENT_H
#define STUDENT_H
#include <string>
#include <stdexcept>
#include "InsertionValidator.h"


class Student : public InsertionValidator {
  std::string name;
  std::string studentId;
  std::string admissionYear;
  std::string birthYear;
  std::string tel;
  std::string departmentName;
  explicit Student(const std::vector<std::string>& fileLineInfo);
  Student(std::string& name, std::string& studentId, std::string& admissionYear,
          std::string& birthYear, std::string& departmentName, std::string& tel);


public:
  static Student create(const std::vector<std::string>& fileLineInfo);

  [[ nodiscard ]] const std::string& getName() const;
  [[ nodiscard ]] const std::string& getStudentId() const;
  [[ nodiscard ]] const std::string& getAdmissionYear() const;
  [[ nodiscard ]] const std::string& getBirthYear() const;
  [[ nodiscard ]] const std::string& getTel() const;
  [[ nodiscard ]] const std::string& getDepartmentName() const;

};
#endif //STUDENT_H
