#include "composite-shape.hpp"

#include <algorithm>
#include <cstddef>
#include <stdexcept>
#include <utility>

namespace
{
  constexpr double TWO = 2.0;
  constexpr std::size_t INITIAL_CAPACITY = 2;
  constexpr std::size_t CAPACITY_MULTIPLIER = 2;
}

geom::CompositeShape::CompositeShape():
  shapes_(nullptr),
  size_(0),
  capacity_(0)
{}

geom::CompositeShape::CompositeShape(const CompositeShape& other):
  shapes_(nullptr),
  size_(0),
  capacity_(0)
{
  reserve(other.size_);
  for (std::size_t i = 0; i < other.size_; ++i)
  {
    append(other.shapes_[i]->clone());
  }
}

geom::CompositeShape::CompositeShape(CompositeShape&& other) noexcept:
  shapes_(other.shapes_),
  size_(other.size_),
  capacity_(other.capacity_)
{
  other.shapes_ = nullptr;
  other.size_ = 0;
  other.capacity_ = 0;
}

geom::CompositeShape& geom::CompositeShape::operator=(const CompositeShape& other)
{
  if (this != &other)
  {
    CompositeShape temp(other);
    swap(temp);
  }
  return *this;
}

geom::CompositeShape& geom::CompositeShape::operator=(CompositeShape&& other) noexcept
{
  if (this != &other)
  {
    clear();
    delete[] shapes_;
    shapes_ = other.shapes_;
    size_ = other.size_;
    capacity_ = other.capacity_;
    other.shapes_ = nullptr;
    other.size_ = 0;
    other.capacity_ = 0;
  }
  return *this;
}

geom::CompositeShape::~CompositeShape()
{
  clear();
  delete[] shapes_;
}

geom::Shape* geom::CompositeShape::clone() const
{
  return new CompositeShape(*this);
}

double geom::CompositeShape::getArea() const
{
  double total_area = 0.0;
  for (std::size_t i = 0; i < size_; ++i)
  {
    total_area += shapes_[i]->getArea();
  }
  return total_area;
}

