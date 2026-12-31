#ifndef SHAPE_UTILS_HPP
#define SHAPE_UTILS_HPP

#include <cstddef>
#include <ostream>
#include "../common/base-types.hpp"
#include "../common/shape.hpp"

namespace chinikov
{
  rectangle_t getTotalFrameRect(const Shape* const* shapes, std::size_t size);
  void printShapes(std::ostream& out, const Shape* const* shapes, std::size_t size);
  void scaleShapes(Shape* const* shapes, std::size_t size, const point_t& center, double factor);
}

#endif
