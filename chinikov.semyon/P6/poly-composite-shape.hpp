#ifndef POLY_COMPOSITE_SHAPE_HPP
#define POLY_COMPOSITE_SHAPE_HPP

#include "../common/base-types.hpp"
#include "../common/shape.hpp"
#include "composite-shape.hpp"
#include <cstddef>
#include <utility>

namespace chinikov {
  class PolyCompositeShape: public Shape {
  public:
    PolyCompositeShape() = default;
    explicit PolyCompositeShape(const CompositeShape &shapes);
    explicit PolyCompositeShape(CompositeShape &&shapes) noexcept;

    double getArea() const override;
    rectangle_t getFrameRect() const override;
    void move(const point_t &pos) override;
    void move(double dx, double dy) override;
    void scale(double factor) override;
    Shape *clone() const override;

    void preappend(const Shape *shape);
    void preappend(const CompositeShape &other);
    void preappend(CompositeShape &&other);
    PolyCompositeShape preappend(const Shape *shape) const;
    PolyCompositeShape preappend(const CompositeShape &other) const;
    PolyCompositeShape preappend(CompositeShape &&other) const;

    void append(const Shape *shape);
    void append(const CompositeShape &other);
    void append(CompositeShape &&other);
    PolyCompositeShape append(const Shape *shape) const;
    PolyCompositeShape append(const CompositeShape &other) const;
    PolyCompositeShape append(CompositeShape &&other) const;

    void add(std::size_t index, const Shape *shape);
    void add(std::size_t index, const CompositeShape &other);
    void add(std::size_t index, CompositeShape &&other);
    PolyCompositeShape add(std::size_t index, const Shape *shape) const;
    PolyCompositeShape add(std::size_t index, const CompositeShape &other) const;
    PolyCompositeShape add(std::size_t index, CompositeShape &&other) const;

    std::size_t merge();
    std::pair< PolyCompositeShape, std::size_t > merge() const;

    std::size_t merge(const Shape *shape);
    std::size_t merge(const CompositeShape &other);
    std::size_t merge(CompositeShape &&other);
    std::pair< PolyCompositeShape, std::size_t > merge(const Shape *shape) const;
    std::pair< PolyCompositeShape, std::size_t > merge(const CompositeShape &other) const;
    std::pair< PolyCompositeShape, std::size_t > merge(CompositeShape &&other) const;

    std::size_t premerge(const Shape *shape);
    std::size_t premerge(const CompositeShape &other);
    std::size_t premerge(CompositeShape &&other);
    std::pair< PolyCompositeShape, std::size_t > premerge(const Shape *shape) const;
    std::pair< PolyCompositeShape, std::size_t > premerge(const CompositeShape &other) const;
    std::pair< PolyCompositeShape, std::size_t > premerge(CompositeShape &&other) const;

    std::size_t mergeAt(std::size_t index, const Shape *shape);
    std::size_t mergeAt(std::size_t index, const CompositeShape &other);
    std::size_t mergeAt(std::size_t index, CompositeShape &&other);
    std::pair< PolyCompositeShape, std::size_t > mergeAt(std::size_t index, const Shape *shape) const;
    std::pair< PolyCompositeShape, std::size_t > mergeAt(std::size_t index, const CompositeShape &other) const;
    std::pair< PolyCompositeShape, std::size_t > mergeAt(std::size_t index, CompositeShape &&other) const;

    Shape &first();
    const Shape &first() const;
    Shape &last();
    const Shape &last() const;

    Shape &at(std::size_t index);
    const Shape &at(std::size_t index) const;
    Shape &get(std::size_t index) noexcept;
    const Shape &get(std::size_t index) const noexcept;

    void remove(std::size_t index);
    void dropFirst();
    void dropLast();
    void clear() noexcept;

    std::size_t size() const noexcept;
    bool empty() const noexcept;

    void reserve(std::size_t new_capacity);
    void shrink();
    std::size_t capacity() const noexcept;

    void swap(PolyCompositeShape &other) noexcept;

  private:
    CompositeShape shapes_;
  };
}

#endif
