#include "composite-shape.hpp"
#include <algorithm>
#include <stdexcept>
#include <utility>

namespace {
  bool containsAddress(const baskakov::Shape* const* shapes, std::size_t count, const baskakov::Shape* target) noexcept
  {
    for (std::size_t i = 0; i < count; ++i) {
      if (shapes[i] == target) {
        return true;
      }
    }
    return false;
  }
}

baskakov::CompositeShape::CompositeShape() noexcept:
  shapes_(nullptr),
  size_(0),
  capacity_(0)
{}

baskakov::CompositeShape::CompositeShape(const CompositeShape& other):
  shapes_(other.size_ > 0 ? new Shape*[other.size_] : nullptr),
  size_(0),
  capacity_(other.size_)
{
  try {
    for (std::size_t i = 0; i < other.size_; ++i) {
      shapes_[i] = other.shapes_[i]->clone();
      ++size_;
    }
  } catch (...) {
    clear();
    delete[] shapes_;
    throw;
  }
}

baskakov::CompositeShape::CompositeShape(CompositeShape&& other) noexcept:
  shapes_(other.shapes_),
  size_(other.size_),
  capacity_(other.capacity_)
{
  other.shapes_ = nullptr;
  other.size_ = 0;
  other.capacity_ = 0;
}

baskakov::CompositeShape::~CompositeShape()
{
  clear();
  delete[] shapes_;
}

baskakov::CompositeShape& baskakov::CompositeShape::operator=(const CompositeShape& other)
{
  if (this != &other) {
    CompositeShape temp(other);
    swap(temp);
  }
  return *this;
}

baskakov::CompositeShape& baskakov::CompositeShape::operator=(CompositeShape&& other) noexcept
{
  if (this != &other) {
    CompositeShape temp(std::move(other));
    swap(temp);
  }
  return *this;
}

void baskakov::CompositeShape::preappend(Shape* shape)
{
  add(0, shape);
}

void baskakov::CompositeShape::preappend(const Shape& shape)
{
  add(0, shape);
}

void baskakov::CompositeShape::preappend(const CompositeShape& other)
{
  add(0, other);
}

void baskakov::CompositeShape::preappend(CompositeShape&& other)
{
  add(0, std::move(other));
}

baskakov::CompositeShape baskakov::CompositeShape::preappend(const Shape& shape) const
{
  return add(0, shape);
}

baskakov::CompositeShape baskakov::CompositeShape::preappend(const CompositeShape& other) const
{
  return add(0, other);
}

void baskakov::CompositeShape::append(Shape* shape)
{
  add(size_, shape);
}

void baskakov::CompositeShape::append(const Shape& shape)
{
  add(size_, shape);
}

void baskakov::CompositeShape::append(const CompositeShape& other)
{
  add(size_, other);
}

void baskakov::CompositeShape::append(CompositeShape&& other)
{
  add(size_, std::move(other));
}

baskakov::CompositeShape baskakov::CompositeShape::append(const Shape& shape) const
{
  return add(size_, shape);
}

baskakov::CompositeShape baskakov::CompositeShape::append(const CompositeShape& other) const
{
  return add(size_, other);
}

void baskakov::CompositeShape::add(std::size_t index, Shape* shape)
{
  if (shape == nullptr) {
    throw std::invalid_argument("Null shape pointer");
  }
  if (index > size_) {
    throw std::out_of_range("Index out of range");
  }
  shiftAndInsert(index, &shape, 1);
}

void baskakov::CompositeShape::add(std::size_t index, const Shape& shape)
{
  if (index > size_) {
    throw std::out_of_range("Index out of range");
  }
  Shape* const copy = shape.clone();
  try {
    add(index, copy);
  } catch (...) {
    delete copy;
    throw;
  }
}

void baskakov::CompositeShape::add(std::size_t index, const CompositeShape& other)
{
  if (index > size_) {
    throw std::out_of_range("Index out of range");
  }
  if (other.empty()) {
    return;
  }
  CompositeShape temp(other);
  add(index, std::move(temp));
}

