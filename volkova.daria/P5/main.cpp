#include <iostream>
#include <stdexcept>
#include "ring.hpp"
#include "ellipse.hpp"

namespace volkova
{
  void printShapeInfo(const Shape& shape)
  {
    const rectangle_t frame = shape.getFrameRect();
    std::cout << shape.getArea() << " " << frame.pos.x << " " << frame.pos.y << " " << frame.width << " "
              << frame.height << "\n";
  }

  void scaleShapes(Shape** shapes, size_t count, const point_t& point, double coefficient)
  {
    for (size_t i = 0; i < count; ++i)
    {
      const rectangle_t frame = shapes[i]->getFrameRect();
      shapes[i]->move(point);
      shapes[i]->scale(coefficient);
      const double dx = (frame.pos.x - point.x) * coefficient;
      const double dy = (frame.pos.y - point.y) * coefficient;
      shapes[i]->move(dx, dy);
    }
  }
}

int main()
{
  try
  {
    const volkova::point_t ring_center = {0.0, 0.0};
    const volkova::point_t ellipse_center = {3.0, 3.0};

    const double ring_outer = 5.0;
    const double ring_inner = 2.0;
    const double ellipse_rx = 4.0;
    const double ellipse_ry = 2.0;

    volkova::Ring ring(ring_center, ring_outer, ring_inner);
    volkova::Ellipse ellipse(ellipse_center, ellipse_rx, ellipse_ry);

    volkova::Shape* shapes[] = {&ring, &ellipse};
    const size_t count = 2;

    for (size_t i = 0; i < count; ++i)
    {
      volkova::printShapeInfo(*shapes[i]);
    }

    double scale_x = 0.0;
    double scale_y = 0.0;
    double coefficient = 0.0;

    if (!(std::cin >> scale_x >> scale_y >> coefficient) || coefficient <= 0.0)
    {
      std::cerr << "Invalid scale parameters\n";
      return 1;
    }

    const volkova::point_t scale_point = {scale_x, scale_y};
    volkova::scaleShapes(shapes, count, scale_point, coefficient);

    for (size_t i = 0; i < count; ++i)
    {
      volkova::printShapeInfo(*shapes[i]);
    }
  }
  catch (const std::exception& e)
  {
    std::cerr << e.what() << "\n";
    return 1;
  }

  return 0;
}
