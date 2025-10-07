//
// Created by 차유현 on 25. 10. 4.
//

#ifndef STUDENT_H
#define STUDENT_H
#include <string>
#include <stdexcept>
#include "InsertionValidator.h"


class Student : public InsertionValidator {
  const std::string name;
  const std::string studentId;
  const std::string admissionYear;
  const std::string birthYear;
  const std::string tel;
  const std::string departmentName;
  Student(const std::vector<std::string>& fileLineInfo);
  Student(const std::string& name, const std::string& studentId, const std::string& admissionYear,
          const std::string& birthYear, const std::string& departmentName, const std::string& tel);


public:
  static Student create(const std::vector<std::string>& fileLineInfo);

  const std::string& getName() const;
  const std::string& getStudentId() const;
  const std::string& getAdmissionYear() const;
  const std::string& getBirthYear() const;
  const std::string& getTel() const;
  const std::string& getDepartmentName() const;

};
#endif //STUDENT_H
