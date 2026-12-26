#include <cstddef>
#include <exception>
#include <iostream>
#include "../common/ellipse.hpp"
#include "../common/rectangle.hpp"
#include "../common/triangle.hpp"
#include "shape-utils.hpp"

int main()
{
  try
  {
    constexpr double rect_width = 5.0;
    constexpr double rect_height = 6.0;
    chinikov::Rectangle rect({0.0, 0.0}, rect_width, rect_height);

    constexpr double tri_bx = 4.0;
    constexpr double tri_by = 6.0;
    constexpr double tri_cx = 10.0;
    chinikov::Triangle triang({0.0, 0.0}, {tri_bx, tri_by}, {tri_cx, 0.0});

    constexpr double ell_rx = 10.0;
    constexpr double ell_ry = 5.0;
    chinikov::Ellipse ell(ell_rx, ell_ry, {0.0, 0.0});

    constexpr std::size_t shape_size = 3;
    chinikov::Shape* const shapes[shape_size] = {&rect, &triang, &ell};

    std::cout << "Before scaling:\n";
    chinikov::printShapes(std::cout, shapes, shape_size);

    double x = 0.0;
    double y = 0.0;
    double factor = 0.0;
    if (!(std::cin >> x >> y >> factor))
    {
      std::cerr << "Invalid input\n";
      return 1;
    }

    chinikov::scaleShapes(shapes, shape_size, {x, y}, factor);

    std::cout << "After scaling:\n";
    chinikov::printShapes(std::cout, shapes, shape_size);
  }
  catch (const std::exception& e)
  {
    std::cerr << e.what() << '\n';
    return 1;
  }

  return 0;
}
