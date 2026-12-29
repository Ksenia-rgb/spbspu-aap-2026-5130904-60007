#ifndef RING_HPP
#define RING_HPP

#include "shape.hpp"

namespace mukhametdinov {
  class Ring: public Shape {
  public:
    Ring(point_t center, double inner, double outer);
    double getArea() const override;
    rectangle_t getFrameRect() const override;
    void move(point_t center) override;
    void move(double dx, double dy) override;
    void scale(double k) override;

  private:
    point_t center_;
    double inner_;
    double outer_;
  };
}

#endif
