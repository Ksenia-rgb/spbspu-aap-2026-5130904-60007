#include "shape-utils.hpp"
#include <algorithm>
#include <cstddef>
#include <ostream>
#include <stdexcept>
#include "../common/base-types.hpp"
#include "../common/shape.hpp"

chinikov::rectangle_t chinikov::getTotalFrameRect(const Shape* const* shapes, std::size_t size)
{
  if (size == 0)
  {
    return {0.0, 0.0, {0.0, 0.0}};
  }
  constexpr double half_divisor = 2.0;
  const rectangle_t first = shapes[0]->getFrameRect();
  double min_x = first.pos.x - first.width / half_divisor;
  double max_x = first.pos.x + first.width / half_divisor;
  double min_y = first.pos.y - first.height / half_divisor;
  double max_y = first.pos.y + first.height / half_divisor;

  for (std::size_t i = 1; i < size; ++i)
  {
    const rectangle_t rect = shapes[i]->getFrameRect();
    min_x = std::min(min_x, rect.pos.x - rect.width / half_divisor);
    max_x = std::max(max_x, rect.pos.x + rect.width / half_divisor);
    min_y = std::min(min_y, rect.pos.y - rect.height / half_divisor);
    max_y = std::max(max_y, rect.pos.y + rect.height / half_divisor);
  }

  const point_t center = {(min_x + max_x) / half_divisor, (min_y + max_y) / half_divisor};
  return {max_x - min_x, max_y - min_y, center};
}

void chinikov::printShapes(std::ostream& out, const Shape* const* shapes, std::size_t size)
{
  double total_area = 0.0;
  for (std::size_t i = 0; i < size; ++i)
  {
    const double area = shapes[i]->getArea();
    total_area += area;
    const rectangle_t frame = shapes[i]->getFrameRect();
    out << "Shape " << i + 1 << ": area = " << area;
    out << ", frame = (" << frame.width << ", " << frame.height;
    out << ", {" << frame.pos.x << ", " << frame.pos.y << "})\n";
  }
  const rectangle_t total_frame = getTotalFrameRect(shapes, size);
  out << "Total area: " << total_area << "\n";
  out << "Total frame: (" << total_frame.width << ", " << total_frame.height;
  out << ", {" << total_frame.pos.x << ", " << total_frame.pos.y << "})\n";
}

void chinikov::scaleShapes(Shape* const* shapes, std::size_t size, const point_t& center, double factor)
{
  if (factor <= 0.0)
  {
    throw std::invalid_argument("Invalid scale factor");
  }
  for (std::size_t i = 0; i < size; ++i)
  {
    const point_t old_frame_pos = shapes[i]->getFrameRect().pos;
    shapes[i]->move(center);
    const point_t new_frame_pos = shapes[i]->getFrameRect().pos;

    const double dx = (old_frame_pos.x - new_frame_pos.x) * factor;
    const double dy = (old_frame_pos.y - new_frame_pos.y) * factor;

    shapes[i]->scale(factor);
    shapes[i]->move(dx, dy);
  }
}