geom::rectangle_t geom::CompositeShape::getFrameRect() const
{
  if (size_ == 0)
  {
    return {0.0, 0.0, {0.0, 0.0}};
  }
  const rectangle_t first_rect = shapes_[0]->getFrameRect();
  double min_x = first_rect.pos.x - first_rect.width / TWO;
  double max_x = first_rect.pos.x + first_rect.width / TWO;
  double min_y = first_rect.pos.y - first_rect.height / TWO;
  double max_y = first_rect.pos.y + first_rect.height / TWO;

  for (std::size_t i = 1; i < size_; ++i)
  {
    const rectangle_t rect = shapes_[i]->getFrameRect();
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

void geom::CompositeShape::move(const point_t& pos)
{
  if (size_ == 0)
  {
    return;
  }
  const point_t current = getFrameRect().pos;
  move(pos.x - current.x, pos.y - current.y);
}

void geom::CompositeShape::move(double dx, double dy)
{
  for (std::size_t i = 0; i < size_; ++i)
  {
    shapes_[i]->move(dx, dy);
  }
}

void geom::CompositeShape::scale(double factor)
{
  if (factor <= 0.0)
  {
    throw std::invalid_argument("Scale factor must be positive");
  }
  if (size_ == 0)
  {
    return;
  }
  const point_t center = getFrameRect().pos;
  for (std::size_t i = 0; i < size_; ++i)
  {
    const point_t pos_before = shapes_[i]->getFrameRect().pos;
    shapes_[i]->move(center);
    const point_t pos_at_center = shapes_[i]->getFrameRect().pos;
    shapes_[i]->scale(factor);
    const double dx = (pos_before.x - pos_at_center.x) * factor;
    const double dy = (pos_before.y - pos_at_center.y) * factor;
    shapes_[i]->move(dx, dy);
  }
}

void geom::CompositeShape::prepend(Shape* shape)
{
  add(shape, 0);
}

void geom::CompositeShape::prepend(const CompositeShape& other)
{
  add(other, 0);
}

void geom::CompositeShape::prepend(CompositeShape&& other)
{
  add(std::move(other), 0);
}

geom::CompositeShape* geom::CompositeShape::prepend(Shape* shape) const
{
  return add(shape, 0);
}

geom::CompositeShape* geom::CompositeShape::prepend(const CompositeShape& other) const
{
  return add(other, 0);
}

geom::CompositeShape* geom::CompositeShape::prepend(CompositeShape&& other) const
{
  return add(std::move(other), 0);
}

void geom::CompositeShape::append(Shape* shape)
{
  add(shape, size_);
}

void geom::CompositeShape::append(const CompositeShape& other)
{
  add(other, size_);
}

void geom::CompositeShape::append(CompositeShape&& other)
{
  add(std::move(other), size_);
}

geom::CompositeShape* geom::CompositeShape::append(Shape* shape) const
{
  return add(shape, size_);
}

geom::CompositeShape* geom::CompositeShape::append(const CompositeShape& other) const
{
  return add(other, size_);
}

geom::CompositeShape* geom::CompositeShape::append(CompositeShape&& other) const
{
  return add(std::move(other), size_);
}

void geom::CompositeShape::add(Shape* shape, std::size_t index)
{
  if (shape == nullptr)
  {
    throw std::invalid_argument("Shape pointer is null");
  }
  if (index > size_)
  {
    throw std::out_of_range("Index out of range");
  }
  ensureCapacity(size_ + 1);
  for (std::size_t i = size_; i > index; --i)
  {
    shapes_[i] = shapes_[i - 1];
  }
  shapes_[index] = shape;
  ++size_;
}

void geom::CompositeShape::add(const CompositeShape& other, std::size_t index)
{
  if (index > size_)
  {
    throw std::out_of_range("Index out of range");
  }
  if (&other == this)
  {
    const std::size_t other_size = other.size_;
    ensureCapacity(size_ + other_size);
    for (std::size_t i = 0; i < other_size; ++i)
    {
      const Shape* const src = other.shapes_[i];
      Shape* const copy = src->clone();
      for (std::size_t j = size_; j > index + i; --j)
      {
        shapes_[j] = shapes_[j - 1];
      }
      shapes_[index + i] = copy;
      ++size_;
    }
    return;
  }
  const std::size_t other_size = other.size_;
  if (other_size == 0)
  {
    return;
  }
  ensureCapacity(size_ + other_size);
  for (std::size_t i = size_; i > index; --i)
  {
    shapes_[i + other_size - 1] = shapes_[i - 1];
  }
  for (std::size_t i = 0; i < other_size; ++i)
  {
    shapes_[index + i] = other.shapes_[i]->clone();
  }
  size_ += other_size;
}

void geom::CompositeShape::add(CompositeShape&& other, std::size_t index)
{
  if (index > size_)
  {
    throw std::out_of_range("Index out of range");
  }
  if (&other == this)
  {
    add(static_cast<const CompositeShape&>(other), index);
    return;
  }
  const std::size_t other_size = other.size_;
  if (other_size == 0)
  {
    return;
  }
  ensureCapacity(size_ + other_size);
  for (std::size_t i = size_; i > index; --i)
  {
    shapes_[i + other_size - 1] = shapes_[i - 1];
  }
  for (std::size_t i = 0; i < other_size; ++i)
  {
    shapes_[index + i] = other.shapes_[i];
  }
  size_ += other_size;
  other.size_ = 0;
}

geom::CompositeShape* geom::CompositeShape::add(Shape* shape, std::size_t index) const
{
  if (shape == nullptr)
  {
    throw std::invalid_argument("Shape pointer is null");
  }
  if (index > size_)
  {
    throw std::out_of_range("Index out of range");
  }
  CompositeShape* const result = new CompositeShape(*this);
  try
  {
    result->add(shape->clone(), index);
  }
  catch (...)
  {
    delete result;
    throw;
  }
  return result;
}

geom::CompositeShape* geom::CompositeShape::add(const CompositeShape& other, std::size_t index) const
{
  if (index > size_)
  {
    throw std::out_of_range("Index out of range");
  }
  CompositeShape* const result = new CompositeShape(*this);
  try
  {
    result->add(other, index);
  }
  catch (...)
  {
    delete result;
    throw;
  }
  return result;
}

geom::CompositeShape* geom::CompositeShape::add(CompositeShape&& other, std::size_t index) const
{
  if (index > size_)
  {
    throw std::out_of_range("Index out of range");
  }
  CompositeShape* const result = new CompositeShape(*this);
  try
  {
    result->add(std::move(other), index);
  }
  catch (...)
  {
    delete result;
    throw;
  }
  return result;
}

std::size_t geom::CompositeShape::merge()
{
  std::size_t removed = 0;
  std::size_t write_index = 0;
  for (std::size_t i = 0; i < size_; ++i)
  {
    bool duplicate = false;
    for (std::size_t j = 0; j < write_index; ++j)
    {
      if (shapes_[j] == shapes_[i])
      {
        duplicate = true;
        break;
      }
    }
    if (duplicate)
    {
      ++removed;
    }
    else
    {
      shapes_[write_index++] = shapes_[i];
    }
  }
  size_ = write_index;
  return removed;
}

std::pair<geom::CompositeShape*, std::size_t> geom::CompositeShape::merge() const
{
  std::size_t removed = 0;
  CompositeShape* const result = new CompositeShape();
  try
  {
    for (std::size_t i = 0; i < size_; ++i)
    {
      if (containsBefore(*this, i))
      {
        ++removed;
      }
      else
      {
        result->append(shapes_[i]->clone());
      }
    }
  }
  catch (...)
  {
    delete result;
    throw;
  }
  return {result, removed};
}

std::size_t geom::CompositeShape::merge(Shape* shape)
{
  if (shape == nullptr)
  {
    throw std::invalid_argument("Shape pointer is null");
  }
  if (contains(shape))
  {
    return 1;
  }
  append(shape);
  return 0;
}

std::size_t geom::CompositeShape::merge(const CompositeShape& other)
{
  std::size_t removed = 0;
  for (std::size_t i = 0; i < other.size_; ++i)
  {
    Shape* const p = other.shapes_[i];
    if (contains(p) || other.containsBefore(other, i))
    {
      ++removed;
    }
    else
    {
      append(p->clone());
    }
  }
  return removed;
}

std::size_t geom::CompositeShape::merge(CompositeShape&& other)
{
  if (&other == this)
  {
    return 0;
  }
  std::size_t removed = 0;
  const std::size_t other_size = other.size_;
  for (std::size_t i = 0; i < other_size; ++i)
  {
    Shape* const p = other.shapes_[i];
    if (contains(p))
    {
      ++removed;
    }
    else
    {
      append(p);
    }
  }
  other.size_ = 0;
  return removed;
}

std::pair<geom::CompositeShape*, std::size_t> geom::CompositeShape::merge(Shape* shape) const
{
  std::size_t removed = 0;
  const bool duplicate_shape = (shape != nullptr) && contains(shape);
  CompositeShape* const result = new CompositeShape();
  try
  {
    for (std::size_t i = 0; i < size_; ++i)
    {
      if (containsBefore(*this, i))
      {
        ++removed;
      }
      else
      {
        result->append(shapes_[i]->clone());
      }
    }
    if (shape != nullptr)
    {
      if (duplicate_shape)
      {
        ++removed;
      }
      else
      {
        result->append(shape->clone());
      }
    }
  }
  catch (...)
  {
    delete result;
    throw;
  }
  return {result, removed};
}

std::pair<geom::CompositeShape*, std::size_t> geom::CompositeShape::merge(const CompositeShape& other) const
{
  std::size_t removed = 0;
  CompositeShape* const result = new CompositeShape();
  try
  {
    for (std::size_t i = 0; i < size_; ++i)
    {
      if (containsBefore(*this, i))
      {
        ++removed;
      }
      else
      {
        result->append(shapes_[i]->clone());
      }
    }
    for (std::size_t i = 0; i < other.size_; ++i)
    {
      Shape* const p = other.shapes_[i];
      if (contains(p) || other.containsBefore(other, i))
      {
        ++removed;
      }
      else
      {
        result->append(p->clone());
      }
    }
  }
  catch (...)
  {
    delete result;
    throw;
  }
  return {result, removed};
}

std::pair<geom::CompositeShape*, std::size_t> geom::CompositeShape::merge(CompositeShape&& other) const
{
  std::size_t removed = 0;
  CompositeShape* const result = new CompositeShape();
  try
  {
    for (std::size_t i = 0; i < size_; ++i)
    {
      if (containsBefore(*this, i))
      {
        ++removed;
      }
      else
      {
        result->append(shapes_[i]->clone());
      }
    }
    const std::size_t other_size = other.size_;
    for (std::size_t i = 0; i < other_size; ++i)
    {
      Shape* const p = other.shapes_[i];
      if (contains(p))
      {
        ++removed;
      }
      else
      {
        result->append(p);
      }
    }
  }
  catch (...)
  {
    delete result;
    throw;
  }
  other.size_ = 0;
  return {result, removed};
}

std::size_t geom::CompositeShape::premerge()
{
  return merge();
}

std::pair<geom::CompositeShape*, std::size_t> geom::CompositeShape::premerge() const
{
  return merge();
}

std::size_t geom::CompositeShape::premerge(Shape* shape)
{
  if (shape == nullptr)
  {
    throw std::invalid_argument("Shape pointer is null");
  }
  if (contains(shape))
  {
    return 1;
  }
  prepend(shape);
  return 0;
}

std::size_t geom::CompositeShape::premerge(const CompositeShape& other)
{
  std::size_t removed = 0;
  for (std::size_t i = 0; i < other.size_; ++i)
  {
    Shape* const p = other.shapes_[i];
    if (contains(p) || other.containsBefore(other, i))
    {
      ++removed;
    }
    else
    {
      prepend(p->clone());
    }
  }
  return removed;
}

std::size_t geom::CompositeShape::premerge(CompositeShape&& other)
{
  return mergeAt(std::move(other), 0);
}

std::pair<geom::CompositeShape*, std::size_t> geom::CompositeShape::premerge(Shape* shape) const
{
  return mergeAt(shape, 0);
}

std::pair<geom::CompositeShape*, std::size_t> geom::CompositeShape::premerge(const CompositeShape& other) const
{
  return mergeAt(other, 0);
}

std::pair<geom::CompositeShape*, std::size_t> geom::CompositeShape::premerge(CompositeShape&& other) const
{
  return mergeAt(std::move(other), 0);
}

std::size_t geom::CompositeShape::mergeAt(Shape* shape, std::size_t index)
{
  if (shape == nullptr)
  {
    throw std::invalid_argument("Shape pointer is null");
  }
  if (index > size_)
  {
    throw std::out_of_range("Index out of range");
  }
  if (contains(shape))
  {
    return 1;
  }
  add(shape, index);
  return 0;
}

std::size_t geom::CompositeShape::mergeAt(const CompositeShape& other, std::size_t index)
{
  if (index > size_)
  {
    throw std::out_of_range("Index out of range");
  }
  std::size_t removed = 0;
  std::size_t current_index = index;
  for (std::size_t i = 0; i < other.size_; ++i)
  {
    Shape* const p = other.shapes_[i];
    if (contains(p) || other.containsBefore(other, i))
    {
      ++removed;
    }
    else
    {
      add(p->clone(), current_index);
      ++current_index;
    }
  }
  return removed;
}

std::size_t geom::CompositeShape::mergeAt(CompositeShape&& other, std::size_t index)
{
  if (index > size_)
  {
    throw std::out_of_range("Index out of range");
  }
  if (&other == this)
  {
    return 0;
  }
  std::size_t removed = 0;
  std::size_t current_index = index;
  const std::size_t other_size = other.size_;
  for (std::size_t i = 0; i < other_size; ++i)
  {
    Shape* const p = other.shapes_[i];
    if (contains(p))
    {
      ++removed;
    }
    else
    {
      add(p, current_index);
      ++current_index;
    }
  }
  other.size_ = 0;
  return removed;
}

std::pair<geom::CompositeShape*, std::size_t> geom::CompositeShape::mergeAt(Shape* shape, std::size_t index) const
{
  if (shape == nullptr)
  {
    throw std::invalid_argument("Shape pointer is null");
  }
  if (index > size_)
  {
    throw std::out_of_range("Index out of range");
  }
  CompositeShape* const result = new CompositeShape();
  std::size_t removed = 0;
  try
  {
    for (std::size_t i = 0; i < size_; ++i)
    {
      if (containsBefore(*this, i))
      {
        ++removed;
      }
      else
      {
        result->append(shapes_[i]->clone());
      }
    }
    if (contains(shape))
    {
      ++removed;
    }
    else
    {
      result->add(shape->clone(), index);
    }
  }
  catch (...)
  {
    delete result;
    throw;
  }
  return {result, removed};
}

std::pair<geom::CompositeShape*, std::size_t> geom::CompositeShape::mergeAt(
    const CompositeShape& other, std::size_t index) const
{
  if (index > size_)
  {
    throw std::out_of_range("Index out of range");
  }
  CompositeShape* const result = new CompositeShape();
  std::size_t removed = 0;
  try
  {
    for (std::size_t i = 0; i < size_; ++i)
    {
      if (containsBefore(*this, i))
      {
        ++removed;
      }
      else
      {
        result->append(shapes_[i]->clone());
      }
    }
    std::size_t current_index = index;
    for (std::size_t i = 0; i < other.size_; ++i)
    {
      Shape* const p = other.shapes_[i];
      if (contains(p) || other.containsBefore(other, i))
      {
        ++removed;
      }
      else
      {
        result->add(p->clone(), current_index);
        ++current_index;
      }
    }
  }
  catch (...)
  {
    delete result;
    throw;
  }
  return {result, removed};
}

std::pair<geom::CompositeShape*, std::size_t> geom::CompositeShape::mergeAt(
    CompositeShape&& other, std::size_t index) const
{
  if (index > size_)
  {
    throw std::out_of_range("Index out of range");
  }
  CompositeShape* const result = new CompositeShape();
  std::size_t removed = 0;
  try
  {
    for (std::size_t i = 0; i < size_; ++i)
    {
      if (containsBefore(*this, i))
      {
        ++removed;
      }
      else
      {
        result->append(shapes_[i]->clone());
      }
    }
    std::size_t current_index = index;
    const std::size_t other_size = other.size_;
    for (std::size_t i = 0; i < other_size; ++i)
    {
      Shape* const p = other.shapes_[i];
      if (contains(p))
      {
        ++removed;
      }
      else
      {
        result->add(p, current_index);
        ++current_index;
      }
    }
  }
  catch (...)
  {
    delete result;
    throw;
  }
  other.size_ = 0;
  return {result, removed};
}

geom::Shape*& geom::CompositeShape::first()
{
  return at(0);
}

geom::Shape* const& geom::CompositeShape::first() const
{
  return at(0);
}

geom::Shape*& geom::CompositeShape::last()
{
  if (size_ == 0)
  {
    throw std::out_of_range("CompositeShape is empty");
  }
  return at(size_ - 1);
}

geom::Shape* const& geom::CompositeShape::last() const
{
  if (size_ == 0)
  {
    throw std::out_of_range("CompositeShape is empty");
  }
  return at(size_ - 1);
}

geom::Shape*& geom::CompositeShape::at(std::size_t index)
{
  if (index >= size_)
  {
    throw std::out_of_range("Index out of range");
  }
  return shapes_[index];
}

geom::Shape* const& geom::CompositeShape::at(std::size_t index) const
{
  if (index >= size_)
  {
    throw std::out_of_range("Index out of range");
  }
  return shapes_[index];
}

geom::Shape*& geom::CompositeShape::get(std::size_t index)
{
  return at(index);
}

geom::Shape* const& geom::CompositeShape::get(std::size_t index) const
{
  return at(index);
}

void geom::CompositeShape::remove(std::size_t index)
{
  if (index >= size_)
  {
    throw std::out_of_range("Index out of range");
  }
  delete shapes_[index];
  for (std::size_t i = index; i + 1 < size_; ++i)
  {
    shapes_[i] = shapes_[i + 1];
  }
  --size_;
}

void geom::CompositeShape::dropFirst()
{
  if (size_ > 0)
  {
    remove(0);
  }
}

void geom::CompositeShape::dropLast()
{
  if (size_ > 0)
  {
    remove(size_ - 1);
  }
}

void geom::CompositeShape::clear()
{
  for (std::size_t i = 0; i < size_; ++i)
  {
    delete shapes_[i];
  }
  size_ = 0;
}

std::size_t geom::CompositeShape::size() const
{
  return size_;
}

bool geom::CompositeShape::empty() const
{
  return size_ == 0;
}

void geom::CompositeShape::reserve(std::size_t new_capacity)
{
  if (new_capacity <= capacity_)
  {
    return;
  }
  Shape** const new_shapes = new Shape*[new_capacity];
  for (std::size_t i = 0; i < size_; ++i)
  {
    new_shapes[i] = shapes_[i];
  }
  delete[] shapes_;
  shapes_ = new_shapes;
  capacity_ = new_capacity;
}

void geom::CompositeShape::shrink()
{
  if (capacity_ == size_)
  {
    return;
  }
  if (size_ == 0)
  {
    delete[] shapes_;
    shapes_ = nullptr;
    capacity_ = 0;
    return;
  }
  Shape** const new_shapes = new Shape*[size_];
  for (std::size_t i = 0; i < size_; ++i)
  {
    new_shapes[i] = shapes_[i];
  }
  delete[] shapes_;
  shapes_ = new_shapes;
  capacity_ = size_;
}

std::size_t geom::CompositeShape::capacity() const
{
  return capacity_;
}

void geom::CompositeShape::ensureCapacity(std::size_t needed)
{
  if (needed <= capacity_)
  {
    return;
  }
  std::size_t new_capacity = capacity_ == 0 ? INITIAL_CAPACITY : capacity_ * CAPACITY_MULTIPLIER;
  while (new_capacity < needed)
  {
    new_capacity *= CAPACITY_MULTIPLIER;
  }
  reserve(new_capacity);
}

void geom::CompositeShape::swap(CompositeShape& other) noexcept
{
  std::swap(shapes_, other.shapes_);
  std::swap(size_, other.size_);
  std::swap(capacity_, other.capacity_);
}

bool geom::CompositeShape::contains(Shape* shape) const noexcept
{
  for (std::size_t i = 0; i < size_; ++i)
  {
    if (shapes_[i] == shape)
    {
      return true;
    }
  }
  return false;
}

bool geom::CompositeShape::containsBefore(const CompositeShape& other, std::size_t index) const noexcept
{
  for (std::size_t i = 0; i < index; ++i)
  {
    if (other.shapes_[i] == other.shapes_[index])
    {
      return true;
    }
  }
  return false;
}

void geom::CompositeShape::stealAllFrom(CompositeShape& other)
{
  if (&other == this)
  {
    return;
  }
  const std::size_t other_size = other.size_;
  if (other_size == 0)
  {
    return;
  }
  ensureCapacity(size_ + other_size);
  for (std::size_t i = 0; i < other_size; ++i)
  {
    shapes_[size_ + i] = other.shapes_[i];
  }
  size_ += other_size;
  other.size_ = 0;
}
