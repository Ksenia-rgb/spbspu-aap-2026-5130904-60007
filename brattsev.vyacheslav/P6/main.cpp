#include <cstddef>
#include <iostream>
#include <stdexcept>
#include <utility>

#include "../common/base-types.hpp"
#include "../common/circle.hpp"
#include "../common/rectangle.hpp"
#include "../common/shape.hpp"
#include "../common/square.hpp"
#include "composite-shape.hpp"
#include "poly-composite-shape.hpp"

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
  constexpr std::size_t SMALL_CAPACITY = 2;
}

int main()
{
  geom::CompositeShape root;
  root.reserve(SMALL_CAPACITY);

  try
  {
    geom::PolyCompositeShape inner;
    inner.append(new geom::Circle(TWO_POINT_FIVE, {1.0, NEG_ONE}));
    inner.append(new geom::Square(SIX, {TWO, THREE}));

    geom::PolyCompositeShape nested;
    nested.append(inner.clone());
    nested.append(new geom::Rectangle(TEN, FOUR, {0.0, 0.0}));

    geom::PolyCompositeShape outer;
    outer.append(nested.clone());
    outer.append(new geom::Circle(FIVE, {FOUR, FOUR}));

    root.append(new geom::Rectangle({NEG_FIVE, NEG_TWO}, {FIVE, TWO}));
    root.append(outer.clone());
    root.append(new geom::Square(FOUR, NEG_THREE, 1.0));

    geom::Shape* const shared_shape = new geom::Circle(TWO, {0.0, 0.0});
    root.append(shared_shape);
    const std::size_t dup_removed = root.merge(shared_shape);
    std::cout << "Duplicate removed by merge: " << dup_removed << "\n";

    geom::CompositeShape extra;
    extra.append(new geom::Square(THREE, {TWO, TWO}));
    extra.append(shared_shape->clone());
    const std::size_t merge_count = root.merge(extra);
    std::cout << "Merged from const composite, duplicates: " << merge_count << "\n";

    geom::CompositeShape movable;
    movable.append(new geom::Circle(TWO, {NEG_TWO, NEG_TWO}));
    const std::size_t moved_removed = root.merge(std::move(movable));
    std::cout << "Merged from rvalue composite, duplicates: " << moved_removed << "\n";

    const geom::CompositeShape& const_root = root;
    geom::Shape* const extra_shape = new geom::Rectangle(TWO, TWO, {0.0, 0.0});
    geom::CompositeShape* const extra_new = const_root.append(extra_shape);
    delete extra_shape;
    delete extra_new;

    std::size_t total_removed = 0;
    geom::CompositeShape* const deduped = const_root.merge(total_removed);
    std::cout << "Total duplicates in root: " << total_removed << "\n";
    delete deduped;

    root.shrink();
    std::cout << "Root size: " << root.size();
    std::cout << ", capacity: " << root.capacity();
    std::cout << ", area: " << root.getArea() << "\n";
    const geom::rectangle_t frame = root.getFrameRect();
    std::cout << "Frame: " << frame.width;
    std::cout << "x" << frame.height;
    std::cout << " at (" << frame.pos.x;
    std::cout << ", " << frame.pos.y << ")\n";

    geom::point_t center{0.0, 0.0};
    double factor = 0.0;
    std::cout << "Enter scaling center (x y) and factor: ";
    if (!(std::cin >> center.x >> center.y >> factor))
    {
      std::cerr << "Error: invalid input parameters\n";
      return 1;
    }

    if (factor <= 0.0)
    {
      std::cerr << "Error: scale factor must be positive\n";
      return 1;
    }

    const geom::point_t current_center = root.getFrameRect().pos;
    root.move(center);
    const geom::point_t moved_center = root.getFrameRect().pos;
    root.scale(factor);
    root.move((current_center.x - moved_center.x) * factor, (current_center.y - moved_center.y) * factor);

    std::cout << "After scaling:\n";
    std::cout << "Root area: " << root.getArea() << "\n";
    const geom::rectangle_t final_frame = root.getFrameRect();
    std::cout << "Final frame: " << final_frame.width;
    std::cout << "x" << final_frame.height;
    std::cout << " at (" << final_frame.pos.x;
    std::cout << ", " << final_frame.pos.y << ")\n";
  }
  catch (const std::exception& error)
  {
    std::cerr << "Error: " << error.what() << "\n";
    return 1;
  }

  return 0;
}
