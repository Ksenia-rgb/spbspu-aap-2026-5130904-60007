#ifndef BASE_TYPES_HPP
#define BASE_TYPES_HPP

namespace pingol
{
  struct point_t
  {
    double x;
    double y;
  };

  struct rectangle_t
  {
    double width;
    double height;
    point_t pos;
  };

  rectangle_t getFrameRect(const rectangle_t & rect);
}

#endif
