#include "poly-composite-shape.hpp"

#include <utility>

geom::PolyCompositeShape::PolyCompositeShape():
  composite_()
{}

geom::PolyCompositeShape::PolyCompositeShape(const PolyCompositeShape& other):
  composite_(other.composite_)
{}

geom::PolyCompositeShape::PolyCompositeShape(PolyCompositeShape&& other) noexcept:
  composite_(std::move(other.composite_))
{}

geom::PolyCompositeShape& geom::PolyCompositeShape::operator=(const PolyCompositeShape& other)
{
  if (this != &other)
  {
    composite_ = other.composite_;
  }
  return *this;
}

geom::PolyCompositeShape& geom::PolyCompositeShape::operator=(PolyCompositeShape&& other) noexcept
{
  if (this != &other)
  {
    composite_ = std::move(other.composite_);
  }
  return *this;
}

geom::PolyCompositeShape::~PolyCompositeShape()
{}

geom::Shape* geom::PolyCompositeShape::clone() const
{
  return new PolyCompositeShape(*this);
}

double geom::PolyCompositeShape::getArea() const
{
  return composite_.getArea();
}

geom::rectangle_t geom::PolyCompositeShape::getFrameRect() const
{
  return composite_.getFrameRect();
}

void geom::PolyCompositeShape::move(const point_t& pos)
{
  composite_.move(pos);
}

void geom::PolyCompositeShape::move(double dx, double dy)
{
  composite_.move(dx, dy);
}

void geom::PolyCompositeShape::scale(double factor)
{
  composite_.scale(factor);
}

void geom::PolyCompositeShape::prepend(Shape* shape)
{
  composite_.prepend(shape);
}

void geom::PolyCompositeShape::prepend(const CompositeShape& other)
{
  composite_.prepend(other);
}

void geom::PolyCompositeShape::prepend(CompositeShape&& other)
{
  composite_.prepend(std::move(other));
}

geom::PolyCompositeShape* geom::PolyCompositeShape::prepend(Shape* shape) const
{
  PolyCompositeShape* const result = new PolyCompositeShape(*this);
  try
  {
    result->composite_.add(shape, 0);
  }
  catch (...)
  {
    delete result;
    throw;
  }
  return result;
}

void geom::PolyCompositeShape::append(Shape* shape)
{
  composite_.append(shape);
}

void geom::PolyCompositeShape::append(const CompositeShape& other)
{
  composite_.append(other);
}

void geom::PolyCompositeShape::append(CompositeShape&& other)
{
  composite_.append(std::move(other));
}

geom::PolyCompositeShape* geom::PolyCompositeShape::append(Shape* shape) const
{
  PolyCompositeShape* const result = new PolyCompositeShape(*this);
  try
  {
    result->composite_.append(shape);
  }
  catch (...)
  {
    delete result;
    throw;
  }
  return result;
}

void geom::PolyCompositeShape::add(Shape* shape, std::size_t index)
{
  composite_.add(shape, index);
}

void geom::PolyCompositeShape::add(const CompositeShape& other, std::size_t index)
{
  composite_.add(other, index);
}

void geom::PolyCompositeShape::add(CompositeShape&& other, std::size_t index)
{
  composite_.add(std::move(other), index);
}

std::size_t geom::PolyCompositeShape::merge()
{
  return composite_.merge();
}

geom::PolyCompositeShape* geom::PolyCompositeShape::merge(std::size_t& removed) const
{
  CompositeShape* const merged = composite_.merge(removed);
  PolyCompositeShape* const poly = new PolyCompositeShape();
  try
  {
    poly->composite_ = std::move(*merged);
  }
  catch (...)
  {
    delete merged;
    delete poly;
    throw;
  }
  delete merged;
  return poly;
}

std::size_t geom::PolyCompositeShape::merge(Shape* shape)
{
  return composite_.merge(shape);
}

std::size_t geom::PolyCompositeShape::merge(const CompositeShape& other)
{
  return composite_.merge(other);
}

std::size_t geom::PolyCompositeShape::merge(CompositeShape&& other)
{
  return composite_.merge(std::move(other));
}

std::size_t geom::PolyCompositeShape::premerge()
{
  return composite_.premerge();
}

std::size_t geom::PolyCompositeShape::mergeAt(Shape* shape, std::size_t index)
{
  return composite_.mergeAt(shape, index);
}

geom::Shape*& geom::PolyCompositeShape::first()
{
  return composite_.first();
}

geom::Shape* const& geom::PolyCompositeShape::first() const
{
  return composite_.first();
}

geom::Shape*& geom::PolyCompositeShape::last()
{
  return composite_.last();
}

geom::Shape* const& geom::PolyCompositeShape::last() const
{
  return composite_.last();
}

geom::Shape*& geom::PolyCompositeShape::at(std::size_t index)
{
  return composite_.at(index);
}

geom::Shape* const& geom::PolyCompositeShape::at(std::size_t index) const
{
  return composite_.at(index);
}

geom::Shape*& geom::PolyCompositeShape::get(std::size_t index)
{
  return composite_.get(index);
}

geom::Shape* const& geom::PolyCompositeShape::get(std::size_t index) const
{
  return composite_.get(index);
}

void geom::PolyCompositeShape::remove(std::size_t index)
{
  composite_.remove(index);
}

void geom::PolyCompositeShape::dropFirst()
{
  composite_.dropFirst();
}

void geom::PolyCompositeShape::dropLast()
{
  composite_.dropLast();
}

void geom::PolyCompositeShape::clear()
{
  composite_.clear();
}

std::size_t geom::PolyCompositeShape::size() const
{
  return composite_.size();
}

bool geom::PolyCompositeShape::empty() const
{
  return composite_.empty();
}

void geom::PolyCompositeShape::reserve(std::size_t new_capacity)
{
  composite_.reserve(new_capacity);
}

void geom::PolyCompositeShape::shrink()
{
  composite_.shrink();
}

std::size_t geom::PolyCompositeShape::capacity() const
{
  return composite_.capacity();
}