void baskakov::CompositeShape::add(std::size_t index, CompositeShape&& other)
{
  if (index > size_) {
    throw std::out_of_range("Index out of range");
  }
  if ((this == &other) || other.empty()) {
    return;
  }
  shiftAndInsert(index, other.shapes_, other.size_);
  for (std::size_t i = 0; i < other.size_; ++i) {
    other.shapes_[i] = nullptr;
  }
  other.size_ = 0;
}

baskakov::CompositeShape baskakov::CompositeShape::add(std::size_t index, const Shape& shape) const
{
  CompositeShape result(*this);
  result.add(index, shape);
  return result;
}

baskakov::CompositeShape baskakov::CompositeShape::add(std::size_t index, const CompositeShape& other) const
{
  CompositeShape result(*this);
  result.add(index, other);
  return result;
}

std::size_t baskakov::CompositeShape::premerge()
{
  return merge();
}

std::pair< baskakov::CompositeShape, std::size_t > baskakov::CompositeShape::premerge() const
{
  return merge();
}

std::size_t baskakov::CompositeShape::premerge(Shape* shape)
{
  return mergeAt(0, shape);
}

std::size_t baskakov::CompositeShape::premerge(const Shape& shape)
{
  return mergeAt(0, shape);
}

std::size_t baskakov::CompositeShape::premerge(const CompositeShape& other)
{
  return mergeAt(0, other);
}

std::size_t baskakov::CompositeShape::premerge(CompositeShape&& other)
{
  return mergeAt(0, std::move(other));
}

std::pair< baskakov::CompositeShape, std::size_t > baskakov::CompositeShape::premerge(const Shape& shape) const
{
  return mergeAt(0, shape);
}

std::pair< baskakov::CompositeShape, std::size_t > baskakov::CompositeShape::premerge(const CompositeShape& other) const
{
  return mergeAt(0, other);
}

std::size_t baskakov::CompositeShape::merge()
{
  std::size_t dummy_index = size_;
  return deduplicateUpTo(dummy_index);
}

std::pair< baskakov::CompositeShape, std::size_t > baskakov::CompositeShape::merge() const
{
  return makeMergedAt(size_, nullptr, 0);
}

std::size_t baskakov::CompositeShape::merge(Shape* shape)
{
  return mergeAt(size_, shape);
}

std::size_t baskakov::CompositeShape::merge(const Shape& shape)
{
  return mergeAt(size_, shape);
}

std::size_t baskakov::CompositeShape::merge(const CompositeShape& other)
{
  return mergeAt(size_, other);
}

std::size_t baskakov::CompositeShape::merge(CompositeShape&& other)
{
  return mergeAt(size_, std::move(other));
}

std::pair< baskakov::CompositeShape, std::size_t > baskakov::CompositeShape::merge(const Shape& shape) const
{
  return mergeAt(size_, shape);
}

std::pair< baskakov::CompositeShape, std::size_t > baskakov::CompositeShape::merge(const CompositeShape& other) const
{
  return mergeAt(size_, other);
}

std::size_t baskakov::CompositeShape::mergeAt()
{
  return merge();
}

std::pair< baskakov::CompositeShape, std::size_t > baskakov::CompositeShape::mergeAt() const
{
  return merge();
}

std::size_t baskakov::CompositeShape::mergeAt(std::size_t index, Shape* shape)
{
  if (shape == nullptr) {
    throw std::invalid_argument("Null shape pointer");
  }
  if (index > size_) {
    throw std::out_of_range("Index out of range");
  }
  const std::size_t removed = deduplicateUpTo(index);
  if (containsAddress(shapes_, size_, shape)) {
    return removed + 1;
  }
  shiftAndInsert(index, &shape, 1);
  return removed;
}

std::size_t baskakov::CompositeShape::mergeAt(std::size_t index, const Shape& shape)
{
  if (index > size_) {
    throw std::out_of_range("Index out of range");
  }
  if (containsAddress(shapes_, size_, &shape)) {
    return deduplicateUpTo(index) + 1;
  }
  Shape* const copy = shape.clone();
  try {
    ensureCapacity(size_ + 1);
  } catch (...) {
    delete copy;
    throw;
  }
  const std::size_t removed = deduplicateUpTo(index);
  shiftAndInsert(index, &copy, 1);
  return removed;
}

