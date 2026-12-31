#include "poly-composite-shape.hpp"
#include <utility>

baskakov::PolyCompositeShape::PolyCompositeShape(const CompositeShape& composite):
  composite_(composite)
{}

baskakov::PolyCompositeShape::PolyCompositeShape(CompositeShape&& composite) noexcept:
  composite_(std::move(composite))
{}

void baskakov::PolyCompositeShape::preappend(Shape* shape)
{
  composite_.preappend(shape);
}

void baskakov::PolyCompositeShape::preappend(const Shape& shape)
{
  composite_.preappend(shape);
}

void baskakov::PolyCompositeShape::preappend(const CompositeShape& other)
{
  composite_.preappend(other);
}

void baskakov::PolyCompositeShape::preappend(CompositeShape&& other)
{
  composite_.preappend(std::move(other));
}

baskakov::PolyCompositeShape baskakov::PolyCompositeShape::preappend(const Shape& shape) const
{
  return PolyCompositeShape(composite_.preappend(shape));
}

baskakov::PolyCompositeShape baskakov::PolyCompositeShape::preappend(const CompositeShape& other) const
{
  return PolyCompositeShape(composite_.preappend(other));
}

void baskakov::PolyCompositeShape::append(Shape* shape)
{
  composite_.append(shape);
}

void baskakov::PolyCompositeShape::append(const Shape& shape)
{
  composite_.append(shape);
}

void baskakov::PolyCompositeShape::append(const CompositeShape& other)
{
  composite_.append(other);
}

void baskakov::PolyCompositeShape::append(CompositeShape&& other)
{
  composite_.append(std::move(other));
}

baskakov::PolyCompositeShape baskakov::PolyCompositeShape::append(const Shape& shape) const
{
  return PolyCompositeShape(composite_.append(shape));
}

baskakov::PolyCompositeShape baskakov::PolyCompositeShape::append(const CompositeShape& other) const
{
  return PolyCompositeShape(composite_.append(other));
}

void baskakov::PolyCompositeShape::add(std::size_t index, Shape* shape)
{
  composite_.add(index, shape);
}

void baskakov::PolyCompositeShape::add(std::size_t index, const Shape& shape)
{
  composite_.add(index, shape);
}

void baskakov::PolyCompositeShape::add(std::size_t index, const CompositeShape& other)
{
  composite_.add(index, other);
}

void baskakov::PolyCompositeShape::add(std::size_t index, CompositeShape&& other)
{
  composite_.add(index, std::move(other));
}

baskakov::PolyCompositeShape baskakov::PolyCompositeShape::add(std::size_t index, const Shape& shape) const
{
  return PolyCompositeShape(composite_.add(index, shape));
}

baskakov::PolyCompositeShape baskakov::PolyCompositeShape::add(std::size_t index, const CompositeShape& other) const
{
  return PolyCompositeShape(composite_.add(index, other));
}

std::size_t baskakov::PolyCompositeShape::premerge()
{
  return composite_.premerge();
}

std::pair< baskakov::PolyCompositeShape, std::size_t > baskakov::PolyCompositeShape::premerge() const
{
  std::pair< CompositeShape, std::size_t > res = composite_.premerge();
  return {PolyCompositeShape(std::move(res.first)), res.second};
}

std::size_t baskakov::PolyCompositeShape::premerge(Shape* shape)
{
  return composite_.premerge(shape);
}

std::size_t baskakov::PolyCompositeShape::premerge(const Shape& shape)
{
  return composite_.premerge(shape);
}

std::size_t baskakov::PolyCompositeShape::premerge(const CompositeShape& other)
{
  return composite_.premerge(other);
}

std::size_t baskakov::PolyCompositeShape::premerge(CompositeShape&& other)
{
  return composite_.premerge(std::move(other));
}

std::pair< baskakov::PolyCompositeShape, std::size_t > baskakov::PolyCompositeShape::premerge(const Shape& shape) const
{
  std::pair< CompositeShape, std::size_t > res = composite_.premerge(shape);
  return {PolyCompositeShape(std::move(res.first)), res.second};
}

std::pair< baskakov::PolyCompositeShape, std::size_t > baskakov::PolyCompositeShape::premerge(
    const CompositeShape& other) const
{
  std::pair< CompositeShape, std::size_t > res = composite_.premerge(other);
  return {PolyCompositeShape(std::move(res.first)), res.second};
}

std::size_t baskakov::PolyCompositeShape::merge()
{
  return composite_.merge();
}

std::pair< baskakov::PolyCompositeShape, std::size_t > baskakov::PolyCompositeShape::merge() const
{
  std::pair< CompositeShape, std::size_t > res = composite_.merge();
  return {PolyCompositeShape(std::move(res.first)), res.second};
}

std::size_t baskakov::PolyCompositeShape::merge(Shape* shape)
{
  return composite_.merge(shape);
}

std::size_t baskakov::PolyCompositeShape::merge(const Shape& shape)
{
  return composite_.merge(shape);
}

std::size_t baskakov::PolyCompositeShape::merge(const CompositeShape& other)
{
  return composite_.merge(other);
}

