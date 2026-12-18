#include "shape.hpp"
#include <stdexcept>

void pingol::Shape::scale(double factor)
{
  if (factor <= 0.0)
  {
    throw std::invalid_argument("Scale factor must be positive");
  }
  doScale(factor);
}
