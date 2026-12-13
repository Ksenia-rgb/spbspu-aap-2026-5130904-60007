#include "variants.hpp"

namespace krasilov
{
  void runVariantTransform(Elem * m, std::size_t rows, std::size_t cols)
  {
    applySpiralStep(m, rows, cols);
  }
}
