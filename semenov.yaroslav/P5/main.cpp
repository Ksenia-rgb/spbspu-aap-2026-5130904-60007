#include "print-figures.hpp"
#include "../common/Ellipse.hpp"
#include "../common/diamond.hpp"
#include "../common/rectangle.hpp"
#include "../common/scaling-demo.hpp"

int main()
{
  constexpr double RECTANGLE_HEIGHT = 5;
  constexpr double DIAMOND_WIDTH = 6;
  semenov::Rectangle rectangle({0, 0}, 4, RECTANGLE_HEIGHT);
  semenov::Diamond diamond({1, 1}, DIAMOND_WIDTH, 4);
  semenov::Ellipse ellipse({2, 3}, 4, 2);
  semenov::Shape* const figures[] = {&rectangle, &diamond, &ellipse};

  std::cout << "Before scaling:\n";
  semenov::printFigures(figures, sizeof(figures) / sizeof(*figures));

  semenov::point_t origin{};
  double factor = 0;
  std::cin >> origin.x >> origin.y >> factor;
  if (!std::cin || !semenov::validScale(origin, factor))
  {
    std::cerr << "Expected two finite coordinates and a positive finite scale factor.\n";
    return 1;
  }

  for (semenov::Shape* const figure : figures)
  {
    semenov::scaleFigure(*figure, origin, factor);
  }

  std::cout << "After scaling:\n";
  semenov::printFigures(figures, sizeof(figures) / sizeof(*figures));
  return 0;
}
