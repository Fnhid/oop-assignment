//
// Created by 차유현 on 25. 10. 4.
//

#ifndef FILEHANDLER_H
#define FILEHANDLER_H
#include <fstream>
#include <string>
#include <iostream>
#include <vector>

class FileHandler {
private:
  std::ofstream oFile;
  const std::string filename;

public:
  FileHandler(const std::string& filename);


  ~FileHandler();

  void write(const std::vector<std::string> data);
  std::vector<std::vector<std::string>> load() const;
};


#endif //FILEHANDLER_H
