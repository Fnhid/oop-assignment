//
// Created by 차유현 on 25. 10. 5.
//

#include "FileHandler.h"

#include <sstream>

FileHandler::FileHandler(const std::string& filename)
  : filename(filename), oFile(filename, std::ios::out) {
  if (!oFile.is_open()) {
    throw std::runtime_error("failed to open file");
  }

}

FileHandler::~FileHandler() {
    if (oFile.is_open()) {
      oFile.close();
    }

}

void FileHandler::write(const std::vector<std::string> data) {
  if (!oFile.is_open()) {
    throw std::runtime_error("file is not opened!");
  }

  // name, studentId, admissionYear, birthYear, tel, dept
  if (data.size() != 6) {
    throw std::runtime_error("failed to write file: args are invalid");
  }
  oFile << data[0] << "\t" << data[1] << "\t" << data[2] << "\t" << data[3] << "\t" << data[4] << "\t" << data[5] << std::endl;

  if (oFile.fail()) {
    throw std::runtime_error("failed to write file");
  }
}

std::vector<std::vector<std::string>> FileHandler::load() const {
  std::ifstream iFile(filename);
  if (!iFile.is_open()) {
    throw std::runtime_error("file is not opened!");
  }

  std::string line;
  std::vector<std::vector<std::string>> tmp;

  while (getline(iFile, line)) {
    std::vector<std::string> fields;
    std::istringstream ss(line);
    std::string field;

    while (getline(ss, field, '\t')) {
      fields.push_back(field);
    }
    tmp.push_back(fields);
  }
  return tmp;

}