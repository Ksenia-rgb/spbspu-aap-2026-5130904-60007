#include <cstddef>
#include <fstream>
#include <iostream>
#include <new>
#include <stdexcept>
#include <string>
#include "array_io.hpp"
#include "matrix_tasks.hpp"

int main(int argc, char* argv[])
{
  constexpr std::size_t max_static_size = 10000;

  if (argc < 4) {
    std::cerr << "Not enough arguments\n";
    return 1;
  }
  if (argc > 4) {
    std::cerr << "Too many arguments\n";
    return 1;
  }

  int mode = 0;
  try {
    mode = std::stoi(argv[1]);
    if (mode < 1 || mode > 2) {
      std::cerr << "First parameter is out of range\n";
      return 1;
    }
  } catch (const std::invalid_argument&) {
    std::cerr << "First parameter is not a number\n";
    return 1;
  } catch (const std::out_of_range&) {
    std::cerr << "First parameter is out of range\n";
    return 1;
  }

  std::ifstream file(argv[2]);
  if (!file.is_open()) {
    std::cerr << "Can not open file\n";
    return 2;
  }

  int rows_num = 0;
  int columns_num = 0;
  if (!(file >> rows_num >> columns_num)) {
    std::cerr << "Incorrect data\n";
    return 2;
  }
  if (rows_num < 0 || columns_num < 0) {
    std::cerr << "Negative size\n";
    return 2;
  }

  const std::size_t rows = static_cast< std::size_t >(rows_num);
  const std::size_t columns = static_cast< std::size_t >(columns_num);
  const std::size_t total_size = rows * columns;

  if (mode == 1 && total_size > max_static_size) {
    std::cerr << "Stack overflow\n";
    return 2;
  }

  int static_matrix[max_static_size];
  int* dynamic_matrix = nullptr;
  if (mode == 2) {
    try {
      dynamic_matrix = new int[total_size];
    } catch (const std::bad_alloc&) {
      std::cerr << "Memory allocation failed\n";
      return 2;
    }
  }

  int* const matrix = (mode == 2) ? dynamic_matrix : static_matrix;

  if (!chinikov::readArray(file, matrix, total_size)) {
    delete[] dynamic_matrix;
    std::cerr << "Incorrect data in matrix\n";
    return 2;
  }

  std::ofstream out(argv[3]);
  if (!out.is_open()) {
    delete[] dynamic_matrix;
    std::cerr << "Can not open output\n";
    return 1;
  }

  const int count = chinikov::cntSedElements(rows, columns, matrix);
  out << count << '\n';

  delete[] dynamic_matrix;
  return 0;
}
