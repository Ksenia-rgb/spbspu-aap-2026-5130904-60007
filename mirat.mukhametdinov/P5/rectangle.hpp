#ifndef RECTANGLE_HPP
#define RECTANGLE_HPP

#include "shape.hpp"

namespace mukhametdinov {
  class Rectangle: public Shape {
  public:
    Rectangle(point_t center, double width, double height);
    double getArea() const override;
    rectangle_t getFrameRect() const override;
    void move(point_t center) override;
    void move(double dx, double dy) override;
    void scale(double k) override;

  private:
    rectangle_t frame_;
  };
}

#endif
