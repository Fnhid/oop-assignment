//
// Created by 차유현 on 25. 10. 4.
//
#include "a.h"

#include "FileHandler.h"
#include "StudentManager.h"


int main(int argc, char** argv) {
  if (argc != 2) {
    std::cout << "usage: a.exe "<< std::endl;
    return 1;
  }


  FileHandler f(argv[1]);

  StudentManager sManager(f.load());

  int select;
  while (1) {
    menu();
    std::cin >> select;
    switch (select) {
      case 1:
        sManager.insert();
        break;
      case 2:

        break;
      case 3:

        break;

      case 4:
        return 0;

      default:

    }
  }

}

void menu() {
  // std::cout << "- Search -\n";
  // std::cout << "1. Search by name\n";
  // std::cout << "2. Search by student ID (10 digits)\n";
  // std::cout << "3. Search by admission year (4 digits)\n";
  // std::cout << "4. Search by birth year\n";
  // std::cout << "5. Search by department name\n";
  // std::cout << "6. List All\n";
  // std::cout << "> " << std::endl;
  std::cout << "1. Insertion\n";
  std::cout << "2. Search\n";
  std::cout << "3. Sorting Option\n";
  std::cout << "4. Exit\n";
  std::cout << "> " << std::endl;

}

