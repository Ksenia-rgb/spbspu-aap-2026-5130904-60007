#include "composite-shape.hpp"
#include <algorithm>
#include <stdexcept>

pingol::CompositeShape::CompositeShape() noexcept:
  shapes_(nullptr),
  size_(0)
{}

pingol::CompositeShape::CompositeShape(const CompositeShape & other):
  shapes_(other.size_ > 0 ? new Shape *[other.size_] : nullptr),
  size_(0)
{
  try
  {
    for (std::size_t i = 0; i < other.size_; ++i)
    {
      shapes_[i] = other.shapes_[i]->clone();
      ++size_;
    }
  }
  catch (...)
  {
    clear();
    throw;
  }
}

pingol::CompositeShape::CompositeShape(CompositeShape && other) noexcept:
  shapes_(other.shapes_),
  size_(other.size_)
{
  other.shapes_ = nullptr;
  other.size_ = 0;
}

pingol::CompositeShape::~CompositeShape()
{
  clear();
}

pingol::CompositeShape & pingol::CompositeShape::operator=(const CompositeShape & other)
{
  if (this != &other)
  {
    CompositeShape temp(other);
    swap(temp);
  }
  return *this;
}

pingol::CompositeShape & pingol::CompositeShape::operator=(CompositeShape && other) noexcept
{
  if (this != &other)
  {
    clear();
    swap(other);
  }
  return *this;
}

void pingol::CompositeShape::swap(CompositeShape & other) noexcept
{
  std::swap(shapes_, other.shapes_);
  std::swap(size_, other.size_);
}

void pingol::CompositeShape::preappend(const Shape & shape)
{
  add(0, shape);
}

void pingol::CompositeShape::append(const Shape & shape)
{
  add(size_, shape);
}

void pingol::CompositeShape::add(std::size_t index, const Shape & shape)
{
  if (index > size_)
  {
    throw std::out_of_range("Index out of range in CompositeShape::add");
  }

  Shape ** new_shapes = new Shape *[size_ + 1];
  Shape * cloned = nullptr;
  try
  {
    cloned = shape.clone();
  }
  catch (...)
  {
    delete[] new_shapes;
    throw;
  }

  for (std::size_t i = 0; i < index; ++i)
  {
    new_shapes[i] = shapes_[i];
  }
  new_shapes[index] = cloned;
  for (std::size_t i = index; i < size_; ++i)
  {
    new_shapes[i + 1] = shapes_[i];
  }

  delete[] shapes_;
  shapes_ = new_shapes;
  ++size_;
}

void pingol::CompositeShape::merge(const CompositeShape & other)
{
  mergeAt(size_, other);
}

void pingol::CompositeShape::merge(CompositeShape && other)
{
  mergeAt(size_, std::move(other));
}

void pingol::CompositeShape::mergeAt(std::size_t index, const CompositeShape & other)
{
  if (index > size_)
  {
    throw std::out_of_range("Index out of range in CompositeShape::mergeAt");
  }
  if (other.empty())
  {
    return;
  }
  CompositeShape copy(other);
  mergeAt(index, std::move(copy));
}

void pingol::CompositeShape::mergeAt(std::size_t index, CompositeShape && other)
{
  if (index > size_)
  {
    throw std::out_of_range("Index out of range in CompositeShape::mergeAt");
  }
  if (this == &other)
  {
    throw std::invalid_argument("Cannot move-merge CompositeShape into itself");
  }
  if (other.empty())
  {
    return;
  }

  const std::size_t total = size_ + other.size_;
  Shape ** new_shapes = new Shape *[total];

  for (std::size_t i = 0; i < index; ++i)
  {
    new_shapes[i] = shapes_[i];
  }
  for (std::size_t i = 0; i < other.size_; ++i)
  {
    new_shapes[index + i] = other.shapes_[i];
  }
  for (std::size_t i = index; i < size_; ++i)
  {
    new_shapes[other.size_ + i] = shapes_[i];
  }

  delete[] shapes_;
  shapes_ = new_shapes;
  size_ = total;

  delete[] other.shapes_;
  other.shapes_ = nullptr;
  other.size_ = 0;
}

pingol::Shape & pingol::CompositeShape::first()
{
  return at(0);
}

const pingol::Shape & pingol::CompositeShape::first() const
{
  return at(0);
}

pingol::Shape & pingol::CompositeShape::last()
{
  if (empty())
  {
    throw std::out_of_range("CompositeShape is empty");
  }
  return *shapes_[size_ - 1];
}

