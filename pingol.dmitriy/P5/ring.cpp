#include "ring.hpp"
#include <stdexcept>

namespace
{
  constexpr double PI = 3.14159265358979323846;
}

pingol::Ring::Ring(double outerRadius, double innerRadius, const point_t & pos):
  outerRadius_(outerRadius),
  innerRadius_(innerRadius),
  pos_(pos)
{
  if (innerRadius_ <= 0.0 || outerRadius_ <= innerRadius_)
  {
    throw std::invalid_argument("Invalid ring radii");
  }
}

double pingol::Ring::getArea() const
{
  return PI * (outerRadius_ * outerRadius_ - innerRadius_ * innerRadius_);
}

pingol::rectangle_t pingol::Ring::getFrameRect() const
{
  return {2.0 * outerRadius_, 2.0 * outerRadius_, pos_};
}

void pingol::Ring::move(const point_t & pos)
{
  pos_ = pos;
}

void pingol::Ring::move(double dx, double dy)
{
  pos_.x += dx;
  pos_.y += dy;
}

void pingol::Ring::doScale(double factor)
{
  outerRadius_ *= factor;
  innerRadius_ *= factor;
}
