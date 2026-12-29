#include "rectangle.hpp"
#include "ring.hpp"
#include "square.hpp"
#include <algorithm>
#include <cmath>
#include <iostream>

namespace mukhametdinov {
  void scaleAll(Shape *const shapes[], int count, point_t point, double k)
  {
    for (int i = 0; i < count; ++i) {
      const point_t center = shapes[i]->getFrameRect().pos;
      const double dx = center.x - point.x;
      const double dy = center.y - point.y;
      shapes[i]->scale(k);
      shapes[i]->move(point);
      shapes[i]->move(dx * k, dy * k);
    }
  }

  void printFrame(rectangle_t frame)
  {
    std::cout << "width = " << frame.width << ", height = " << frame.height;
    std::cout << ", center = (" << frame.pos.x << ", " << frame.pos.y << ")\n";
  }

  void printAll(const Shape *const shapes[], int count)
  {
    const point_t start = shapes[0]->getFrameRect().pos;
    double left = start.x;
    double right = start.x;
    double bottom = start.y;
    double top = start.y;
    double total = 0.0;

    for (int i = 0; i < count; ++i) {
      const double area = shapes[i]->getArea();
      const rectangle_t frame = shapes[i]->getFrameRect();
      total += area;
      std::cout << "Shape " << i + 1 << ": area = " << area << ", ";
      printFrame(frame);

      left = std::min(left, frame.pos.x - frame.width / 2);
      right = std::max(right, frame.pos.x + frame.width / 2);
      bottom = std::min(bottom, frame.pos.y - frame.height / 2);
      top = std::max(top, frame.pos.y + frame.height / 2);
    }

    const point_t center = {(left + right) / 2, (bottom + top) / 2};
    std::cout << "Total area = " << total << '\n';
    std::cout << "Overall frame: ";
    printFrame({right - left, top - bottom, center});
  }
}

int main()
{
  using namespace mukhametdinov;
  Rectangle rectangle({0, 0}, 4, 2);
  Ring ring({4, 1}, 1, 2);
  Square square({-2, 3}, 2);
  Shape *const shapes[] = {&rectangle, &ring, &square};
  const int count = 3;

  std::cout << "Before scaling (rectangle, ring, square):\n";
  printAll(shapes, count);

  point_t point{};
  double k = 0.0;
  std::cout << "Enter x, y and scale factor:\n";
  if (!(std::cin >> point.x >> point.y >> k)) {
    std::cerr << "Invalid input\n";
    return 1;
  }
  if (!std::isfinite(point.x) || !std::isfinite(point.y) || !std::isfinite(k) || k <= 0) {
    std::cerr << "Expected finite coordinates and a positive scale factor\n";
    return 1;
  }

  scaleAll(shapes, count, point, k);
  std::cout << "After scaling:\n";
  printAll(shapes, count);
  return 0;
}
