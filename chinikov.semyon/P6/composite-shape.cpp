#include "composite-shape.hpp"
#include "../common/shape.hpp"
#include <cstddef>
#include <stdexcept>
#include <utility>

namespace chinikov {
  namespace detail {
    bool containsAddress(const Shape *const *shapes, std::size_t size, const Shape *target) noexcept
    {
      for (std::size_t i = 0; i < size; ++i) {
        if (shapes[i] == target) {
          return true;
        }
      }
      return false;
    }

    std::size_t partitionUniqueRvalue(const Shape *const *existing, std::size_t existing_size, Shape **incoming,
        std::size_t incoming_size, std::size_t &kept_count) noexcept
    {
      kept_count = 0;
      std::size_t duplicates = 0;
      for (std::size_t i = 0; i < incoming_size; ++i) {
        const bool in_existing = containsAddress(existing, existing_size, incoming[i]);
        const bool in_kept = containsAddress(incoming, kept_count, incoming[i]);
        if (in_existing || in_kept) {
          delete incoming[i];
          incoming[i] = nullptr;
          ++duplicates;
        } else {
          incoming[kept_count] = incoming[i];
          ++kept_count;
        }
      }
      for (std::size_t i = kept_count; i < incoming_size; ++i) {
        incoming[i] = nullptr;
      }
      return duplicates;
    }
  }
}

chinikov::CompositeShape::CompositeShape():
  size_(0),
  capacity_(0),
  shapes_(nullptr)
{}

chinikov::CompositeShape::CompositeShape(const CompositeShape &other):
  size_(other.size_),
  capacity_(other.size_),
  shapes_(other.size_ > 0 ? new Shape *[other.size_] : nullptr)
{
  std::size_t created = 0;
  try {
    for (; created < size_; ++created) {
      shapes_[created] = other.shapes_[created]->clone();
    }
  } catch (...) {
    for (std::size_t i = 0; i < created; ++i) {
      delete shapes_[i];
    }
    delete[] shapes_;
    throw;
  }
}

chinikov::CompositeShape::CompositeShape(CompositeShape &&other) noexcept:
  size_(other.size_),
  capacity_(other.capacity_),
  shapes_(other.shapes_)
{
  other.size_ = 0;
  other.capacity_ = 0;
  other.shapes_ = nullptr;
}

chinikov::CompositeShape::~CompositeShape()
{
  clear();
  delete[] shapes_;
}

chinikov::CompositeShape &chinikov::CompositeShape::operator=(const CompositeShape &other)
{
  if (this != &other) {
    CompositeShape temp(other);
    swap(temp);
  }
  return *this;
}

chinikov::CompositeShape &chinikov::CompositeShape::operator=(CompositeShape &&other) noexcept
{
  if (this != &other) {
    CompositeShape temp(std::move(other));
    swap(temp);
  }
  return *this;
}

void chinikov::CompositeShape::preappend(const Shape *shape)
{
  add(0, shape);
}

void chinikov::CompositeShape::preappend(const CompositeShape &other)
{
  add(0, other);
}

void chinikov::CompositeShape::preappend(CompositeShape &&other)
{
  add(0, std::move(other));
}

chinikov::CompositeShape chinikov::CompositeShape::preappend(const Shape *shape) const
{
  return add(0, shape);
}

chinikov::CompositeShape chinikov::CompositeShape::preappend(const CompositeShape &other) const
{
  return add(0, other);
}

chinikov::CompositeShape chinikov::CompositeShape::preappend(CompositeShape &&other) const
{
  return add(0, std::move(other));
}

void chinikov::CompositeShape::append(const Shape *shape)
{
  add(size_, shape);
}

void chinikov::CompositeShape::append(const CompositeShape &other)
{
  add(size_, other);
}

void chinikov::CompositeShape::append(CompositeShape &&other)
{
  add(size_, std::move(other));
}

chinikov::CompositeShape chinikov::CompositeShape::append(const Shape *shape) const
{
  return add(size_, shape);
}

chinikov::CompositeShape chinikov::CompositeShape::append(const CompositeShape &other) const
{
  return add(size_, other);
}

