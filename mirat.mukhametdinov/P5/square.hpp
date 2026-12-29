#ifndef SQUARE_HPP
#define SQUARE_HPP

#include "rectangle.hpp"

namespace mukhametdinov {
  class Square: public Rectangle {
  public:
    Square(point_t center, double side);
  };
}

#endif
