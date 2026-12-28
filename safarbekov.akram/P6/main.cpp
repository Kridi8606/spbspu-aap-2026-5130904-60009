#include <cstddef>
#include <exception>
#include <iomanip>
#include <iostream>
#include <stdexcept>
#include "../common/base-types.hpp"
#include "../common/complexquad.hpp"
#include "../common/composite-shape.hpp"
#include "../common/lab-tools.hpp"
#include "../common/rectangle.hpp"
#include "../common/regular.hpp"

namespace safarbekov
{
  constexpr point_t first_rectangle_center = {-3.0, 2.0};
  constexpr double first_rectangle_width = 6.0;
  constexpr double first_rectangle_height = 3.0;
  constexpr point_t second_rectangle_bottom_left = {2.0, -2.0};
  constexpr point_t second_rectangle_top_right = {7.0, 1.0};
  constexpr point_t quad_a = {-10.0, -4.0};
  constexpr point_t quad_b = {-6.0, 0.0};
  constexpr point_t quad_c = {-6.0, -4.0};
  constexpr point_t quad_d = {-10.0, 0.0};
  constexpr point_t hexagon_center = {6.0, 6.0};
  constexpr point_t hexagon_vertex = {6.0, 8.0};
  constexpr std::size_t hexagon_corners = 6;
  constexpr point_t pentagon_center = {-6.0, 6.0};
  constexpr double pentagon_radius = 2.0;
  constexpr std::size_t pentagon_corners = 5;
  constexpr std::size_t quad_position = 2;

  static void printReport(std::ostream& output, const char* heading, const CompositeShape& shapes)
  {
    double total_area = 0.0;
    rectangle_t total_frame = shapes.first().getFrameRect();
    output << "== " << heading << " ==\n";
    for (std::size_t i = 0; i < shapes.size(); ++i)
    {
      const Shape& shape = shapes.at(i);
      output << "Shape " << (i + 1) << ":\n";
      printShape(output, shape);
      total_area += shape.getArea();
      total_frame = uniteFrames(total_frame, shape.getFrameRect());
    }
    printTotal(output, total_area, total_frame);
  }

  static void runLab(std::istream& input, std::ostream& output)
  {
    const Rectangle rect1(first_rectangle_center, first_rectangle_width, first_rectangle_height);
    const Rectangle rect2(second_rectangle_bottom_left, second_rectangle_top_right);
    const Complexquad quad(quad_a, quad_b, quad_c, quad_d);
    const Regular hexagon(hexagon_center, hexagon_vertex, hexagon_corners);
    const Regular pentagon(pentagon_center, pentagon_radius, pentagon_corners);

    CompositeShape shapes;
    shapes.append(rect1);
    shapes.append(hexagon);
    shapes.preappend(rect2);
    shapes.add(quad_position, quad);
    shapes.append(pentagon);

    output << std::fixed << std::setprecision(output_precision);
    printReport(output, "Before scaling", shapes);

    point_t pivot = {0.0, 0.0};
    double factor = 0.0;
    readScalingParameters(input, output, pivot, factor);
    for (std::size_t i = 0; i < shapes.size(); ++i)
    {
      scaleAboutPoint(shapes.at(i), pivot, factor);
    }
    printReport(output, "After scaling", shapes);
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