chinikov::CompositeShape chinikov::CompositeShape::append(CompositeShape &&other) const
{
  return add(size_, std::move(other));
}

void chinikov::CompositeShape::add(std::size_t index, const Shape *shape)
{
  if (shape == nullptr) {
    throw std::invalid_argument("Shape pointer cannot be null");
  }
  if (index > size_) {
    throw std::out_of_range("Index out of range");
  }
  if (size_ == capacity_) {
    constexpr std::size_t growth_factor = 2;
    const std::size_t new_capacity = (capacity_ == 0) ? 1 : capacity_ * growth_factor;
    reserve(new_capacity);
  }
  Shape *const cloned = shape->clone();
  for (std::size_t i = size_; i > index; --i) {
    shapes_[i] = shapes_[i - 1];
  }
  shapes_[index] = cloned;
  ++size_;
}

void chinikov::CompositeShape::add(std::size_t index, const CompositeShape &other)
{
  if (index > size_) {
    throw std::out_of_range("Index out of range");
  }
  CompositeShape temp(other);
  add(index, std::move(temp));
}

void chinikov::CompositeShape::add(std::size_t index, CompositeShape &&other)
{
  if (index > size_) {
    throw std::out_of_range("Index out of range");
  }
  if (this == &other || other.size_ == 0) {
    return;
  }
  reserve(size_ + other.size_);
  for (std::size_t i = size_; i > index; --i) {
    shapes_[i + other.size_ - 1] = shapes_[i - 1];
  }
  for (std::size_t j = 0; j < other.size_; ++j) {
    shapes_[index + j] = other.shapes_[j];
    other.shapes_[j] = nullptr;
  }
  size_ += other.size_;
  other.size_ = 0;
}

chinikov::CompositeShape chinikov::CompositeShape::add(std::size_t index, const Shape *shape) const
{
  CompositeShape result(*this);
  result.add(index, shape);
  return result;
}

chinikov::CompositeShape chinikov::CompositeShape::add(std::size_t index, const CompositeShape &other) const
{
  CompositeShape result(*this);
  result.add(index, other);
  return result;
}

chinikov::CompositeShape chinikov::CompositeShape::add(std::size_t index, CompositeShape &&other) const
{
  CompositeShape result(*this);
  result.add(index, std::move(other));
  return result;
}

std::size_t chinikov::CompositeShape::merge()
{
  std::size_t write_idx = 0;
  std::size_t removed = 0;
  for (std::size_t read_idx = 0; read_idx < size_; ++read_idx) {
    if (detail::containsAddress(shapes_, write_idx, shapes_[read_idx])) {
      delete shapes_[read_idx];
      ++removed;
    } else {
      shapes_[write_idx] = shapes_[read_idx];
      ++write_idx;
    }
  }
  for (std::size_t i = write_idx; i < size_; ++i) {
    shapes_[i] = nullptr;
  }
  size_ = write_idx;
  return removed;
}

std::pair< chinikov::CompositeShape, std::size_t > chinikov::CompositeShape::merge() const
{
  CompositeShape result(*this);
  const std::size_t removed = result.merge();
  return {std::move(result), removed};
}

std::size_t chinikov::CompositeShape::merge(const Shape *shape)
{
  return mergeAt(size_, shape);
}

std::size_t chinikov::CompositeShape::merge(const CompositeShape &other)
{
  return mergeAt(size_, other);
}

std::size_t chinikov::CompositeShape::merge(CompositeShape &&other)
{
  return mergeAt(size_, std::move(other));
}

std::pair< chinikov::CompositeShape, std::size_t > chinikov::CompositeShape::merge(const Shape *shape) const
{
  return mergeAt(size_, shape);
}

std::pair< chinikov::CompositeShape, std::size_t > chinikov::CompositeShape::merge(const CompositeShape &other) const
{
  return mergeAt(size_, other);
}

std::pair< chinikov::CompositeShape, std::size_t > chinikov::CompositeShape::merge(CompositeShape &&other) const
{
  return mergeAt(size_, std::move(other));
}

std::size_t chinikov::CompositeShape::premerge(const Shape *shape)
{
  return mergeAt(0, shape);
}

