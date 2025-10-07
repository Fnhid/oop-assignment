//
// Created by 차유현 on 25. 10. 6.
//

#include "StudentManager.h"

#include "FileHandler.h"

StudentManager::StudentManager(std::vector<std::vector<std::string>> fileInfo) {
  for (const auto& lineInfo : fileInfo) {
    if (validate(lineInfo) == false) {
      throw std::invalid_argument("Invalid file information");
    }

    students.push_back(Student::create(lineInfo));
  }

}

void StudentManager::insert(FileHandler f) {
  std::vector<std::string> tmpInfo(6);
  std::cout << "Name ? ";
  std::cin >> tmpInfo[0];
  std::cout << "Student ID (10 digits) ? ";
  std::cin >> tmpInfo[1];
  tmpInfo[2] = tmpInfo[1].substr(0, 3);
  std::cout << "Birth Year (4 digits) ?";
  std::cin >> tmpInfo[3];
  std::cout << "Department ? ";
  std::cin >> tmpInfo[4];
  std::cout << "Tel ? ";
  std::cin >> tmpInfo[5];
  if (validate(tmpInfo) == true) {
    students.push_back(Student::create(tmpInfo));
    f.write(tmpInfo);
  } else {
    std::cout << "invalid value";
  }
}


void StudentManager::search() const {

  std::cout << "- Search -\n";
  std::cout << "1. Search by name\n";
  std::cout << "2. Search by student ID (10 digits)\n";
  std::cout << "3. Search by admission year (4 digits)\n";
  std::cout << "4. Search by birth year (4 digits)\n";
  std::cout << "5. Search by department name\n";
  std::cout << "6. List All\n\n";
  std::cout << "> ";
  int sel;
  std::cin >> sel;

  std::string key;
  std::vector<std::reference_wrapper<const Student>> results;
  switch (sel) {
    case 1:
      std::cout << "name keyword? ";
      std::cin >> key;

      for (auto& s : students) {
        if (s.getName().find(key) != std::string::npos) {
          results.push_back(std::cref(s));
        }
      }

      break;
    case 2:
      std::cout << "student ID keyword? ";
      std::cin >> key;
      for (auto& s : students) {
        if (s.getStudentId().find(key) != std::string::npos) {
          results.push_back(std::cref(s));
        }
      }

      break;
    case 3:
      std::cout << "admission year keyword? ";
      std::cin >> key;
      for (auto& s : students) {
        if (s.getAdmissionYear() == key) {
          results.push_back(std::cref(s));
        }
      }

      break;
    case 4:
      std::cout << "birth year keyword? ";
      std::cin >> key;
      for (const auto& s : students) {
        if (s.getBirthYear() == key) {
          results.push_back(std::cref(s));
        }
      }


    break;
    case 5:
      std::cout << "department name keyword? ";
      std::cin >> key;
      for (const auto& s : students) {
        if (s.getDepartmentName() == key) {
          results.push_back(std::cref(s));
        }
      }
    break;
    case 6:
      std::cout << "name keyword? ";
      std::cin >> key;
      for (const auto& s : students) {
        if (s.getName() == key) {
          results.push_back(std::cref(s));
        }
      }
      break;
    default:
  }
}

void StudentManager::sort() {
  std::cout << "- Sorting Option\n";
  std::cout << "1. Sort by Name\n";
  std::cout << "2. Sort by Student ID\n";
  std::cout << "3. Sort by Birth Year\n";
  std::cout << "4. Sort by Department name\n>";

  int sel;
  std::cin >> sel;

  switch (sel) {
    case 1:
      std::sort(students.begin(), students.end(),
                [](const Student& a, const Student& b) { return a.getName() < b.getName(); });
      break;
    case 2:
      std::sort(students.begin(), students.end(),
                [](const Student& a, const Student& b) { return a.getStudentId() < b.getStudentId(); });
      break;
    case 3:
      std::sort(students.begin(), students.end(),
                [](const Student& a, const Student& b) { return a.getBirthYear() < b.getBirthYear(); });
      break;
    case 4:
      std::sort(students.begin(), students.end(),
                [](const Student& a, const Student& b) { return a.getDepartmentName() < b.getDepartmentName(); });
      break;
    default:
      break;
  }

}