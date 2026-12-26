#ifndef COMPOSITE_SHAPE_HPP
#define COMPOSITE_SHAPE_HPP

#include <cstddef>
#include <shape.hpp>

namespace pingol
{
  class CompositeShape final: public Shape
  {
  public:
    CompositeShape() noexcept;
    CompositeShape(const CompositeShape & other);
    CompositeShape(CompositeShape && other) noexcept;
    ~CompositeShape() override;

    CompositeShape & operator=(const CompositeShape & other);
    CompositeShape & operator=(CompositeShape && other) noexcept;

    void preappend(const Shape & shape);
    void append(const Shape & shape);
    void add(std::size_t index, const Shape & shape);

    void merge(const CompositeShape & other);
    void merge(CompositeShape && other);
    void mergeAt(std::size_t index, const CompositeShape & other);
    void mergeAt(std::size_t index, CompositeShape && other);

    Shape & first();
    const Shape & first() const;
    Shape & last();
    const Shape & last() const;

    Shape & at(std::size_t index);
    const Shape & at(std::size_t index) const;
    Shape & get(std::size_t index) noexcept;
    const Shape & get(std::size_t index) const noexcept;

    void remove(std::size_t index);
    void dropFirst();
    void dropLast();
    void clear() noexcept;

    std::size_t size() const noexcept;
    bool empty() const noexcept;

    double getArea() const override;
    rectangle_t getFrameRect() const override;
    void move(const point_t & new_pos) override;
    void move(double dx, double dy) override;
    void scale(double k) override;
    Shape * clone() const override;

  private:
    Shape ** shapes_;
    std::size_t size_;

    void swap(CompositeShape & other) noexcept;
  };
}

#endif
