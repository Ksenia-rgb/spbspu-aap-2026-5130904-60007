#include "base-types.hpp"
#include <stdexcept>

pingol::rectangle_t pingol::getFrameRect(const rectangle_t & rect)
{
  if (rect.width <= 0.0 || rect.height <= 0.0)
  {
    throw std::invalid_argument("Invalid rectangle dimensions");
  }
  return rect;
}
