//
// Created by 차유현 on 25. 10. 5.
//

#ifndef VALIDATOR_H
#define VALIDATOR_H

#include <string>
#include <vector>
#include <iostream>


class InsertionValidator {
public:
  virtual ~InsertionValidator() = default;
  static bool validate(const std::vector<std::string>& line);
};



#endif //VALIDATOR_H
