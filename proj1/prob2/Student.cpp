//
// Created by 차유현 on 25. 10. 5.
//


#include "Student.h"


// private constructor
Student::Student(const std::vector<std::string>& fileLineInfo)
  : name(fileLineInfo[0]),
    studentId(fileLineInfo[1]),
    admissionYear(fileLineInfo[2]),
    birthYear(fileLineInfo[3]),
    tel(fileLineInfo[4]),
    departmentName(fileLineInfo[5]) {}

Student::Student(const std::string& name, const std::string& studentId, const std::string& admissionYear,
                 const std::string& birthYear, const std::string& departmentName, const std::string& tel)
  : name(name),
    studentId(studentId),
    admissionYear(admissionYear),
    birthYear(birthYear),
    tel(tel),
    departmentName(departmentName) {}

// public factory function (validate input value and return private constructor)

Student Student::create(const std::vector<std::string>& fileLineInfo) {
  if (!InsertionValidator::validate(fileLineInfo)) {
    throw std::invalid_argument("Invalid student information");
  }
  return Student(fileLineInfo);
}


const std::string& Student::getName() const { return name; }
const std::string& Student::getStudentId() const { return studentId; }
const std::string& Student::getAdmissionYear() const { return admissionYear; }
const std::string& Student::getBirthYear() const { return birthYear; }
const std::string& Student::getTel() const { return tel; }
const std::string& Student::getDepartmentName() const { return departmentName; }