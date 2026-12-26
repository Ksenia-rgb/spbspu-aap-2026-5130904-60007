#include "poly-composite-shape.hpp"
#include "../common/base-types.hpp"
#include "../common/shape.hpp"
#include "composite-shape.hpp"
#include <algorithm>
#include <cstddef>
#include <stdexcept>
#include <utility>

chinikov::PolyCompositeShape::PolyCompositeShape(const CompositeShape &shapes):
  shapes_(shapes)
{}

chinikov::PolyCompositeShape::PolyCompositeShape(CompositeShape &&shapes) noexcept:
  shapes_(std::move(shapes))
{}

double chinikov::PolyCompositeShape::getArea() const
{
  double total_area = 0.0;
  for (std::size_t i = 0; i < shapes_.size(); ++i) {
    total_area += shapes_.get(i).getArea();
  }
  return total_area;
}

chinikov::rectangle_t chinikov::PolyCompositeShape::getFrameRect() const
{
  if (shapes_.empty()) {
    return {0.0, 0.0, {0.0, 0.0}};
  }
  constexpr double half_divisor = 2.0;
  const rectangle_t first = shapes_.get(0).getFrameRect();
  double min_x = first.pos.x - first.width / half_divisor;
  double max_x = first.pos.x + first.width / half_divisor;
  double min_y = first.pos.y - first.height / half_divisor;
  double max_y = first.pos.y + first.height / half_divisor;

  for (std::size_t i = 1; i < shapes_.size(); ++i) {
    const rectangle_t rect = shapes_.get(i).getFrameRect();
    min_x = std::min(min_x, rect.pos.x - rect.width / half_divisor);
    max_x = std::max(max_x, rect.pos.x + rect.width / half_divisor);
    min_y = std::min(min_y, rect.pos.y - rect.height / half_divisor);
    max_y = std::max(max_y, rect.pos.y + rect.height / half_divisor);
  }

  const point_t center = {(min_x + max_x) / half_divisor, (min_y + max_y) / half_divisor};
  return {max_x - min_x, max_y - min_y, center};
}

void chinikov::PolyCompositeShape::move(const point_t &pos)
{
  const point_t current_center = getFrameRect().pos;
  move(pos.x - current_center.x, pos.y - current_center.y);
}

void chinikov::PolyCompositeShape::move(double dx, double dy)
{
  for (std::size_t i = 0; i < shapes_.size(); ++i) {
    shapes_.get(i).move(dx, dy);
  }
}

void chinikov::PolyCompositeShape::scale(double factor)
{
  if (factor <= 0.0) {
    throw std::invalid_argument("Invalid scale factor");
  }
  const point_t center = getFrameRect().pos;
  for (std::size_t i = 0; i < shapes_.size(); ++i) {
    const point_t old_frame_pos = shapes_.get(i).getFrameRect().pos;
    shapes_.get(i).move(center);
    const point_t new_frame_pos = shapes_.get(i).getFrameRect().pos;

    const double dx = (old_frame_pos.x - new_frame_pos.x) * factor;
    const double dy = (old_frame_pos.y - new_frame_pos.y) * factor;

    shapes_.get(i).scale(factor);
    shapes_.get(i).move(dx, dy);
  }
}

chinikov::Shape *chinikov::PolyCompositeShape::clone() const
{
  return new PolyCompositeShape(*this);
}

void chinikov::PolyCompositeShape::preappend(const Shape *shape)
{
  shapes_.preappend(shape);
}

void chinikov::PolyCompositeShape::preappend(const CompositeShape &other)
{
  shapes_.preappend(other);
}

void chinikov::PolyCompositeShape::preappend(CompositeShape &&other)
{
  shapes_.preappend(std::move(other));
}

chinikov::PolyCompositeShape chinikov::PolyCompositeShape::preappend(const Shape *shape) const
{
  return PolyCompositeShape(shapes_.preappend(shape));
}

chinikov::PolyCompositeShape chinikov::PolyCompositeShape::preappend(const CompositeShape &other) const
{
  return PolyCompositeShape(shapes_.preappend(other));
}

chinikov::PolyCompositeShape chinikov::PolyCompositeShape::preappend(CompositeShape &&other) const
{
  return PolyCompositeShape(shapes_.preappend(std::move(other)));
}

