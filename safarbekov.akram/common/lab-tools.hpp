#ifndef LAB_TOOLS_HPP
#define LAB_TOOLS_HPP

#include <exception>
#include <istream>
#include <ostream>
#include "base-types.hpp"
#include "shape.hpp"

namespace safarbekov
{
  constexpr int success_code = 0;
  constexpr int invalid_input_code = 1;
  constexpr int internal_error_code = 2;
  constexpr int output_precision = 3;

  void readScalingParameters(std::istream& input, std::ostream& output, point_t& pivot, double& factor);
  void scaleAboutPoint(Shape& shape, const point_t& pivot, double factor);
  rectangle_t uniteFrames(const rectangle_t& first, const rectangle_t& second);
  void printFrame(std::ostream& output, const rectangle_t& frame);
  void printShape(std::ostream& output, const Shape& shape);
  void printTotal(std::ostream& output, double total_area, const rectangle_t& total_frame);
  int reportError(const std::exception& error, int code);
}

#endif
