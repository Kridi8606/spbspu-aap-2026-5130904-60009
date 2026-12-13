#include <cmath>
#include <cstddef>
#include <iostream>

#include "../common/diamond.hpp"
#include "../common/rectangle.hpp"
#include "../common/shape.hpp"
#include "../common/triangle.hpp"

namespace antonov
{

  enum StatusCode
  {
    status_ok = 0,
    status_invalid_input = 1
  };

  static const char invalid_input[] = "Error: invalid input\n";
  static const char invalid_scale[] = "Error: invalid scale coefficient\n";

  static void printFrame(const rectangle_t &frame)
  {
    std::cout << frame.width << ' ' << frame.height << ' ' << frame.pos.x << ' ' << frame.pos.y << '\n';
  }

  static rectangle_t boundShapes(const Shape *const *shapes, const std::size_t count)
  {
    const double half = 0.5;
    const rectangle_t first = shapes[0]->getFrameRect();
    double left = first.pos.x - first.width * half;
    double right = first.pos.x + first.width * half;
    double bottom = first.pos.y - first.height * half;
    double top = first.pos.y + first.height * half;

    for (std::size_t index = 1; index < count; ++index)
    {
      const rectangle_t frame = shapes[index]->getFrameRect();
      const double next_left = frame.pos.x - frame.width * half;
      const double next_right = frame.pos.x + frame.width * half;
      const double next_bottom = frame.pos.y - frame.height * half;
      const double next_top = frame.pos.y + frame.height * half;
      if (next_left < left)
      {
        left = next_left;
      }
      if (next_right > right)
      {
        right = next_right;
      }
      if (next_bottom < bottom)
      {
        bottom = next_bottom;
      }
      if (next_top > top)
      {
        top = next_top;
      }
    }

    return {right - left, top - bottom, {(left + right) * half, (bottom + top) * half}};
  }

  static void printShapes(const Shape *const *shapes, const std::size_t count)
  {
    double sum = 0.0;
    for (std::size_t index = 0; index < count; ++index)
    {
      const double area = shapes[index]->getArea();
      sum += area;
      std::cout << "area: " << area << '\n';
      std::cout << "frame: ";
      printFrame(shapes[index]->getFrameRect());
    }
    std::cout << "sum: " << sum << '\n';
    std::cout << "total-frame: ";
    printFrame(boundShapes(shapes, count));
  }

  static void scaleRelativeTo(Shape *const *shapes, const std::size_t count, const point_t pivot, const double factor)
  {
    const double neutral_scale = 1.0;
    for (std::size_t index = 0; index < count; ++index)
    {
      const point_t center = shapes[index]->getCenter();
      const double dx = (center.x - pivot.x) * (factor - neutral_scale);
      const double dy = (center.y - pivot.y) * (factor - neutral_scale);
      shapes[index]->scale(factor);
      shapes[index]->move(dx, dy);
    }
  }

}

int main()
{
  const double rectangle_width = 4.0;
  const double rectangle_height = 6.0;
  const double corner_x = 2.0;
  const double corner_y = 2.0;
  const double opposite_x = 6.0;
  const double opposite_y = 8.0;
  const double horizontal_diagonal = 6.0;
  const double vertical_diagonal = 8.0;
  const double frame_width = 10.0;
  const double frame_height = 4.0;
  const double frame_y = -2.0;
  const double wide_side = 6.0;
  const double right_base = 7.0;
  const double right_rise = 4.0;

  antonov::Rectangle rectangle_by_size = antonov::Rectangle({0.0, 0.0}, rectangle_width, rectangle_height);
  antonov::Rectangle rectangle_by_corners = antonov::Rectangle({corner_x, corner_y}, {opposite_x, opposite_y});
  antonov::Diamond diamond_by_diagonals = antonov::Diamond({1.0, 1.0}, horizontal_diagonal, vertical_diagonal);
  const antonov::rectangle_t diamond_frame = antonov::rectangle_t{frame_width, frame_height, {0.0, frame_y}};
  antonov::Diamond diamond_by_frame = antonov::Diamond(diamond_frame);
  antonov::Triangle triangle_wide = antonov::Triangle({0.0, 0.0}, {wide_side, 0.0}, {0.0, wide_side});
  antonov::Triangle triangle_right = antonov::Triangle({1.0, 1.0}, {right_base, 1.0}, {1.0, right_rise});

  const std::size_t shape_count = 6;
  antonov::Shape *const shapes[shape_count] = {&rectangle_by_size, &rectangle_by_corners, &diamond_by_diagonals,
      &diamond_by_frame, &triangle_wide, &triangle_right};

  std::cout << "before\n";
  antonov::printShapes(shapes, shape_count);

  double pivot_x = 0.0;
  double pivot_y = 0.0;
  double factor = 0.0;
  if (!(std::cin >> pivot_x >> pivot_y >> factor))
  {
    std::cerr << antonov::invalid_input;
    return antonov::status_invalid_input;
  }
  if (!std::isfinite(pivot_x) || !std::isfinite(pivot_y))
  {
    std::cerr << antonov::invalid_input;
    return antonov::status_invalid_input;
  }
  if (!std::isfinite(factor) || !(factor > 0.0))
  {
    std::cerr << antonov::invalid_scale;
    return antonov::status_invalid_input;
  }

  const antonov::point_t pivot{pivot_x, pivot_y};
  antonov::scaleRelativeTo(shapes, shape_count, pivot, factor);
  std::cout << "after\n";
  antonov::printShapes(shapes, shape_count);
  return antonov::status_ok;
}
