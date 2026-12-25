#include <fstream>
#include <string>

#include "matrix_utils.hpp"

namespace brattsev
{
  bool parseNumArg(const std::string& arg, int& num)
  {
    if (arg == "1")
    {
      num = MODE_STATIC;
      return true;
    }
    if (arg == "2")
    {
      num = MODE_DYNAMIC;
      return true;
    }
    return false;
  }

  bool readMatrix(std::ifstream& fin, int* matrix, int rows, int cols)
  {
    for (int i = 0; i < rows; ++i)
    {
      for (int j = 0; j < cols; ++j)
      {
        if (!(fin >> matrix[i * cols + j]))
        {
          return false;
        }
      }
    }
    std::string extra;
    if (fin >> extra)
    {
      return false;
    }
    return true;
  }

  bool writeResult(const std::string& filename, bool result)
  {
    std::ofstream fout(filename);
    if (!fout.is_open())
    {
      return false;
    }
    if (result)
    {
      fout << "true\n";
    }
    else
    {
      fout << "false\n";
    }
    return fout.good();
  }
}
