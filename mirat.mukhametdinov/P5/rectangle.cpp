#include "rectangle.hpp"
#include <stdexcept>

namespace mukhametdinov {
  Rectangle::Rectangle(point_t center, double width, double height):
    frame_{width, height, center}
  {
    if (width <= 0 || height <= 0) {
      throw std::invalid_argument("Invalid rectangle size");
    }
  }

  double Rectangle::getArea() const
  {
    return frame_.width * frame_.height;
  }

  rectangle_t Rectangle::getFrameRect() const
  {
    return frame_;
  }

  void Rectangle::move(point_t center)
  {
    frame_.pos = center;
  }

  void Rectangle::move(double dx, double dy)
  {
    frame_.pos.x += dx;
    frame_.pos.y += dy;
  }

  void Rectangle::scale(double k)
  {
    if (k <= 0) {
      throw std::invalid_argument("Scale must be positive");
    }
    frame_.width *= k;
    frame_.height *= k;
  }
}