std::size_t chinikov::CompositeShape::premerge(const CompositeShape &other)
{
  return mergeAt(0, other);
}

std::size_t chinikov::CompositeShape::premerge(CompositeShape &&other)
{
  return mergeAt(0, std::move(other));
}

std::pair< chinikov::CompositeShape, std::size_t > chinikov::CompositeShape::premerge(const Shape *shape) const
{
  return mergeAt(0, shape);
}

std::pair< chinikov::CompositeShape, std::size_t > chinikov::CompositeShape::premerge(const CompositeShape &other) const
{
  return mergeAt(0, other);
}

std::pair< chinikov::CompositeShape, std::size_t > chinikov::CompositeShape::premerge(CompositeShape &&other) const
{
  return mergeAt(0, std::move(other));
}

std::size_t chinikov::CompositeShape::mergeAt(std::size_t index, const Shape *shape)
{
  if (shape == nullptr) {
    throw std::invalid_argument("Shape pointer cannot be null");
  }
  if (index > size_) {
    throw std::out_of_range("Index out of range");
  }
  if (detail::containsAddress(shapes_, size_, shape)) {
    return 1;
  }
  add(index, shape);
  return 0;
}

std::size_t chinikov::CompositeShape::mergeAt(std::size_t index, const CompositeShape &other)
{
  if (index > size_) {
    throw std::out_of_range("Index out of range");
  }
  if (other.size_ == 0) {
    return 0;
  }
  CompositeShape unique_temp;
  unique_temp.reserve(other.size_);
  std::size_t duplicates = 0;
  for (std::size_t j = 0; j < other.size_; ++j) {
    const bool in_existing = detail::containsAddress(shapes_, size_, other.shapes_[j]);
    const bool in_prev_other = detail::containsAddress(other.shapes_, j, other.shapes_[j]);
    if (in_existing || in_prev_other) {
      ++duplicates;
    } else {
      unique_temp.append(other.shapes_[j]);
    }
  }
  add(index, std::move(unique_temp));
  return duplicates;
}

std::size_t chinikov::CompositeShape::mergeAt(std::size_t index, CompositeShape &&other)
{
  if (index > size_) {
    throw std::out_of_range("Index out of range");
  }
  if (this == &other) {
    return size_;
  }
  if (other.size_ == 0) {
    return 0;
  }
  reserve(size_ + other.size_);
  std::size_t kept_count = 0;
  const std::size_t duplicates = detail::partitionUniqueRvalue(shapes_, size_, other.shapes_, other.size_, kept_count);
  other.size_ = kept_count;
  add(index, std::move(other));
  return duplicates;
}

