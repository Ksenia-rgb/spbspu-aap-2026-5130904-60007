#ifndef RING_HPP
#define RING_HPP

#include "shape.hpp"

namespace pingol
{
  class Ring: public Shape
  {
  public:
    Ring(double outerRadius, double innerRadius, const point_t & pos);

    double getArea() const override;
    rectangle_t getFrameRect() const override;
    void move(const point_t & pos) override;
    void move(double dx, double dy) override;

  private:
    double outerRadius_;
    double innerRadius_;
    point_t pos_;
    void doScale(double factor) override;
  };
}

#endif
