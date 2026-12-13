#include <cstddef>
#include <iostream>
#include <stdexcept>
#include <ellipse.hpp>
#include <rectangle.hpp>
#include <ring.hpp>
#include "composite-shape.hpp"

namespace pingol
{
  void scaleCompositeFromPoint(CompositeShape & composite, const point_t & anchor, double k)
  {
    if (k <= 0.0)
    {
      throw std::invalid_argument("Scale factor must be positive");
    }
    const point_t old_center = composite.getFrameRect().pos;
    composite.move(anchor);
    composite.scale(k);
    const double dx = (old_center.x - anchor.x) * k;
    const double dy = (old_center.y - anchor.y) * k;
    composite.move(dx, dy);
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
  pingol::CompositeShape composite;
  composite.append(pingol::Rectangle(4.0, 2.0, {0.0, 0.0}));
  composite.preappend(pingol::Ring(5.0, 2.0, {2.0, 2.0}));
  composite.add(1, pingol::Ellipse(3.0, 2.0, {-1.0, 3.0}));
  composite.append(pingol::Rectangle({1.0, 1.0}, {5.0, 3.0}));
  composite.append(pingol::Ring(4.0, {-2.0, -1.0}));
  composite.append(pingol::Ellipse(2.5, {4.0, -2.0}));

  std::cout << "Before scaling:\n";
  pingol::printCompositeInfo(std::cout, composite);

  double anchor_x = 0.0;
  double anchor_y = 0.0;
  double scale_factor = 0.0;

  if (!(std::cin >> anchor_x >> anchor_y >> scale_factor) || scale_factor <= 0.0)
  {
    std::cerr << "Error: invalid scaling parameters\n";
    return 1;
  }

  const pingol::point_t anchor{anchor_x, anchor_y};
  pingol::scaleCompositeFromPoint(composite, anchor, scale_factor);

  std::cout << "\nAfter scaling:\n";
  pingol::printCompositeInfo(std::cout, composite);

  return 0;
}
