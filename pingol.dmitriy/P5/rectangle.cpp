#include "rectangle.hpp"
#include <stdexcept>

pingol::Rectangle::Rectangle(double width, double height, const point_t & pos):
  rect_{width, height, pos}
{
  if (width <= 0.0 || height <= 0.0)
  {
    throw std::invalid_argument("Rectangle width and height must be positive");
  }
}

double pingol::Rectangle::getArea() const
{
  return rect_.width * rect_.height;
}

pingol::rectangle_t pingol::Rectangle::getFrameRect() const
{
  return pingol::getFrameRect(rect_);
}

void pingol::Rectangle::move(const point_t & pos)
{
  rect_.pos = pos;
}

void pingol::Rectangle::move(double dx, double dy)
{
  rect_.pos.x += dx;
  rect_.pos.y += dy;
}

void pingol::Rectangle::doScale(double factor)
{
  rect_.width *= factor;
  rect_.height *= factor;
}
