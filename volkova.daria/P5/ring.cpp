#include "ring.hpp"
#include <stdexcept>
#include <cmath>

namespace volkova
{
  const double pi = 3.14159265358979323846;

  Ring::Ring(const point_t& center, double outer_radius, double inner_radius):
    center_(center),
    outer_radius_(outer_radius),
    inner_radius_(inner_radius)
  {
    if (outer_radius <= 0.0 || inner_radius <= 0.0 || inner_radius >= outer_radius)
    {
      throw std::invalid_argument("Invalid ring radii");
    }
  }

  double Ring::getArea() const
  {
    return pi * (outer_radius_ * outer_radius_ - inner_radius_ * inner_radius_);
  }

  rectangle_t Ring::getFrameRect() const
  {
    const double diameter = 2.0 * outer_radius_;
    return {diameter, diameter, center_};
  }

  void Ring::move(const point_t& point)
  {
    center_ = point;
  }

  void Ring::move(double dx, double dy)
  {
    center_.x += dx;
    center_.y += dy;
  }

  void Ring::scale(double coefficient)
  {
    if (coefficient <= 0.0)
    {
      throw std::invalid_argument("Scale coefficient must be positive");
    }
    outer_radius_ *= coefficient;
    inner_radius_ *= coefficient;
  }

  Shape* Ring::clone() const
  {
    return new Ring(*this);
  }
}
