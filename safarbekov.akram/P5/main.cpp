#include <cstddef>
#include <exception>
#include <iomanip>
#include <iostream>
#include <stdexcept>
#include "../common/base-types.hpp"
#include "../common/complexquad.hpp"
#include "../common/lab-tools.hpp"
#include "../common/rectangle.hpp"
#include "../common/regular.hpp"
#include "../common/shape.hpp"

namespace safarbekov
{
  constexpr std::size_t shape_count = 5;

  constexpr point_t first_rectangle_center = {0.0, 0.0};
  constexpr double first_rectangle_width = 4.0;
  constexpr double first_rectangle_height = 2.0;
  constexpr point_t second_rectangle_bottom_left = {1.0, 1.0};
  constexpr point_t second_rectangle_top_right = {5.0, 4.0};
  constexpr point_t quad_a = {8.0, 0.0};
  constexpr point_t quad_b = {12.0, 4.0};
  constexpr point_t quad_c = {12.0, 0.0};
  constexpr point_t quad_d = {8.0, 4.0};
  constexpr point_t hexagon_center = {-5.0, -5.0};
  constexpr point_t hexagon_vertex = {-5.0, -3.0};
  constexpr std::size_t hexagon_corners = 6;
  constexpr point_t pentagon_center = {-5.0, 5.0};
  constexpr double pentagon_radius = 3.0;
  constexpr std::size_t pentagon_corners = 5;

  using shape_array_t = Shape* [shape_count];
  using name_array_t = const char* [shape_count];

  static void printReport(
      std::ostream& output, const char* heading, const name_array_t& names, const shape_array_t& shapes)
  {
    double total_area = 0.0;
    rectangle_t total_frame = shapes[0]->getFrameRect();
    output << "== " << heading << " ==\n";
    for (std::size_t i = 0; i < shape_count; ++i)
    {
      output << names[i] << ":\n";
      printShape(output, *shapes[i]);
      total_area += shapes[i]->getArea();
      total_frame = uniteFrames(total_frame, shapes[i]->getFrameRect());
    }
    printTotal(output, total_area, total_frame);
  }

  static void runLab(std::istream& input, std::ostream& output)
  {
    Rectangle rect1(first_rectangle_center, first_rectangle_width, first_rectangle_height);
    Rectangle rect2(second_rectangle_bottom_left, second_rectangle_top_right);
    Complexquad quad(quad_a, quad_b, quad_c, quad_d);
    Regular hexagon(hexagon_center, hexagon_vertex, hexagon_corners);
    Regular pentagon(pentagon_center, pentagon_radius, pentagon_corners);

    const shape_array_t shapes = {&rect1, &rect2, &quad, &hexagon, &pentagon};
    const name_array_t names
        = {"Rectangle (center, size)", "Rectangle (corners)", "Complexquad", "Regular (vertex)", "Regular (radius)"};

    output << std::fixed << std::setprecision(output_precision);
    printReport(output, "Before scaling", names, shapes);

    point_t pivot = {0.0, 0.0};
    double factor = 0.0;
    readScalingParameters(input, output, pivot, factor);
    for (Shape* const shape : shapes)
    {
      scaleAboutPoint(*shape, pivot, factor);
    }
    printReport(output, "After scaling", names, shapes);
  }
}

int main()
{
  try
  {
    safarbekov::runLab(std::cin, std::cout);
  }
  catch (const std::invalid_argument& error)
  {
    return safarbekov::reportError(error, safarbekov::invalid_input_code);
  }
  catch (const std::range_error& error)
  {
    return safarbekov::reportError(error, safarbekov::invalid_input_code);
  }
  catch (const std::exception& error)
  {
    return safarbekov::reportError(error, safarbekov::internal_error_code);
  }
  return safarbekov::success_code;
}