const pingol::Shape & pingol::CompositeShape::last() const
{
  if (empty())
  {
    throw std::out_of_range("CompositeShape is empty");
  }
  return *shapes_[size_ - 1];
}

pingol::Shape & pingol::CompositeShape::at(std::size_t index)
{
  if (index >= size_)
  {
    throw std::out_of_range("Index out of range in CompositeShape::at");
  }
  return *shapes_[index];
}

const pingol::Shape & pingol::CompositeShape::at(std::size_t index) const
{
  if (index >= size_)
  {
    throw std::out_of_range("Index out of range in CompositeShape::at");
  }
  return *shapes_[index];
}

pingol::Shape & pingol::CompositeShape::get(std::size_t index) noexcept
{
  return *shapes_[index];
}

const pingol::Shape & pingol::CompositeShape::get(std::size_t index) const noexcept
{
  return *shapes_[index];
}

void pingol::CompositeShape::remove(std::size_t index)
{
  if (index >= size_)
  {
    throw std::out_of_range("Index out of range in CompositeShape::remove");
  }

  if (size_ == 1)
  {
    clear();
    return;
  }

  Shape ** new_shapes = new Shape *[size_ - 1];
  for (std::size_t i = 0; i < index; ++i)
  {
    new_shapes[i] = shapes_[i];
  }
  for (std::size_t i = index + 1; i < size_; ++i)
  {
    new_shapes[i - 1] = shapes_[i];
  }

  delete shapes_[index];
  delete[] shapes_;
  shapes_ = new_shapes;
  --size_;
}

void pingol::CompositeShape::dropFirst()
{
  remove(0);
}

void pingol::CompositeShape::dropLast()
{
  if (empty())
  {
    throw std::out_of_range("CompositeShape is empty");
  }
  remove(size_ - 1);
}

void pingol::CompositeShape::clear() noexcept
{
  for (std::size_t i = 0; i < size_; ++i)
  {
    delete shapes_[i];
  }
  delete[] shapes_;
  shapes_ = nullptr;
  size_ = 0;
}

std::size_t pingol::CompositeShape::size() const noexcept
{
  return size_;
}

bool pingol::CompositeShape::empty() const noexcept
{
  return size_ == 0;
}

double pingol::CompositeShape::getArea() const
{
  double total_area = 0.0;
  for (std::size_t i = 0; i < size_; ++i)
  {
    total_area += shapes_[i]->getArea();
  }
  return total_area;
}

pingol::rectangle_t pingol::CompositeShape::getFrameRect() const
{
  if (empty())
  {
    return {0.0, 0.0, {0.0, 0.0}};
  }

  const rectangle_t first_rect = shapes_[0]->getFrameRect();
  double min_x = first_rect.pos.x - first_rect.width / 2.0;
  double max_x = first_rect.pos.x + first_rect.width / 2.0;
  double min_y = first_rect.pos.y - first_rect.height / 2.0;
  double max_y = first_rect.pos.y + first_rect.height / 2.0;

  for (std::size_t i = 1; i < size_; ++i)
  {
    const rectangle_t rect = shapes_[i]->getFrameRect();
    min_x = std::min(min_x, rect.pos.x - rect.width / 2.0);
    max_x = std::max(max_x, rect.pos.x + rect.width / 2.0);
    min_y = std::min(min_y, rect.pos.y - rect.height / 2.0);
    max_y = std::max(max_y, rect.pos.y + rect.height / 2.0);
  }

  return {max_x - min_x, max_y - min_y, {(min_x + max_x) / 2.0, (min_y + max_y) / 2.0}};
}

void pingol::CompositeShape::move(const point_t & new_pos)
{
  const point_t center = getFrameRect().pos;
  move(new_pos.x - center.x, new_pos.y - center.y);
}

void pingol::CompositeShape::move(double dx, double dy)
{
  for (std::size_t i = 0; i < size_; ++i)
  {
    shapes_[i]->move(dx, dy);
  }
}

void pingol::CompositeShape::scale(double k)
{
  if (k <= 0.0)
  {
    throw std::invalid_argument("Scale factor must be positive");
  }
  const point_t center = getFrameRect().pos;
  for (std::size_t i = 0; i < size_; ++i)
  {
    const point_t shape_pos = shapes_[i]->getFrameRect().pos;
    shapes_[i]->move(center);
    shapes_[i]->scale(k);
    const double dx = (shape_pos.x - center.x) * k;
    const double dy = (shape_pos.y - center.y) * k;
    shapes_[i]->move(dx, dy);
  }
}

pingol::Shape * pingol::CompositeShape::clone() const
{
  return new CompositeShape(*this);
}
