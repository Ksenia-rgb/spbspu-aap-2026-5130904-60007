#include "ellipse.hpp"
#include <stdexcept>

namespace
{
  constexpr double pi_const = 3.14159265358979323846;
}

namespace pingol
{
  Ellipse::Ellipse(double radius_x, double radius_y, const point_t & pos):
    radius_x_(radius_x),
    radius_y_(radius_y),
    pos_(pos)
  {
    if (radius_x_ <= 0.0 || radius_y_ <= 0.0)
    {
      throw std::invalid_argument("Ellipse radii must be positive");
    }
  }

  Ellipse::Ellipse(double radius, const point_t & pos):
    Ellipse(radius, radius, pos)
  {}

  double Ellipse::getArea() const
  {
    return pi_const * radius_x_ * radius_y_;
  }

  rectangle_t Ellipse::getFrameRect() const
  {
    return {2.0 * radius_x_, 2.0 * radius_y_, pos_};
  }

  void Ellipse::move(const point_t & new_pos)
  {
    pos_ = new_pos;
  }

  void Ellipse::move(double dx, double dy)
  {
    pos_.x += dx;
    pos_.y += dy;
  }

  void Ellipse::scale(double k)
  {
    if (k <= 0.0)
    {
      throw std::invalid_argument("Scale factor must be positive");
    }
    radius_x_ *= k;
    radius_y_ *= k;
  }

  Shape * Ellipse::clone() const
  {
    return new Ellipse(*this);
  }
}