std::size_t baskakov::CompositeShape::mergeAt(std::size_t index, const CompositeShape& other)
{
  if (index > size_) {
    throw std::out_of_range("Index out of range");
  }
  if (this == &other) {
    const std::size_t other_size = other.size_;
    return deduplicateUpTo(index) + other_size;
  }
  if (other.empty()) {
    return deduplicateUpTo(index);
  }

  const Shape** const to_clone = new const Shape*[other.size_];
  std::size_t clone_count = 0;
  std::size_t dup_count = 0;
  for (std::size_t i = 0; i < other.size_; ++i) {
    if (containsAddress(shapes_, size_, other.shapes_[i]) || containsAddress(to_clone, clone_count, other.shapes_[i])) {
      ++dup_count;
    } else {
      to_clone[clone_count++] = other.shapes_[i];
    }
  }

  CompositeShape temp;
  try {
    temp.reserve(clone_count);
    for (std::size_t i = 0; i < clone_count; ++i) {
      temp.shapes_[temp.size_++] = to_clone[i]->clone();
    }
    ensureCapacity(size_ + temp.size_);
  } catch (...) {
    delete[] to_clone;
    throw;
  }

  delete[] to_clone;
  dup_count += deduplicateUpTo(index);
  if (!temp.empty()) {
    add(index, std::move(temp));
  }
  return dup_count;
}

std::size_t baskakov::CompositeShape::mergeAt(std::size_t index, CompositeShape&& other)
{
  if (index > size_) {
    throw std::out_of_range("Index out of range");
  }
  if (this == &other) {
    return merge();
  }
  if (other.empty()) {
    return deduplicateUpTo(index);
  }

  Shape** const to_insert = new Shape*[other.size_];
  std::size_t insert_count = 0;
  std::size_t dup_count = 0;
  for (std::size_t i = 0; i < other.size_; ++i) {
    if (containsAddress(shapes_, size_, other.shapes_[i])
        || containsAddress(to_insert, insert_count, other.shapes_[i])) {
      ++dup_count;
    } else {
      to_insert[insert_count++] = other.shapes_[i];
    }
  }

  try {
    ensureCapacity(size_ + insert_count);
  } catch (...) {
    delete[] to_insert;
    throw;
  }

  dup_count += deduplicateUpTo(index);
  if (insert_count > 0) {
    shiftAndInsert(index, to_insert, insert_count);
  }
  for (std::size_t i = 0; i < other.size_; ++i) {
    other.shapes_[i] = nullptr;
  }
  other.size_ = 0;
  delete[] to_insert;
  return dup_count;
}

std::pair< baskakov::CompositeShape, std::size_t > baskakov::CompositeShape::mergeAt(
    std::size_t index, const Shape& shape) const
{
  const Shape* const ptr = &shape;
  return makeMergedAt(index, &ptr, 1);
}

std::pair< baskakov::CompositeShape, std::size_t > baskakov::CompositeShape::mergeAt(
    std::size_t index, const CompositeShape& other) const
{
  return makeMergedAt(index, other.shapes_, other.size_);
}

baskakov::Shape& baskakov::CompositeShape::first()
{
  return const_cast< Shape& >(static_cast< const CompositeShape& >(*this).first());
}

const baskakov::Shape& baskakov::CompositeShape::first() const
{
  if (empty()) {
    throw std::out_of_range("CompositeShape is empty");
  }
  return *shapes_[0];
}

baskakov::Shape& baskakov::CompositeShape::last()
{
  return const_cast< Shape& >(static_cast< const CompositeShape& >(*this).last());
}

const baskakov::Shape& baskakov::CompositeShape::last() const
{
  if (empty()) {
    throw std::out_of_range("CompositeShape is empty");
  }
  return *shapes_[size_ - 1];
}

baskakov::Shape& baskakov::CompositeShape::at(std::size_t index)
{
  return const_cast< Shape& >(static_cast< const CompositeShape& >(*this).at(index));
}

const baskakov::Shape& baskakov::CompositeShape::at(std::size_t index) const
{
  if (index >= size_) {
    throw std::out_of_range("Index out of range");
  }
  return *shapes_[index];
}

