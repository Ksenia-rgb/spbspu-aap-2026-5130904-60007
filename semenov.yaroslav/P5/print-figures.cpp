#include "print-figures.hpp"
#include "../common/scaling-demo.hpp"

namespace semenov
{
  void printFigures(Shape* const* const figures, std::size_t size)
  {
    double sum = 0;
    Bounds bounds = getBounds(figures[0]->getFrameRect());
    for (std::size_t i = 0; i < size; ++i)
    {
      printFigure(*figures[i], sum, bounds);
    }
    printTotal(sum, bounds);
  }
}
