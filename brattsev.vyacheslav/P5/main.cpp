#include <cstddef>
#include <iostream>
#include <stdexcept>

#include "../common/base-types.hpp"
#include "../common/circle.hpp"
#include "../common/rectangle.hpp"
#include "../common/shape.hpp"
#include "../common/square.hpp"
#include "shape_utils.hpp"

namespace
{
  constexpr double TWO = 2.0;
  constexpr double TWO_POINT_FIVE = 2.5;
  constexpr double THREE = 3.0;
  constexpr double FOUR = 4.0;
  constexpr double FIVE = 5.0;
  constexpr double SIX = 6.0;
  constexpr double TEN = 10.0;
  constexpr double NEG_FIVE = -5.0;
  constexpr double NEG_THREE = -3.0;
  constexpr double NEG_TWO = -2.0;
  constexpr double NEG_ONE = -1.0;
  constexpr std::size_t SHAPE_COUNT = 6;
}

int main()
{
  geom::Shape * shapes[SHAPE_COUNT] = {nullptr, nullptr, nullptr, nullptr, nullptr, nullptr};
  std::size_t count = 0;

  try
  {
    shapes[count++] = new geom::Rectangle(TEN, FOUR, {0.0, 0.0});
    shapes[count++] = new geom::Rectangle({NEG_FIVE, NEG_TWO}, {FIVE, TWO});
    shapes[count++] = new geom::Square(SIX, {TWO, THREE});
    shapes[count++] = new geom::Square(FOUR, NEG_THREE, 1.0);
    shapes[count++] = new geom::Circle(FIVE, {1.0, NEG_ONE});
    shapes[count++] = new geom::Circle(TWO_POINT_FIVE, FOUR, FOUR);
  }
  catch (const std::exception & e)
  {
    std::cerr << "Init error: " << e.what() << "\n";
    geom::freeShapes(shapes, count);
    return 1;
  }

  std::cout << "Before scaling:\n";
  geom::printShapesInfo(std::cout, shapes, count);
  const geom::rectangle_t initial_frame = geom::getTotalFrameRect(shapes, count);
  std::cout << "Total area: ";
  std::cout << geom::getTotalArea(shapes, count) << "\n";
  std::cout << "Box: " << initial_frame.width;
  std::cout << "x" << initial_frame.height << "\n";
  std::cout << "Box pos: " << initial_frame.pos.x;
  std::cout << ", " << initial_frame.pos.y << "\n";

  geom::point_t center{0.0, 0.0};
  double factor = 0.0;
  std::cout << "Enter x y factor: ";
  if (!(std::cin >> center.x >> center.y >> factor))
  {
    std::cerr << "Error: invalid input parameters\n";
    geom::freeShapes(shapes, count);
    return 1;
  }

  try
  {
    geom::scaleShapes(shapes, count, center, factor);
  }
  catch (const std::exception & e)
  {
    std::cerr << "Error: " << e.what() << "\n";
    geom::freeShapes(shapes, count);
    return 1;
  }

  std::cout << "\nAfter scaling:\n";
  geom::printShapesInfo(std::cout, shapes, count);
  const geom::rectangle_t final_frame = geom::getTotalFrameRect(shapes, count);
  std::cout << "Total area: ";
  std::cout << geom::getTotalArea(shapes, count) << "\n";
  std::cout << "Box: " << final_frame.width;
  std::cout << "x" << final_frame.height << "\n";
  std::cout << "Box pos: " << final_frame.pos.x;
  std::cout << ", " << final_frame.pos.y << "\n";

  geom::freeShapes(shapes, count);
  return 0;
}