baskakov::Shape& baskakov::CompositeShape::get(std::size_t index) noexcept
{
  return const_cast< Shape& >(static_cast< const CompositeShape& >(*this).get(index));
}

const baskakov::Shape& baskakov::CompositeShape::get(std::size_t index) const noexcept
{
  return *shapes_[index];
}

void baskakov::CompositeShape::remove(std::size_t index)
{
  if (index >= size_) {
    throw std::out_of_range("Index out of range");
  }
  Shape* const target = shapes_[index];
  for (std::size_t i = index; (i + 1) < size_; ++i) {
    shapes_[i] = shapes_[i + 1];
  }
  shapes_[size_ - 1] = nullptr;
  --size_;
  if (!containsAddress(shapes_, size_, target)) {
    delete target;
  }
}

void baskakov::CompositeShape::dropFirst()
{
  if (empty()) {
    throw std::out_of_range("CompositeShape is empty");
  }
  remove(0);
}

void baskakov::CompositeShape::dropLast()
{
  if (empty()) {
    throw std::out_of_range("CompositeShape is empty");
  }
  remove(size_ - 1);
}

void baskakov::CompositeShape::clear() noexcept
{
  for (std::size_t i = 0; i < size_; ++i) {
    Shape* const current = shapes_[i];
    shapes_[i] = nullptr;
    if (!containsAddress(shapes_ + i + 1, size_ - i - 1, current)) {
      delete current;
    }
  }
  size_ = 0;
}

std::size_t baskakov::CompositeShape::size() const noexcept
{
  return size_;
}

bool baskakov::CompositeShape::empty() const noexcept
{
  return size_ == 0;
}

std::size_t baskakov::CompositeShape::capacity() const noexcept
{
  return capacity_;
}

void baskakov::CompositeShape::reserve(std::size_t new_cap)
{
  if (new_cap > capacity_) {
    reallocate(new_cap);
  }
}

void baskakov::CompositeShape::shrink()
{
  if (size_ != capacity_) {
    reallocate(size_);
  }
}

double baskakov::CompositeShape::getArea() const noexcept
{
  double total_area = 0.0;
  for (std::size_t i = 0; i < size_; ++i) {
    total_area += shapes_[i]->getArea();
  }
  return total_area;
}

baskakov::rectangle_t baskakov::CompositeShape::getFrameRect() const
{
  if (empty()) {
    throw std::logic_error("CompositeShape is empty");
  }
  constexpr double half = 0.5;
  const rectangle_t first_rect = shapes_[0]->getFrameRect();
  double min_x = first_rect.pos.x - (first_rect.width * half);
  double max_x = first_rect.pos.x + (first_rect.width * half);
  double min_y = first_rect.pos.y - (first_rect.height * half);
  double max_y = first_rect.pos.y + (first_rect.height * half);

  for (std::size_t i = 1; i < size_; ++i) {
    const rectangle_t rect = shapes_[i]->getFrameRect();
    const double left = rect.pos.x - (rect.width * half);
    const double right = rect.pos.x + (rect.width * half);
    const double bottom = rect.pos.y - (rect.height * half);
    const double top = rect.pos.y + (rect.height * half);
    min_x = std::min(min_x, left);
    max_x = std::max(max_x, right);
    min_y = std::min(min_y, bottom);
    max_y = std::max(max_y, top);
  }

  return {max_x - min_x, max_y - min_y, {(min_x + max_x) * half, (min_y + max_y) * half}};
}

void baskakov::CompositeShape::move(const point_t& pos)
{
  const point_t center = getFrameRect().pos;
  move(pos.x - center.x, pos.y - center.y);
}

void baskakov::CompositeShape::move(double dx, double dy)
{
  for (std::size_t i = 0; i < size_; ++i) {
    get(i).move(dx, dy);
  }
}

void baskakov::CompositeShape::scale(double k)
{
  if (k <= 0.0) {
    throw std::invalid_argument("Invalid scale factor");
  }
  const point_t center = getFrameRect().pos;
  for (std::size_t i = 0; i < size_; ++i) {
    const point_t shape_pos = get(i).getFrameRect().pos;
    get(i).move((shape_pos.x - center.x) * (k - 1.0), (shape_pos.y - center.y) * (k - 1.0));
    get(i).scale(k);
  }
}

