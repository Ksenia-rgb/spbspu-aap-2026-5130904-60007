#ifndef ELLIPSE_HPP
#define ELLIPSE_HPP

#include "shape.hpp"

namespace pingol
{
  class Ellipse: public Shape
  {
  public:
    Ellipse(double radiusX, double radiusY, const point_t & pos);

    double getArea() const override;
    rectangle_t getFrameRect() const override;
    void move(const point_t & pos) override;
    void move(double dx, double dy) override;

  private:
    double radiusX_;
    double radiusY_;
    point_t pos_;
    void doScale(double factor) override;
  };
}

#endif
