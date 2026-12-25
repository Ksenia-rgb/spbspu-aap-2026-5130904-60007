#include <algorithm>
#include <cstddef>
#include <iostream>
#include <stdexcept>
#include "base-types.hpp"
#include "shape.hpp"

namespace pingol
{
  constexpr double pi_const = 3.14159265358979323846;

  class Rectangle: public Shape
  {
  public:
    Rectangle(double width, double height, const point_t & pos):
      width_(width),
      height_(height),
      pos_(pos)
    {
      if (width_ <= 0.0 || height_ <= 0.0)
      {
        throw std::invalid_argument("Rectangle dimensions must be positive");
      }
    }

    Rectangle(const point_t & bottom_left, const point_t & top_right):
      width_(top_right.x - bottom_left.x),
      height_(top_right.y - bottom_left.y),
      pos_({(bottom_left.x + top_right.x) / 2.0, (bottom_left.y + top_right.y) / 2.0})
    {
      if (width_ <= 0.0 || height_ <= 0.0)
      {
        throw std::invalid_argument("Invalid rectangle corner coordinates");
      }
    }

    double getArea() const override
    {
      return width_ * height_;
    }

    rectangle_t getFrameRect() const override
    {
      return {width_, height_, pos_};
    }

    void move(const point_t & new_pos) override
    {
      pos_ = new_pos;
    }

    void move(double dx, double dy) override
    {
      pos_.x += dx;
      pos_.y += dy;
    }

    void scale(double k) override
    {
      if (k <= 0.0)
      {
        throw std::invalid_argument("Scale factor must be positive");
      }
      width_ *= k;
      height_ *= k;
    }

  private:
    double width_;
    double height_;
    point_t pos_;
  };

  class Ring: public Shape
  {
  public:
    Ring(double outer_radius, double inner_radius, const point_t & pos):
      outer_radius_(outer_radius),
      inner_radius_(inner_radius),
      pos_(pos)
    {
      if (outer_radius_ <= 0.0 || inner_radius_ < 0.0 || inner_radius_ >= outer_radius_)
      {
        throw std::invalid_argument("Invalid ring radii");
      }
    }

    Ring(double outer_radius, const point_t & pos):
      Ring(outer_radius, outer_radius / 2.0, pos)
    {}

    double getArea() const override
    {
      return pi_const * (outer_radius_ * outer_radius_ - inner_radius_ * inner_radius_);
    }

    rectangle_t getFrameRect() const override
    {
      return {2.0 * outer_radius_, 2.0 * outer_radius_, pos_};
    }

    void move(const point_t & new_pos) override
    {
      pos_ = new_pos;
    }

    void move(double dx, double dy) override
    {
      pos_.x += dx;
      pos_.y += dy;
    }

    void scale(double k) override
    {
      if (k <= 0.0)
      {
        throw std::invalid_argument("Scale factor must be positive");
      }
      outer_radius_ *= k;
      inner_radius_ *= k;
    }

  private:
    double outer_radius_;
    double inner_radius_;
    point_t pos_;
  };

  class Ellipse: public Shape
  {
  public:
    Ellipse(double radius_x, double radius_y, const point_t & pos):
      radius_x_(radius_x),
      radius_y_(radius_y),
      pos_(pos)
    {
      if (radius_x_ <= 0.0 || radius_y_ <= 0.0)
      {
        throw std::invalid_argument("Ellipse radii must be positive");
      }
    }

    Ellipse(double radius, const point_t & pos):
      Ellipse(radius, radius, pos)
    {}

    double getArea() const override
    {
      return pi_const * radius_x_ * radius_y_;
    }

    rectangle_t getFrameRect() const override
    {
      return {2.0 * radius_x_, 2.0 * radius_y_, pos_};
    }

    void move(const point_t & new_pos) override
    {
      pos_ = new_pos;
    }

    void move(double dx, double dy) override
    {
      pos_.x += dx;
      pos_.y += dy;
    }

    void scale(double k) override
    {
      if (k <= 0.0)
      {
        throw std::invalid_argument("Scale factor must be positive");
      }
      radius_x_ *= k;
      radius_y_ *= k;
    }

  private:
    double radius_x_;
    double radius_y_;
    point_t pos_;
  };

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

  rectangle_t getTotalFrameRect(const Shape * const * shapes, std::size_t count)
  {
    if (count == 0)
    {
      return {0.0, 0.0, {0.0, 0.0}};
    }

    const rectangle_t first = shapes[0]->getFrameRect();
    double min_x = first.pos.x - first.width / 2.0;
    double max_x = first.pos.x + first.width / 2.0;
    double min_y = first.pos.y - first.height / 2.0;
    double max_y = first.pos.y + first.height / 2.0;

    for (std::size_t i = 1; i < count; ++i)
    {
      const rectangle_t rect = shapes[i]->getFrameRect();
      min_x = std::min(min_x, rect.pos.x - rect.width / 2.0);
      max_x = std::max(max_x, rect.pos.x + rect.width / 2.0);
      min_y = std::min(min_y, rect.pos.y - rect.height / 2.0);
      max_y = std::max(max_y, rect.pos.y + rect.height / 2.0);
    }

    return {max_x - min_x, max_y - min_y, {(min_x + max_x) / 2.0, (min_y + max_y) / 2.0}};
  }

  void printShapesInfo(std::ostream & out, const Shape * const * shapes, std::size_t count)
  {
    double total_area = 0.0;
    for (std::size_t i = 0; i < count; ++i)
    {
      const double area = shapes[i]->getArea();
      const rectangle_t frame = shapes[i]->getFrameRect();
      total_area += area;
      out << "Shape " << (i + 1) << ": area = " << area << ", frame = (" << frame.width << " x " << frame.height
          << " at [" << frame.pos.x << ", " << frame.pos.y << "])\n";
    }
    const rectangle_t total_frame = getTotalFrameRect(shapes, count);
    out << "Total area: " << total_area << "\n";
    out << "Total frame: (" << total_frame.width << " x " << total_frame.height << " at [" << total_frame.pos.x << ", "
        << total_frame.pos.y << "])\n";
  }
}

int main()
{
  pingol::Rectangle rect1(4.0, 2.0, {0.0, 0.0});
  pingol::Rectangle rect2({1.0, 1.0}, {5.0, 3.0});
  pingol::Ring ring1(5.0, 2.0, {2.0, 2.0});
  pingol::Ring ring2(4.0, {-2.0, -1.0});
  pingol::Ellipse ellipse1(3.0, 2.0, {-1.0, 3.0});
  pingol::Ellipse ellipse2(2.5, {4.0, -2.0});

  constexpr std::size_t shapes_count = 6;
  pingol::Shape * shapes[shapes_count] = {&rect1, &rect2, &ring1, &ring2, &ellipse1, &ellipse2};

  std::cout << "Before scaling:\n";
  pingol::printShapesInfo(std::cout, shapes, shapes_count);

  double anchor_x = 0.0;
  double anchor_y = 0.0;
  double scale_factor = 0.0;

  if (!(std::cin >> anchor_x >> anchor_y >> scale_factor) || scale_factor <= 0.0)
  {
    std::cerr << "Error: invalid scaling parameters\n";
    return 1;
  }

  const pingol::point_t anchor{anchor_x, anchor_y};
  for (std::size_t i = 0; i < shapes_count; ++i)
  {
    pingol::scaleShapeFromPoint(*shapes[i], anchor, scale_factor);
  }

  std::cout << "\nAfter scaling:\n";
  pingol::printShapesInfo(std::cout, shapes, shapes_count);

  return 0;
}