void baskakov::CompositeShape::swap(CompositeShape& other) noexcept
{
  std::swap(shapes_, other.shapes_);
  std::swap(size_, other.size_);
  std::swap(capacity_, other.capacity_);
}

void baskakov::CompositeShape::reallocate(std::size_t new_cap)
{
  if (new_cap == 0) {
    delete[] shapes_;
    shapes_ = nullptr;
    capacity_ = 0;
    return;
  }
  Shape** const new_shapes = new Shape*[new_cap];
  for (std::size_t i = 0; i < size_; ++i) {
    new_shapes[i] = shapes_[i];
  }
  delete[] shapes_;
  shapes_ = new_shapes;
  capacity_ = new_cap;
}

void baskakov::CompositeShape::ensureCapacity(std::size_t required)
{
  if (required <= capacity_) {
    return;
  }
  constexpr std::size_t growth_factor = 2;
  const std::size_t doubled = capacity_ == 0 ? 1 : capacity_ * growth_factor;
  reallocate(doubled > required ? doubled : required);
}

void baskakov::CompositeShape::shiftAndInsert(std::size_t index, Shape* const* src, std::size_t count)
{
  ensureCapacity(size_ + count);
  for (std::size_t i = size_; i > index; --i) {
    shapes_[i + count - 1] = shapes_[i - 1];
  }
  for (std::size_t i = 0; i < count; ++i) {
    shapes_[index + i] = src[i];
  }
  size_ += count;
}

std::size_t baskakov::CompositeShape::deduplicateUpTo(std::size_t& index) noexcept
{
  std::size_t write_idx = 0;
  std::size_t removed = 0;
  const std::size_t original_index = index;
  for (std::size_t i = 0; i < size_; ++i) {
    if (containsAddress(shapes_, write_idx, shapes_[i])) {
      ++removed;
      if (i < original_index) {
        --index;
      }
    } else {
      shapes_[write_idx++] = shapes_[i];
    }
  }
  for (std::size_t i = write_idx; i < size_; ++i) {
    shapes_[i] = nullptr;
  }
  size_ = write_idx;
  return removed;
}

std::pair< baskakov::CompositeShape, std::size_t > baskakov::CompositeShape::makeMergedAt(
    std::size_t index, const Shape* const* src, std::size_t src_count) const
{
  if (index > size_) {
    throw std::out_of_range("Index out of range");
  }

  const Shape** unique_this = nullptr;
  const Shape** unique_src = nullptr;
  std::size_t this_count = 0;
  std::size_t src_unique = 0;
  std::size_t adjusted_index = index;
  std::size_t removed = 0;

  try {
    if (size_ > 0) {
      unique_this = new const Shape*[size_];
      for (std::size_t i = 0; i < size_; ++i) {
        if (containsAddress(unique_this, this_count, shapes_[i])) {
          ++removed;
          if (i < index) {
            --adjusted_index;
          }
        } else {
          unique_this[this_count++] = shapes_[i];
        }
      }
    }

    if (src_count > 0) {
      unique_src = new const Shape*[src_count];
      for (std::size_t i = 0; i < src_count; ++i) {
        if (containsAddress(unique_this, this_count, src[i]) || containsAddress(unique_src, src_unique, src[i])) {
          ++removed;
        } else {
          unique_src[src_unique++] = src[i];
        }
      }
    }

    CompositeShape result;
    result.reserve(this_count + src_unique);
    for (std::size_t i = 0; i < adjusted_index; ++i) {
      result.shapes_[result.size_++] = unique_this[i]->clone();
    }
    for (std::size_t i = 0; i < src_unique; ++i) {
      result.shapes_[result.size_++] = unique_src[i]->clone();
    }
    for (std::size_t i = adjusted_index; i < this_count; ++i) {
      result.shapes_[result.size_++] = unique_this[i]->clone();
    }

    delete[] unique_this;
    delete[] unique_src;
    return {std::move(result), removed};
  } catch (...) {
    delete[] unique_this;
    delete[] unique_src;
    throw;
  }
}