std::pair< chinikov::CompositeShape, std::size_t > chinikov::CompositeShape::mergeAt(
    std::size_t index, const Shape *shape) const
{
  if (shape == nullptr) {
    throw std::invalid_argument("Shape pointer cannot be null");
  }
  if (index > size_) {
    throw std::out_of_range("Index out of range");
  }
  CompositeShape result(*this);
  if (detail::containsAddress(shapes_, size_, shape)) {
    return {std::move(result), 1};
  }
  result.add(index, shape);
  return {std::move(result), 0};
}
std::pair< chinikov::CompositeShape, std::size_t > chinikov::CompositeShape::mergeAt(
    std::size_t index, const CompositeShape &other) const
{
  if (index > size_) {
    throw std::out_of_range("Index out of range");
  }
  CompositeShape result(*this);
  CompositeShape unique_temp;
  unique_temp.reserve(other.size_);
  std::size_t duplicates = 0;
  for (std::size_t j = 0; j < other.size_; ++j) {
    const bool in_existing = detail::containsAddress(shapes_, size_, other.shapes_[j]);
    const bool in_prev_other = detail::containsAddress(other.shapes_, j, other.shapes_[j]);
    if (in_existing || in_prev_other) {
      ++duplicates;
    } else {
      unique_temp.append(other.shapes_[j]);
    }
  }
  result.add(index, std::move(unique_temp));
  return {std::move(result), duplicates};
}
std::pair< chinikov::CompositeShape, std::size_t > chinikov::CompositeShape::mergeAt(
    std::size_t index, CompositeShape &&other) const
{
  if (index > size_) {
    throw std::out_of_range("Index out of range");
  }
  CompositeShape result(*this);
  result.reserve(result.size_ + other.size_);
  std::size_t kept_count = 0;
  const std::size_t duplicates = detail::partitionUniqueRvalue(shapes_, size_, other.shapes_, other.size_, kept_count);
  other.size_ = kept_count;
  result.add(index, std::move(other));
  return {std::move(result), duplicates};
}
chinikov::Shape &chinikov::CompositeShape::first()
{
  return at(0);
}
const chinikov::Shape &chinikov::CompositeShape::first() const
{
  return at(0);
}
chinikov::Shape &chinikov::CompositeShape::last()
{
  return const_cast< Shape & >(static_cast< const CompositeShape & >(*this).last());
}
const chinikov::Shape &chinikov::CompositeShape::last() const
{
  if (empty()) {
    throw std::out_of_range("CompositeShape is empty");
  }
  return *shapes_[size_ - 1];
}
chinikov::Shape &chinikov::CompositeShape::at(std::size_t index)
{
  return const_cast< Shape & >(static_cast< const CompositeShape & >(*this).at(index));
}
const chinikov::Shape &chinikov::CompositeShape::at(std::size_t index) const
{
  if (index >= size_) {
    throw std::out_of_range("Index out of range");
  }
  return *shapes_[index];
}
chinikov::Shape &chinikov::CompositeShape::get(std::size_t index) noexcept
{
  return const_cast< Shape & >(static_cast< const CompositeShape & >(*this).get(index));
}
const chinikov::Shape &chinikov::CompositeShape::get(std::size_t index) const noexcept
{
  return *shapes_[index];
}
void chinikov::CompositeShape::remove(std::size_t index)
{
  if (index >= size_) {
    throw std::out_of_range("Index out of range");
  }
  delete shapes_[index];
  for (std::size_t i = index; i + 1 < size_; ++i) {
    shapes_[i] = shapes_[i + 1];
  }
  --size_;
  shapes_[size_] = nullptr;
}
void chinikov::CompositeShape::dropFirst()
{
  if (empty()) {
    throw std::out_of_range("CompositeShape is empty");
  }
  remove(0);
}
void chinikov::CompositeShape::dropLast()
{
  if (empty()) {
    throw std::out_of_range("CompositeShape is empty");
  }
  remove(size_ - 1);
}
void chinikov::CompositeShape::clear() noexcept
{
  for (std::size_t i = 0; i < size_; ++i) {
    delete shapes_[i];
    shapes_[i] = nullptr;
  }
  size_ = 0;
}
std::size_t chinikov::CompositeShape::size() const noexcept
{
  return size_;
}
bool chinikov::CompositeShape::empty() const noexcept
{
  return size_ == 0;
}
void chinikov::CompositeShape::reserve(std::size_t new_capacity)
{
  if (new_capacity <= capacity_) {
    return;
  }
  Shape **const new_shapes = new Shape *[new_capacity];
  for (std::size_t i = 0; i < size_; ++i) {
    new_shapes[i] = shapes_[i];
  }
  delete[] shapes_;
  shapes_ = new_shapes;
  capacity_ = new_capacity;
}
void chinikov::CompositeShape::shrink()
{
  if (size_ == capacity_) {
    return;
  }
  if (size_ == 0) {
    delete[] shapes_;
    shapes_ = nullptr;
    capacity_ = 0;
    return;
  }
  Shape **const new_shapes = new Shape *[size_];
  for (std::size_t i = 0; i < size_; ++i) {
    new_shapes[i] = shapes_[i];
  }
  delete[] shapes_;
  shapes_ = new_shapes;
  capacity_ = size_;
}
std::size_t chinikov::CompositeShape::capacity() const noexcept
{
  return capacity_;
}
void chinikov::CompositeShape::swap(CompositeShape &other) noexcept
{
  std::swap(size_, other.size_);
  std::swap(capacity_, other.capacity_);
  std::swap(shapes_, other.shapes_);
}
