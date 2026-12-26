#include "composite-shape.hpp"

#include <stdexcept>
#include <utility>

namespace semenov
{
  CompositeShape::CompositeShape(const CompositeShape& other):
    CompositeShape()
  {
    if (!other.empty())
    {
      figures_ = std::make_unique< std::unique_ptr< Shape >[] >(other.size_);
      for (; size_ < other.size_; ++size_)
      {
        figures_[size_].reset(other.get(size_).clone());
      }
    }
  }

  CompositeShape::CompositeShape(CompositeShape&& other) noexcept:
    figures_(std::move(other.figures_)),
    size_(other.size_)
  {
    other.size_ = 0;
  }

  CompositeShape& CompositeShape::operator=(const CompositeShape& other)
  {
    if (this != &other)
    {
      CompositeShape copy(other);
      std::swap(figures_, copy.figures_);
      std::swap(size_, copy.size_);
    }
    return *this;
  }

  CompositeShape& CompositeShape::operator=(CompositeShape&& other) noexcept
  {
    if (this != &other)
    {
      figures_ = std::move(other.figures_);
      size_ = other.size_;
      other.size_ = 0;
    }
    return *this;
  }

  void CompositeShape::preappend(const Shape& figure)
  {
    add(0, figure);
  }

  void CompositeShape::append(const Shape& figure)
  {
    add(size_, figure);
  }

  void CompositeShape::add(std::size_t index, const Shape& figure)
  {
    if (index > size_)
    {
      throw std::out_of_range("Invalid insertion index");
    }

    auto next = std::make_unique< std::unique_ptr< Shape >[] >(size_ + 1);
    next[index].reset(figure.clone());
    for (std::size_t i = 0; i < index; ++i)
    {
      next[i] = std::move(figures_[i]);
    }
    for (std::size_t i = index; i < size_; ++i)
    {
      next[i + 1] = std::move(figures_[i]);
    }

    figures_ = std::move(next);
    ++size_;
  }

  Shape& CompositeShape::first()
  {
    return at(0);
  }

  const Shape& CompositeShape::first() const
  {
    return at(0);
  }

  Shape& CompositeShape::last()
  {
    return at(empty() ? 0 : size_ - 1);
  }

  const Shape& CompositeShape::last() const
  {
    return at(empty() ? 0 : size_ - 1);
  }

  Shape& CompositeShape::at(std::size_t index)
  {
    checkIndex(index);
    return get(index);
  }

  const Shape& CompositeShape::at(std::size_t index) const
  {
    checkIndex(index);
    return get(index);
  }

  Shape& CompositeShape::get(std::size_t index) noexcept
  {
    return *figures_[index];
  }

  const Shape& CompositeShape::get(std::size_t index) const noexcept
  {
    return *figures_[index];
  }

  void CompositeShape::remove(std::size_t index)
  {
    checkIndex(index);
    for (std::size_t i = index + 1; i < size_; ++i)
    {
      figures_[i - 1] = std::move(figures_[i]);
    }
    figures_[--size_].reset();
  }

  void CompositeShape::dropFirst()
  {
    remove(0);
  }

  void CompositeShape::dropLast()
  {
    remove(empty() ? 0 : size_ - 1);
  }

  void CompositeShape::clear() noexcept
  {
    figures_.reset();
    size_ = 0;
  }

  std::size_t CompositeShape::size() const noexcept
  {
    return size_;
  }

  bool CompositeShape::empty() const noexcept
  {
    return size_ == 0;
  }

  void CompositeShape::checkIndex(std::size_t index) const
  {
    if (index >= size_)
    {
      throw std::out_of_range("Invalid figure index");
    }
  }
}