void chinikov::PolyCompositeShape::append(const Shape *shape)
{
  shapes_.append(shape);
}

void chinikov::PolyCompositeShape::append(const CompositeShape &other)
{
  shapes_.append(other);
}

void chinikov::PolyCompositeShape::append(CompositeShape &&other)
{
  shapes_.append(std::move(other));
}

chinikov::PolyCompositeShape chinikov::PolyCompositeShape::append(const Shape *shape) const
{
  return PolyCompositeShape(shapes_.append(shape));
}

chinikov::PolyCompositeShape chinikov::PolyCompositeShape::append(const CompositeShape &other) const
{
  return PolyCompositeShape(shapes_.append(other));
}

chinikov::PolyCompositeShape chinikov::PolyCompositeShape::append(CompositeShape &&other) const
{
  return PolyCompositeShape(shapes_.append(std::move(other)));
}

void chinikov::PolyCompositeShape::add(std::size_t index, const Shape *shape)
{
  shapes_.add(index, shape);
}

void chinikov::PolyCompositeShape::add(std::size_t index, const CompositeShape &other)
{
  shapes_.add(index, other);
}

void chinikov::PolyCompositeShape::add(std::size_t index, CompositeShape &&other)
{
  shapes_.add(index, std::move(other));
}

chinikov::PolyCompositeShape chinikov::PolyCompositeShape::add(std::size_t index, const Shape *shape) const
{
  return PolyCompositeShape(shapes_.add(index, shape));
}

chinikov::PolyCompositeShape chinikov::PolyCompositeShape::add(std::size_t index, const CompositeShape &other) const
{
  return PolyCompositeShape(shapes_.add(index, other));
}

chinikov::PolyCompositeShape chinikov::PolyCompositeShape::add(std::size_t index, CompositeShape &&other) const
{
  return PolyCompositeShape(shapes_.add(index, std::move(other)));
}

std::size_t chinikov::PolyCompositeShape::merge()
{
  return shapes_.merge();
}

std::pair< chinikov::PolyCompositeShape, std::size_t > chinikov::PolyCompositeShape::merge() const
{
  std::pair< CompositeShape, std::size_t > res = shapes_.merge();
  return {PolyCompositeShape(std::move(res.first)), res.second};
}

std::size_t chinikov::PolyCompositeShape::merge(const Shape *shape)
{
  return shapes_.merge(shape);
}

std::size_t chinikov::PolyCompositeShape::merge(const CompositeShape &other)
{
  return shapes_.merge(other);
}

std::size_t chinikov::PolyCompositeShape::merge(CompositeShape &&other)
{
  return shapes_.merge(std::move(other));
}

std::pair< chinikov::PolyCompositeShape, std::size_t > chinikov::PolyCompositeShape::merge(const Shape *shape) const
{
  std::pair< CompositeShape, std::size_t > res = shapes_.merge(shape);
  return {PolyCompositeShape(std::move(res.first)), res.second};
}

std::pair< chinikov::PolyCompositeShape, std::size_t > chinikov::PolyCompositeShape::merge(
    const CompositeShape &other) const
{
  std::pair< CompositeShape, std::size_t > res = shapes_.merge(other);
  return {PolyCompositeShape(std::move(res.first)), res.second};
}

std::pair< chinikov::PolyCompositeShape, std::size_t > chinikov::PolyCompositeShape::merge(CompositeShape &&other) const
{
  std::pair< CompositeShape, std::size_t > res = shapes_.merge(std::move(other));
  return {PolyCompositeShape(std::move(res.first)), res.second};
}

std::size_t chinikov::PolyCompositeShape::premerge(const Shape *shape)
{
  return shapes_.premerge(shape);
}

std::size_t chinikov::PolyCompositeShape::premerge(const CompositeShape &other)
{
  return shapes_.premerge(other);
}

std::size_t chinikov::PolyCompositeShape::premerge(CompositeShape &&other)
{
  return shapes_.premerge(std::move(other));
}

std::pair< chinikov::PolyCompositeShape, std::size_t > chinikov::PolyCompositeShape::premerge(const Shape *shape) const
{
  std::pair< CompositeShape, std::size_t > res = shapes_.premerge(shape);
  return {PolyCompositeShape(std::move(res.first)), res.second};
}

