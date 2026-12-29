#ifndef COMPOSITE_SHAPE_HPP
#define COMPOSITE_SHAPE_HPP

#include <cstddef>
#include <utility>

#include "../common/shape.hpp"

namespace geom
{
  class CompositeShape: public Shape
  {
  public:
    CompositeShape();
    CompositeShape(const CompositeShape& other);
    CompositeShape(CompositeShape&& other) noexcept;
    CompositeShape& operator=(const CompositeShape& other);
    CompositeShape& operator=(CompositeShape&& other) noexcept;
    ~CompositeShape() override;

    Shape* clone() const override;
    double getArea() const override;
    rectangle_t getFrameRect() const override;
    void move(const point_t& pos) override;
    void move(double dx, double dy) override;
    void scale(double factor) override;

    void prepend(Shape* shape);
    void prepend(const CompositeShape& other);
    void prepend(CompositeShape&& other);
    CompositeShape* prepend(Shape* shape) const;
    CompositeShape* prepend(const CompositeShape& other) const;
    CompositeShape* prepend(CompositeShape&& other) const;

    void append(Shape* shape);
    void append(const CompositeShape& other);
    void append(CompositeShape&& other);
    CompositeShape* append(Shape* shape) const;
    CompositeShape* append(const CompositeShape& other) const;
    CompositeShape* append(CompositeShape&& other) const;

    void add(Shape* shape, std::size_t index);
    void add(const CompositeShape& other, std::size_t index);
    void add(CompositeShape&& other, std::size_t index);
    CompositeShape* add(Shape* shape, std::size_t index) const;
    CompositeShape* add(const CompositeShape& other, std::size_t index) const;
    CompositeShape* add(CompositeShape&& other, std::size_t index) const;

    std::size_t merge();
    std::pair<CompositeShape*, std::size_t> merge() const;
    std::size_t merge(Shape* shape);
    std::size_t merge(const CompositeShape& other);
    std::size_t merge(CompositeShape&& other);
    std::pair<CompositeShape*, std::size_t> merge(Shape* shape) const;
    std::pair<CompositeShape*, std::size_t> merge(const CompositeShape& other) const;
    std::pair<CompositeShape*, std::size_t> merge(CompositeShape&& other) const;

    std::size_t premerge();
    std::pair<CompositeShape*, std::size_t> premerge() const;
    std::size_t premerge(Shape* shape);
    std::size_t premerge(const CompositeShape& other);
    std::size_t premerge(CompositeShape&& other);
    std::pair<CompositeShape*, std::size_t> premerge(Shape* shape) const;
    std::pair<CompositeShape*, std::size_t> premerge(const CompositeShape& other) const;
    std::pair<CompositeShape*, std::size_t> premerge(CompositeShape&& other) const;

    std::size_t mergeAt(Shape* shape, std::size_t index);
    std::size_t mergeAt(const CompositeShape& other, std::size_t index);
    std::size_t mergeAt(CompositeShape&& other, std::size_t index);
    std::pair<CompositeShape*, std::size_t> mergeAt(Shape* shape, std::size_t index) const;
    std::pair<CompositeShape*, std::size_t> mergeAt(const CompositeShape& other, std::size_t index) const;
    std::pair<CompositeShape*, std::size_t> mergeAt(CompositeShape&& other, std::size_t index) const;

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
    void ensureCapacity(std::size_t needed);
    void swap(CompositeShape& other) noexcept;
    bool contains(Shape* shape) const noexcept;
    bool containsBefore(const CompositeShape& other, std::size_t index) const noexcept;
    void stealAllFrom(CompositeShape& other);

    Shape** shapes_;
    std::size_t size_;
    std::size_t capacity_;
  };
}

#endif
