#include "rectangle.hpp"
#include "ring.hpp"
#include "square.hpp"
#include <algorithm>
#include <cstddef>
#include <exception>
#include <iostream>

namespace {
  const double half{0.5};

  void isoScale(Shape &shape, const point_t &p, double k)
  {
    const point_t before{shape.getFrameRect().pos};
    shape.move(p);
    shape.scale(k);
    shape.move((before.x - p.x) * k, (before.y - p.y) * k);
  }

  rectangle_t totalFrame(const Shape *const *const shapes, std::size_t n)
  {
    if (n == 0) {
      return {0.0, 0.0, {0.0, 0.0}};
    }
    const rectangle_t first{shapes[0]->getFrameRect()};
    double left{first.pos.x - first.width * half};
    double right{first.pos.x + first.width * half};
    double bottom{first.pos.y - first.height * half};
    double top{first.pos.y + first.height * half};

    for (std::size_t i{1}; i < n; ++i) {
      const rectangle_t r{shapes[i]->getFrameRect()};
      left = std::min(left, r.pos.x - r.width * half);
      right = std::max(right, r.pos.x + r.width * half);
      bottom = std::min(bottom, r.pos.y - r.height * half);
      top = std::max(top, r.pos.y + r.height * half);
    }
    return {right - left, top - bottom, {(left + right) * half, (bottom + top) * half}};
  }

  void printFrame(const rectangle_t &r)
  {
    std::cout << "width=" << r.width << " height=" << r.height;
    std::cout << " pos=(" << r.pos.x << ", " << r.pos.y << ")\n";
  }

  void report(const Shape *const *const shapes, std::size_t n)
  {
    double sum{0.0};
    for (std::size_t i{0}; i < n; ++i) {
      const double area{shapes[i]->getArea()};
      sum += area;
      std::cout << "Shape " << i + 1 << ": area = " << area << ", frame: ";
      printFrame(shapes[i]->getFrameRect());
    }
    std::cout << "Total area = " << sum << "\n";
    std::cout << "Total frame: ";
    printFrame(totalFrame(shapes, n));
  }
} // namespace

int main()
{
  try {
    const double rect_width{4.0};
    const double rect_height{2.0};
    const point_t rect_center{0.0, 0.0};
    const double sq1_side{3.0};
    const point_t sq1_center{5.0, 1.0};
    const double sq2_side{2.0};
    const point_t sq2_corner{-4.0, -3.0};
    const double ring1_outer{3.0};
    const double ring1_inner{1.0};
    const point_t ring1_center{2.0, -5.0};
    const double ring2_outer{2.0};
    const double ring2_inner{1.5};
    const point_t ring2_center{-6.0, 4.0};

    Rectangle rect(rect_width, rect_height, rect_center);
    Square sq1(sq1_side, sq1_center);
    Square sq2{Square::fromCorner(sq2_side, sq2_corner)};
    Ring ring1(ring1_outer, ring1_inner, ring1_center);
    Ring ring2(ring2_outer, ring2_inner, ring2_center);
    Shape *const shapes[]{&rect, &sq1, &sq2, &ring1, &ring2};
    const std::size_t shapes_count{sizeof(shapes) / sizeof(shapes[0])};

    std::cout << "Before scaling:\n";
    report(shapes, shapes_count);

    point_t p{};
    double k{};
    if (!(std::cin >> p.x >> p.y >> k)) {
      std::cerr << "Unexpected input\n";
      return 1;
    }
    if (k <= 0.0) {
      std::cerr << "Scale factor must be positive\n";
      return 1;
    }

    for (Shape *const shape : shapes) {
      isoScale(*shape, p, k);
    }
    std::cout << "After scaling:\n";
    report(shapes, shapes_count);
  } catch (const std::exception &e) {
    std::cerr << e.what() << "\n";
    return 1;
  }
  return 0;
}
