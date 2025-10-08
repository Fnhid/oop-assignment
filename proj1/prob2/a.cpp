//
// Created by 차유현 on 25. 10. 4.
//
#include "a.h"

#include <limits>

#include "FileHandler.h"
#include "StudentManager.h"


int main(int argc, char** argv) {
  if (argc != 2) {
    std::cout << "usage: ./Prob2 [FileName] "<< std::endl;
    return 1;
  }


  FileHandler f(argv[1]);

  StudentManager sManager(f.load());

  int sel;
  while (true) {
    menu();
    std::cin >> sel;
    if (std::cin.fail() || sel < 1 || sel > 4) {
      std::cout << "Invalid input. Please enter a number between 1 and 4.\n";
      continue;
    }
    switch (sel) {
      case 1:
        sManager.insert(f);
        break;
      case 2:
        sManager.search();
        break;
      case 3:
        sManager.setSortMode();
        break;
      case 4:
        return 0;
      default:
        std::cout << "Invalid option. Please try again." << std::endl;
    }
  }

}

void menu() {
  std::cout << "1. Insert\n";
  std::cout << "2. Search\n";
  std::cout << "3. Sorting Option\n";
  std::cout << "4. Exit\n";
  std::cout << "> ";
}

