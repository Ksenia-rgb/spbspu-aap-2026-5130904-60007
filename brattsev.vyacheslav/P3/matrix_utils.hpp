#ifndef MATRIX_UTILS_HPP
#define MATRIX_UTILS_HPP

#include <fstream>
#include <string>

namespace brattsev
{
  constexpr int MAX_ELEMENTS = 2147483647;
  constexpr int MAX_STACK_SIZE = 10000;
  constexpr int EXPECTED_ARGC = 4;
  constexpr int MODE_STATIC = 1;
  constexpr int MODE_DYNAMIC = 2;
  constexpr int EXIT_ARGS_ERROR = 1;
  constexpr int EXIT_DATA_ERROR = 2;

  bool parseNumArg(const std::string& arg, int& num);
  bool readMatrix(std::ifstream& fin, int* matrix, int rows, int cols);
  bool writeResult(const std::string& filename, bool result);
}

#endif
