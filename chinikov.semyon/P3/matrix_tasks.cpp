#include "matrix_tasks.hpp"
#include <cstddef>

int chinikov::cntSedElements(std::size_t rows, std::size_t columns, const int* matrix)
{
  int counter = 0;
  for (std::size_t row = 0; row < rows; ++row) {
    for (std::size_t column = 0; column < columns; ++column) {
      bool min_in_row = true;
      for (std::size_t row_min = 0; row_min < columns; ++row_min) {
        if (matrix[row * columns + row_min] < matrix[row * columns + column]) {
          min_in_row = false;
          break;
        }
      }
      if (!min_in_row) {
        continue;
      }
      bool max_in_column = true;
      for (std::size_t column_max = 0; column_max < rows; ++column_max) {
        if (matrix[column_max * columns + column] > matrix[row * columns + column]) {
          max_in_column = false;
          break;
        }
      }
      if (max_in_column) {
        counter += 1;
      }
    }
  }
  return counter;
}
