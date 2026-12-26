#include <cstddef>
#include <iostream>
#include <stdexcept>
#include <utility>
#include <ellipse.hpp>
#include <rectangle.hpp>
#include <ring.hpp>
#include "composite-shape.hpp"

namespace pingol
{
  void scaleShapeFromPoint(Shape & shape, const point_t & anchor, double k)
  {
    if (k <= 0.0)
    {
      throw std::invalid_argument("Scale factor must be positive");
    }
    const point_t old_center = shape.getFrameRect().pos;
    shape.move(anchor);
    shape.scale(k);
    const double dx = (old_center.x - anchor.x) * k;
    const double dy = (old_center.y - anchor.y) * k;
    shape.move(dx, dy);
  }

  void printCompositeInfo(std::ostream & out, const CompositeShape & composite)
  {
    for (std::size_t i = 0; i < composite.size(); ++i)
    {
      const Shape & item = composite.get(i);
      const rectangle_t frame = item.getFrameRect();
      out << "Shape " << (i + 1) << ": area = " << item.getArea() << ", frame = (" << frame.width << " x "
          << frame.height << " at [" << frame.pos.x << ", " << frame.pos.y << "])\n";
    }
    const rectangle_t total_frame = composite.getFrameRect();
    out << "Total area: " << composite.getArea() << "\n";
    out << "Total frame: (" << total_frame.width << " x " << total_frame.height << " at [" << total_frame.pos.x << ", "
        << total_frame.pos.y << "])\n";
  }
}

int main()
{
  pingol::CompositeShape main_composite;
  main_composite.append(pingol::Rectangle(4.0, 2.0, {0.0, 0.0}));
  main_composite.preappend(pingol::Ring(5.0, 2.0, {2.0, 2.0}));

  pingol::CompositeShape extra_part;
  extra_part.append(pingol::Ellipse(3.0, 2.0, {-1.0, 3.0}));
  extra_part.append(pingol::Rectangle({1.0, 1.0}, {5.0, 3.0}));

  main_composite.merge(extra_part);

  pingol::CompositeShape nested;
  nested.append(pingol::Ring(4.0, {-2.0, -1.0}));
  nested.append(pingol::Ellipse(2.5, {4.0, -2.0}));

  main_composite.append(nested);
  main_composite.mergeAt(1, std::move(nested));

  std::cout << "Before scaling:\n";
  pingol::printCompositeInfo(std::cout, main_composite);

  double anchor_x = 0.0;
  double anchor_y = 0.0;
  double scale_factor = 0.0;

  if (!(std::cin >> anchor_x >> anchor_y >> scale_factor) || scale_factor <= 0.0)
  {
    std::cerr << "Error: invalid scaling parameters\n";
    return 1;
  }

  const pingol::point_t anchor{anchor_x, anchor_y};
  pingol::scaleShapeFromPoint(main_composite, anchor, scale_factor);

  std::cout << "\nAfter scaling:\n";
  pingol::printCompositeInfo(std::cout, main_composite);

  return 0;
}
