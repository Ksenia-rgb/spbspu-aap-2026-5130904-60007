#include "ellipse.hpp"
#include <stdexcept>

namespace
{
  constexpr double PI = 3.14159265358979323846;
}

pingol::Ellipse::Ellipse(double radiusX, double radiusY, const point_t & pos):
  radiusX_(radiusX),
  radiusY_(radiusY),
  pos_(pos)
{
  if (radiusX_ <= 0.0 || radiusY_ <= 0.0)
  {
    throw std::invalid_argument("Ellipse radii must be positive");
  }
}

double pingol::Ellipse::getArea() const
{
  return PI * radiusX_ * radiusY_;
}

pingol::rectangle_t pingol::Ellipse::getFrameRect() const
{
  return {2.0 * radiusX_, 2.0 * radiusY_, pos_};
}

void pingol::Ellipse::move(const point_t & pos)
{
  pos_ = pos;
}

void pingol::Ellipse::move(double dx, double dy)
{
  pos_.x += dx;
  pos_.y += dy;
}

void pingol::Ellipse::doScale(double factor)
{
  radiusX_ *= factor;
  radiusY_ *= factor;
}
