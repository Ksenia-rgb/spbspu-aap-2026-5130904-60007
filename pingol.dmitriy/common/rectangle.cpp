#include "rectangle.hpp"
#include <stdexcept>

namespace pingol
{
  Rectangle::Rectangle(double width, double height, const point_t & pos):
    width_(width),
    height_(height),
    pos_(pos)
  {
    if (width_ <= 0.0 || height_ <= 0.0)
    {
      throw std::invalid_argument("Rectangle dimensions must be positive");
    }
  }

  Rectangle::Rectangle(const point_t & bottom_left, const point_t & top_right):
    width_(top_right.x - bottom_left.x),
    height_(top_right.y - bottom_left.y),
    pos_({(bottom_left.x + top_right.x) / 2.0, (bottom_left.y + top_right.y) / 2.0})
  {
    if (width_ <= 0.0 || height_ <= 0.0)
    {
      throw std::invalid_argument("Invalid rectangle corner coordinates");
    }
  }

  double Rectangle::getArea() const
  {
    return width_ * height_;
  }

  rectangle_t Rectangle::getFrameRect() const
  {
    return {width_, height_, pos_};
  }

  void Rectangle::move(const point_t & new_pos)
  {
    pos_ = new_pos;
  }

  void Rectangle::move(double dx, double dy)
  {
    pos_.x += dx;
    pos_.y += dy;
  }

  void Rectangle::scale(double k)
  {
    if (k <= 0.0)
    {
      throw std::invalid_argument("Scale factor must be positive");
    }
    width_ *= k;
    height_ *= k;
  }

  Shape * Rectangle::clone() const
  {
    return new Rectangle(*this);
  }
}
