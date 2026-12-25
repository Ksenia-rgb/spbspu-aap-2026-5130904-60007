#ifndef ELLIPSE_HPP
#define ELLIPSE_HPP

#include "shape.hpp"

namespace pingol
{
  class Ellipse: public Shape
  {
  public:
    Ellipse(double radius_x, double radius_y, const point_t & pos);
    Ellipse(double radius, const point_t & pos);
    double getArea() const override;
    rectangle_t getFrameRect() const override;
    void move(const point_t & new_pos) override;
    void move(double dx, double dy) override;
    void scale(double k) override;
    Shape * clone() const override;

  private:
    double radius_x_;
    double radius_y_;
    point_t pos_;
  };
}

#endif
