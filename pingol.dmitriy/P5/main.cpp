#include <iostream>
#include <iomanip>
#include <stdexcept>
#include "rectangle.hpp"
#include "ring.hpp"
#include "ellipse.hpp"

namespace
{
  void clearShapes(pingol::Shape ** shapes, size_t count)
  {
    for (size_t i = 0; i < count; ++i)
    {
      delete shapes[i];
    }
  }

  void printShapesInfo(std::ostream & out, const pingol::Shape * const * shapes, size_t count)
  {
    double totalArea = 0.0;
    for (size_t i = 0; i < count; ++i)
    {
      totalArea += shapes[i]->getArea();
    }
    out << std::fixed << std::setprecision(2) << totalArea << "\n";

    for (size_t i = 0; i < count; ++i)
    {
      pingol::rectangle_t frame = shapes[i]->getFrameRect();
      out << frame.width << " " << frame.height << " " << frame.pos.x << " " << frame.pos.y << "\n";
    }
  }

  void scaleAroundPoint(pingol::Shape ** shapes, size_t count, const pingol::point_t & center, double factor)
  {
    if (factor <= 0.0)
    {
      throw std::invalid_argument("Scale factor must be positive");
    }

    for (size_t i = 0; i < count; ++i)
    {
      pingol::point_t oldPos = shapes[i]->getFrameRect().pos;
      shapes[i]->move(center);
      shapes[i]->scale(factor);
      double dx = (oldPos.x - center.x) * factor;
      double dy = (oldPos.y - center.y) * factor;
      shapes[i]->move(dx, dy);
    }
  }
}

int main()
{
  constexpr size_t SHAPES_COUNT = 3;
  pingol::Shape * shapes[SHAPES_COUNT] = {nullptr, nullptr, nullptr};

  try
  {
    shapes[0] = new pingol::Rectangle(4.0, 2.0, {1.0, 1.0});
    shapes[1] = new pingol::Ring(5.0, 3.0, {-2.0, 4.0});
    shapes[2] = new pingol::Ellipse(3.0, 6.0, {0.0, -3.0});

    printShapesInfo(std::cout, shapes, SHAPES_COUNT);

    double x = 0.0;
    double y = 0.0;
    double factor = 0.0;
    if (!(std::cin >> x >> y >> factor))
    {
      clearShapes(shapes, SHAPES_COUNT);
      std::cerr << "Error: invalid input\n";
      return 1;
    }

    scaleAroundPoint(shapes, SHAPES_COUNT, {x, y}, factor);
    printShapesInfo(std::cout, shapes, SHAPES_COUNT);
  }
  catch (const std::exception & e)
  {
    clearShapes(shapes, SHAPES_COUNT);
    std::cerr << "Error: " << e.what() << "\n";
    return 1;
  }

  clearShapes(shapes, SHAPES_COUNT);
  return 0;
}
