#ifndef COMPOSITE_SHAPE_HPP
#define COMPOSITE_SHAPE_HPP

#include <cstddef>
#include <utility>
#include "../common/base-types.hpp"
#include "../common/shape.hpp"

namespace baskakov {
  struct CompositeShape {
    CompositeShape() noexcept;
    CompositeShape(const CompositeShape& other);
    CompositeShape(CompositeShape&& other) noexcept;
    ~CompositeShape();

    CompositeShape& operator=(const CompositeShape& other);
    CompositeShape& operator=(CompositeShape&& other) noexcept;

    void preappend(Shape* shape);
    void preappend(const Shape& shape);
    void preappend(const CompositeShape& other);
    void preappend(CompositeShape&& other);
    CompositeShape preappend(const Shape& shape) const;
    CompositeShape preappend(const CompositeShape& other) const;

    void append(Shape* shape);
    void append(const Shape& shape);
    void append(const CompositeShape& other);
    void append(CompositeShape&& other);
    CompositeShape append(const Shape& shape) const;
    CompositeShape append(const CompositeShape& other) const;

    void add(std::size_t index, Shape* shape);
    void add(std::size_t index, const Shape& shape);
    void add(std::size_t index, const CompositeShape& other);
    void add(std::size_t index, CompositeShape&& other);
    CompositeShape add(std::size_t index, const Shape& shape) const;
    CompositeShape add(std::size_t index, const CompositeShape& other) const;

    std::size_t premerge();
    std::pair< CompositeShape, std::size_t > premerge() const;
    std::size_t premerge(Shape* shape);
    std::size_t premerge(const Shape& shape);
    std::size_t premerge(const CompositeShape& other);
    std::size_t premerge(CompositeShape&& other);
    std::pair< CompositeShape, std::size_t > premerge(const Shape& shape) const;
    std::pair< CompositeShape, std::size_t > premerge(const CompositeShape& other) const;

    std::size_t merge();
    std::pair< CompositeShape, std::size_t > merge() const;
    std::size_t merge(Shape* shape);
    std::size_t merge(const Shape& shape);
    std::size_t merge(const CompositeShape& other);
    std::size_t merge(CompositeShape&& other);
    std::pair< CompositeShape, std::size_t > merge(const Shape& shape) const;
    std::pair< CompositeShape, std::size_t > merge(const CompositeShape& other) const;

    std::size_t mergeAt();
    std::pair< CompositeShape, std::size_t > mergeAt() const;
    std::size_t mergeAt(std::size_t index, Shape* shape);
    std::size_t mergeAt(std::size_t index, const Shape& shape);
    std::size_t mergeAt(std::size_t index, const CompositeShape& other);
    std::size_t mergeAt(std::size_t index, CompositeShape&& other);
    std::pair< CompositeShape, std::size_t > mergeAt(std::size_t index, const Shape& shape) const;
    std::pair< CompositeShape, std::size_t > mergeAt(std::size_t index, const CompositeShape& other) const;

    Shape& first();
    const Shape& first() const;
    Shape& last();
    const Shape& last() const;
    Shape& at(std::size_t index);
    const Shape& at(std::size_t index) const;
    Shape& get(std::size_t index) noexcept;
    const Shape& get(std::size_t index) const noexcept;

    void remove(std::size_t index);
    void dropFirst();
    void dropLast();
    void clear() noexcept;

    std::size_t size() const noexcept;
    bool empty() const noexcept;
    std::size_t capacity() const noexcept;
    void reserve(std::size_t new_cap);
    void shrink();

    double getArea() const noexcept;
    rectangle_t getFrameRect() const;
    void move(const point_t& pos);
    void move(double dx, double dy);
    void scale(double k);

    void swap(CompositeShape& other) noexcept;

  private:
    Shape** shapes_;
    std::size_t size_;
    std::size_t capacity_;

    void reallocate(std::size_t new_cap);
    void ensureCapacity(std::size_t required);
    void shiftAndInsert(std::size_t index, Shape* const* src, std::size_t count);
    std::size_t deduplicateUpTo(std::size_t& index) noexcept;
    std::pair< CompositeShape, std::size_t > makeMergedAt(
        std::size_t index, const Shape* const* src, std::size_t src_count) const;
  };
}

#endif