std::pair< chinikov::PolyCompositeShape, std::size_t > chinikov::PolyCompositeShape::premerge(
    const CompositeShape &other) const
{
  std::pair< CompositeShape, std::size_t > res = shapes_.premerge(other);
  return {PolyCompositeShape(std::move(res.first)), res.second};
}

std::pair< chinikov::PolyCompositeShape, std::size_t > chinikov::PolyCompositeShape::premerge(
    CompositeShape &&other) const
{
  std::pair< CompositeShape, std::size_t > res = shapes_.premerge(std::move(other));
  return {PolyCompositeShape(std::move(res.first)), res.second};
}

std::size_t chinikov::PolyCompositeShape::mergeAt(std::size_t index, const Shape *shape)
{
  return shapes_.mergeAt(index, shape);
}

std::size_t chinikov::PolyCompositeShape::mergeAt(std::size_t index, const CompositeShape &other)
{
  return shapes_.mergeAt(index, other);
}

std::size_t chinikov::PolyCompositeShape::mergeAt(std::size_t index, CompositeShape &&other)
{
  return shapes_.mergeAt(index, std::move(other));
}

std::pair< chinikov::PolyCompositeShape, std::size_t > chinikov::PolyCompositeShape::mergeAt(
    std::size_t index, const Shape *shape) const
{
  std::pair< CompositeShape, std::size_t > res = shapes_.mergeAt(index, shape);
  return {PolyCompositeShape(std::move(res.first)), res.second};
}

std::pair< chinikov::PolyCompositeShape, std::size_t > chinikov::PolyCompositeShape::mergeAt(
    std::size_t index, const CompositeShape &other) const
{
  std::pair< CompositeShape, std::size_t > res = shapes_.mergeAt(index, other);
  return {PolyCompositeShape(std::move(res.first)), res.second};
}

std::pair< chinikov::PolyCompositeShape, std::size_t > chinikov::PolyCompositeShape::mergeAt(
    std::size_t index, CompositeShape &&other) const
{
  std::pair< CompositeShape, std::size_t > res = shapes_.mergeAt(index, std::move(other));
  return {PolyCompositeShape(std::move(res.first)), res.second};
}

chinikov::Shape &chinikov::PolyCompositeShape::first()
{
  return shapes_.first();
}

const chinikov::Shape &chinikov::PolyCompositeShape::first() const
{
  return shapes_.first();
}

chinikov::Shape &chinikov::PolyCompositeShape::last()
{
  return shapes_.last();
}

const chinikov::Shape &chinikov::PolyCompositeShape::last() const
{
  return shapes_.last();
}

chinikov::Shape &chinikov::PolyCompositeShape::at(std::size_t index)
{
  return shapes_.at(index);
}

const chinikov::Shape &chinikov::PolyCompositeShape::at(std::size_t index) const
{
  return shapes_.at(index);
}

chinikov::Shape &chinikov::PolyCompositeShape::get(std::size_t index) noexcept
{
  return shapes_.get(index);
}

const chinikov::Shape &chinikov::PolyCompositeShape::get(std::size_t index) const noexcept
{
  return shapes_.get(index);
}
void chinikov::PolyCompositeShape::remove(std::size_t index)
{
  shapes_.remove(index);
}
void chinikov::PolyCompositeShape::dropFirst()
{
  shapes_.dropFirst();
}
void chinikov::PolyCompositeShape::dropLast()
{
  shapes_.dropLast();
}
void chinikov::PolyCompositeShape::clear() noexcept
{
  shapes_.clear();
}
std::size_t chinikov::PolyCompositeShape::size() const noexcept
{
  return shapes_.size();
}
bool chinikov::PolyCompositeShape::empty() const noexcept
{
  return shapes_.empty();
}
void chinikov::PolyCompositeShape::reserve(std::size_t new_capacity)
{
  shapes_.reserve(new_capacity);
}
void chinikov::PolyCompositeShape::shrink()
{
  shapes_.shrink();
}
std::size_t chinikov::PolyCompositeShape::capacity() const noexcept
{
  return shapes_.capacity();
}
void chinikov::PolyCompositeShape::swap(PolyCompositeShape &other) noexcept
{
  shapes_.swap(other.shapes_);
}
