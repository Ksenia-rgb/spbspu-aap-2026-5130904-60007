#include "square.hpp"

namespace mukhametdinov {
  Square::Square(point_t center, double side):
    Rectangle(center, side, side)
  {}
}
