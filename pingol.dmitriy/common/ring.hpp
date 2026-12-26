#ifndef RING_HPP
#define RING_HPP

#include "shape.hpp"

namespace pingol
{
  class Ring: public Shape
  {
  public:
    Ring(double outer_radius, double inner_radius, const point_t & pos);
    Ring(double outer_radius, const point_t & pos);
    double getArea() const override;
    rectangle_t getFrameRect() const override;
    void move(const point_t & new_pos) override;
    void move(double dx, double dy) override;
    void scale(double k) override;
    Shape * clone() const override;

  private:
    double outer_radius_;
    double inner_radius_;
    point_t pos_;
  };
}

#endif
