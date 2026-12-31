#include "ring.hpp"
#include <cmath>
#include <stdexcept>

namespace mukhametdinov {
  Ring::Ring(point_t center, double inner, double outer):
    center_(center),
    inner_(inner),
    outer_(outer)
  {
    if (inner <= 0 || outer <= inner) {
      throw std::invalid_argument("Invalid ring radii");
    }
  }

  double Ring::getArea() const
  {
    const double pi = std::acos(-1.0);
    return pi * (outer_ * outer_ - inner_ * inner_);
  }

  rectangle_t Ring::getFrameRect() const
  {
    const double diameter = 2 * outer_;
    return {diameter, diameter, center_};
  }

  void Ring::move(point_t center)
  {
    center_ = center;
  }

  void Ring::move(double dx, double dy)
  {
    center_.x += dx;
    center_.y += dy;
  }

  void Ring::scale(double k)
  {
    if (k <= 0) {
      throw std::invalid_argument("Scale must be positive");
    }
    inner_ *= k;
    outer_ *= k;
  }
}
