#include "shape_utils.hpp"

#include <algorithm>
#include <cstddef>
#include <ostream>
#include <stdexcept>

namespace
{
  constexpr double TWO = 2.0;
}

void geom::scaleShapes(Shape * const * shapes, std::size_t count, const point_t & center, double factor)
{
  if (factor <= 0.0)
  {
    throw std::invalid_argument("Invalid scale factor");
  }
  for (std::size_t i = 0; i < count; ++i)
  {
    const point_t pos_before = shapes[i]->getFrameRect().pos;
    shapes[i]->move(center);
    const point_t pos_at_center = shapes[i]->getFrameRect().pos;
    shapes[i]->scale(factor);
    const double dx = (pos_before.x - pos_at_center.x) * factor;
    const double dy = (pos_before.y - pos_at_center.y) * factor;
    shapes[i]->move(dx, dy);
  }
}

double geom::getTotalArea(const Shape * const * shapes, std::size_t count)
{
  double total_area = 0.0;
  for (std::size_t i = 0; i < count; ++i)
  {
    total_area += shapes[i]->getArea();
  }
  return total_area;
}

geom::rectangle_t geom::getTotalFrameRect(const Shape * const * shapes, std::size_t count)
{
  if (count == 0)
  {
    return {0.0, 0.0, {0.0, 0.0}};
  }
  const rectangle_t first = shapes[0]->getFrameRect();
  double min_x = first.pos.x - first.width / TWO;
  double max_x = first.pos.x + first.width / TWO;
  double min_y = first.pos.y - first.height / TWO;
  double max_y = first.pos.y + first.height / TWO;

  for (std::size_t i = 1; i < count; ++i)
  {
    const rectangle_t rect = shapes[i]->getFrameRect();
    min_x = std::min(min_x, rect.pos.x - rect.width / TWO);
    max_x = std::max(max_x, rect.pos.x + rect.width / TWO);
    min_y = std::min(min_y, rect.pos.y - rect.height / TWO);
    max_y = std::max(max_y, rect.pos.y + rect.height / TWO);
  }

  const double width = max_x - min_x;
  const double height = max_y - min_y;
  const point_t center = {(min_x + max_x) / TWO, (min_y + max_y) / TWO};
  return {width, height, center};
}

void geom::printShapesInfo(std::ostream & out, const Shape * const * shapes, std::size_t count)
{
  for (std::size_t i = 0; i < count; ++i)
  {
    const rectangle_t frame = shapes[i]->getFrameRect();
    out << "Shape " << i;
    out << ": area = " << shapes[i]->getArea();
    out << ", frame = " << frame.width;
    out << "x" << frame.height;
    out << " at (" << frame.pos.x;
    out << ", " << frame.pos.y << ")\n";
  }
}

void geom::freeShapes(Shape * const * shapes, std::size_t count)
{
  for (std::size_t i = 0; i < count; ++i)
  {
    delete shapes[i];
  }
}
