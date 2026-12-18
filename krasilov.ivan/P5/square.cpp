#include "square.hpp"
#include <stdexcept>

Square::Square(double side, const point_t &center):
  side_{side},
  center_{center}
{
  if (side <= 0.0) {
    throw std::invalid_argument("Square: side must be positive");
  }
}

Square Square::fromCorner(double side, const point_t &left_bottom)
{
  const double offset{side * 0.5};
  return Square(side, {left_bottom.x + offset, left_bottom.y + offset});
}

double Square::getArea() const
{
  return side_ * side_;
}

rectangle_t Square::getFrameRect() const
{
  return {side_, side_, center_};
}

void Square::move(const point_t &p)
{
  center_ = p;
}

void Square::move(double dx, double dy)
{
  center_.x += dx;
  center_.y += dy;
}

void Square::scale(double k)
{
  if (k <= 0.0) {
    throw std::invalid_argument("Square: scale factor must be positive");
  }
  side_ *= k;
}
