#ifndef POLY_COMPOSITE_SHAPE_HPP
#define POLY_COMPOSITE_SHAPE_HPP

#include <cstddef>
#include <utility>

#include "../common/shape.hpp"
#include "composite-shape.hpp"

namespace geom
{
  class PolyCompositeShape: public Shape
  {
  public:
    PolyCompositeShape();
    PolyCompositeShape(const PolyCompositeShape& other);
    PolyCompositeShape(PolyCompositeShape&& other) noexcept;
    PolyCompositeShape& operator=(const PolyCompositeShape& other);
    PolyCompositeShape& operator=(PolyCompositeShape&& other) noexcept;
    ~PolyCompositeShape() override;

    Shape* clone() const override;
    double getArea() const override;
    rectangle_t getFrameRect() const override;
    void move(const point_t& pos) override;
    void move(double dx, double dy) override;
    void scale(double factor) override;

    void prepend(Shape* shape);
    void prepend(const CompositeShape& other);
    void prepend(CompositeShape&& other);
    PolyCompositeShape* prepend(Shape* shape) const;

    void append(Shape* shape);
    void append(const CompositeShape& other);
    void append(CompositeShape&& other);
    PolyCompositeShape* append(Shape* shape) const;

    void add(Shape* shape, std::size_t index);
    void add(const CompositeShape& other, std::size_t index);
    void add(CompositeShape&& other, std::size_t index);

    std::size_t merge();
    std::pair<PolyCompositeShape*, std::size_t> merge() const;
    std::size_t merge(Shape* shape);
    std::size_t merge(const CompositeShape& other);
    std::size_t merge(CompositeShape&& other);

    std::size_t premerge();
    std::size_t mergeAt(Shape* shape, std::size_t index);

    Shape*& first();
    Shape* const& first() const;
    Shape*& last();
    Shape* const& last() const;
    Shape*& at(std::size_t index);
    Shape* const& at(std::size_t index) const;
    Shape*& get(std::size_t index);
    Shape* const& get(std::size_t index) const;

    void remove(std::size_t index);
    void dropFirst();
    void dropLast();
    void clear();
    std::size_t size() const;
    bool empty() const;
    void reserve(std::size_t new_capacity);
    void shrink();
    std::size_t capacity() const;

  private:
    CompositeShape composite_;
  };
}

#endif