std::size_t baskakov::PolyCompositeShape::merge(CompositeShape&& other)
{
  return composite_.merge(std::move(other));
}

std::pair< baskakov::PolyCompositeShape, std::size_t > baskakov::PolyCompositeShape::merge(const Shape& shape) const
{
  std::pair< CompositeShape, std::size_t > res = composite_.merge(shape);
  return {PolyCompositeShape(std::move(res.first)), res.second};
}

std::pair< baskakov::PolyCompositeShape, std::size_t > baskakov::PolyCompositeShape::merge(
    const CompositeShape& other) const
{
  std::pair< CompositeShape, std::size_t > res = composite_.merge(other);
  return {PolyCompositeShape(std::move(res.first)), res.second};
}

std::size_t baskakov::PolyCompositeShape::mergeAt()
{
  return composite_.mergeAt();
}

std::pair< baskakov::PolyCompositeShape, std::size_t > baskakov::PolyCompositeShape::mergeAt() const
{
  std::pair< CompositeShape, std::size_t > res = composite_.mergeAt();
  return {PolyCompositeShape(std::move(res.first)), res.second};
}

std::size_t baskakov::PolyCompositeShape::mergeAt(std::size_t index, Shape* shape)
{
  return composite_.mergeAt(index, shape);
}

std::size_t baskakov::PolyCompositeShape::mergeAt(std::size_t index, const Shape& shape)
{
  return composite_.mergeAt(index, shape);
}

std::size_t baskakov::PolyCompositeShape::mergeAt(std::size_t index, const CompositeShape& other)
{
  return composite_.mergeAt(index, other);
}

std::size_t baskakov::PolyCompositeShape::mergeAt(std::size_t index, CompositeShape&& other)
{
  return composite_.mergeAt(index, std::move(other));
}

std::pair< baskakov::PolyCompositeShape, std::size_t > baskakov::PolyCompositeShape::mergeAt(
    std::size_t index, const Shape& shape) const
{
  std::pair< CompositeShape, std::size_t > res = composite_.mergeAt(index, shape);
  return {PolyCompositeShape(std::move(res.first)), res.second};
}

std::pair< baskakov::PolyCompositeShape, std::size_t > baskakov::PolyCompositeShape::mergeAt(
    std::size_t index, const CompositeShape& other) const
{
  std::pair< CompositeShape, std::size_t > res = composite_.mergeAt(index, other);
  return {PolyCompositeShape(std::move(res.first)), res.second};
}

baskakov::Shape& baskakov::PolyCompositeShape::first()
{
  return composite_.first();
}

const baskakov::Shape& baskakov::PolyCompositeShape::first() const
{
  return composite_.first();
}

baskakov::Shape& baskakov::PolyCompositeShape::last()
{
  return composite_.last();
}

const baskakov::Shape& baskakov::PolyCompositeShape::last() const
{
  return composite_.last();
}

baskakov::Shape& baskakov::PolyCompositeShape::at(std::size_t index)
{
  return composite_.at(index);
}

const baskakov::Shape& baskakov::PolyCompositeShape::at(std::size_t index) const
{
  return composite_.at(index);
}

baskakov::Shape& baskakov::PolyCompositeShape::get(std::size_t index) noexcept
{
  return composite_.get(index);
}

const baskakov::Shape& baskakov::PolyCompositeShape::get(std::size_t index) const noexcept
{
  return composite_.get(index);
}

void baskakov::PolyCompositeShape::remove(std::size_t index)
{
  composite_.remove(index);
}

void baskakov::PolyCompositeShape::dropFirst()
{
  composite_.dropFirst();
}

void baskakov::PolyCompositeShape::dropLast()
{
  composite_.dropLast();
}

void baskakov::PolyCompositeShape::clear() noexcept
{
  composite_.clear();
}

std::size_t baskakov::PolyCompositeShape::size() const noexcept
{
  return composite_.size();
}

bool baskakov::PolyCompositeShape::empty() const noexcept
{
  return composite_.empty();
}

std::size_t baskakov::PolyCompositeShape::capacity() const noexcept
{
  return composite_.capacity();
}

void baskakov::PolyCompositeShape::reserve(std::size_t new_cap)
{
  composite_.reserve(new_cap);
}

void baskakov::PolyCompositeShape::shrink()
{
  composite_.shrink();
}

double baskakov::PolyCompositeShape::getArea() const
{
  return composite_.getArea();
}

baskakov::rectangle_t baskakov::PolyCompositeShape::getFrameRect() const
{
  return composite_.getFrameRect();
}

void baskakov::PolyCompositeShape::move(const point_t& pos)
{
  composite_.move(pos);
}

void baskakov::PolyCompositeShape::move(double dx, double dy)
{
  composite_.move(dx, dy);
}

baskakov::Shape* baskakov::PolyCompositeShape::clone() const
{
  return new PolyCompositeShape(*this);
}

const baskakov::CompositeShape& baskakov::PolyCompositeShape::asComposite() const noexcept
{
  return composite_;
}

void baskakov::PolyCompositeShape::swap(PolyCompositeShape& other) noexcept
{
  composite_.swap(other.composite_);
}

void baskakov::PolyCompositeShape::doScale(double k)
{
  composite_.scale(k);
}
