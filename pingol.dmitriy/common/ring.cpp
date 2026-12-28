#include "ring.hpp"
#include <stdexcept>

namespace
{
  constexpr double pi_const = 3.14159265358979323846;
}

namespace pingol
{
  Ring::Ring(double outer_radius, double inner_radius, const point_t & pos):
    outer_radius_(outer_radius),
    inner_radius_(inner_radius),
    pos_(pos)
  {
    if (outer_radius_ <= 0.0 || inner_radius_ < 0.0 || inner_radius_ >= outer_radius_)
    {
      throw std::invalid_argument("Invalid ring radii");
    }
  }

  Ring::Ring(double outer_radius, const point_t & pos):
    Ring(outer_radius, outer_radius / 2.0, pos)
  {}

  double Ring::getArea() const
  {
    return pi_const * (outer_radius_ * outer_radius_ - inner_radius_ * inner_radius_);
  }

  rectangle_t Ring::getFrameRect() const
  {
    return {2.0 * outer_radius_, 2.0 * outer_radius_, pos_};
  }

  void Ring::move(const point_t & new_pos)
  {
    pos_ = new_pos;
  }

  void Ring::move(double dx, double dy)
  {
    pos_.x += dx;
    pos_.y += dy;
  }

  void Ring::scale(double k)
  {
    if (k <= 0.0)
    {
      throw std::invalid_argument("Scale factor must be positive");
    }
    outer_radius_ *= k;
    inner_radius_ *= k;
  }

  Shape * Ring::clone() const
  {
    return new Ring(*this);
  }
}
