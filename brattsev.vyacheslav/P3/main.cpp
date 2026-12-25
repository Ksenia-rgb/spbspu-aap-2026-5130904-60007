#include <fstream>
#include <iostream>
#include <string>

#include "matrix_utils.hpp"
#include "upper_triangular.hpp"

int main(int argc, char* argv[])
{
  if (argc != brattsev::EXPECTED_ARGC)
  {
    std::cerr << "Error: invalid number of arguments\n";
    return brattsev::EXIT_ARGS_ERROR;
  }

  int num = 0;
  if (!brattsev::parseNumArg(argv[1], num))
  {
    std::cerr << "Error: invalid mode argument\n";
    return brattsev::EXIT_ARGS_ERROR;
  }

  const std::string input_file = argv[2];
  const std::string output_file = argv[3];

  std::ifstream fin(input_file);
  if (!fin.is_open())
  {
    std::cerr << "Error: cannot open input file\n";
    return brattsev::EXIT_DATA_ERROR;
  }

  int rows = 0;
  int cols = 0;
  if (!(fin >> rows >> cols) || rows < 0 || cols < 0)
  {
    std::cerr << "Error: invalid matrix dimensions\n";
    return brattsev::EXIT_DATA_ERROR;
  }

  const long long total_elements = static_cast<long long>(rows) * cols;
  if (total_elements > brattsev::MAX_ELEMENTS)
  {
    std::cerr << "Error: matrix is too large\n";
    return brattsev::EXIT_DATA_ERROR;
  }

  if (num == brattsev::MODE_STATIC && total_elements > brattsev::MAX_STACK_SIZE)
  {
    std::cerr << "Error: matrix exceeds stack limit\n";
    return brattsev::EXIT_DATA_ERROR;
  }

  int* matrix = nullptr;
  int stack_matrix[brattsev::MAX_STACK_SIZE];

  if (num == brattsev::MODE_STATIC)
  {
    matrix = stack_matrix;
  }
  else
  {
    matrix = new int[total_elements];
  }

  if (!brattsev::readMatrix(fin, matrix, rows, cols))
  {
    if (num == brattsev::MODE_DYNAMIC)
    {
      delete[] matrix;
    }
    std::cerr << "Error: invalid matrix data\n";
    return brattsev::EXIT_DATA_ERROR;
  }

  const bool is_upper = brattsev::isUpperTriangular(matrix, rows, cols);

  if (!brattsev::writeResult(output_file, is_upper))
  {
    if (num == brattsev::MODE_DYNAMIC)
    {
      delete[] matrix;
    }
    std::cerr << "Error: cannot write output file\n";
    return brattsev::EXIT_DATA_ERROR;
  }

  if (num == brattsev::MODE_DYNAMIC)
  {
    delete[] matrix;
  }

  return 0;
}
