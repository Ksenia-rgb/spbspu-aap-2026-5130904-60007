#include "ring.hpp"
#include <cmath>
#include <stdexcept>

Ring::Ring(double outer_radius, double inner_radius, const point_t &center)
    : outer_radius_{outer_radius}, inner_radius_{inner_radius},
      center_{center} {
  if (inner_radius <= 0.0 || outer_radius <= inner_radius) {
    throw std::invalid_argument("Ring: need 0 < inner radius < outer radius");
  }
}

double Ring::getArea() const {
  const double pi{std::acos(-1.0)};
  return pi * (outer_radius_ * outer_radius_ - inner_radius_ * inner_radius_);
}

rectangle_t Ring::getFrameRect() const {
  const double diameter{outer_radius_ + outer_radius_};
  return {diameter, diameter, center_};
}

void Ring::move(const point_t &p) { center_ = p; }

void Ring::move(double dx, double dy) {
  center_.x += dx;
  center_.y += dy;
}

void Ring::scale(double k) {
  if (k <= 0.0) {
    throw std::invalid_argument("Ring: scale factor must be positive");
  }
  outer_radius_ *= k;
  inner_radius_ *= k;
}
