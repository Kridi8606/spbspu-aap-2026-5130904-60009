#include "lab-tools.hpp"
#include <algorithm>
#include <iostream>
#include <stdexcept>
#include "validation.hpp"

void safarbekov::readScalingParameters(std::istream& input, std::ostream& output, point_t& pivot, double& factor)
{
  output << "Enter scaling point (x y) and factor: ";
  if (!(input >> pivot.x >> pivot.y >> factor))
  {
    if (input.bad())
    {
      throw std::runtime_error("cannot read scaling parameters");
    }
    throw std::invalid_argument("expected scaling point x y and a scale factor");
  }
  validation::checkPoint(pivot);
  validation::checkScaleFactor(factor);
}

void safarbekov::scaleAboutPoint(Shape& shape, const point_t& pivot, double factor)
{
  const point_t before = shape.getFrameRect().pos;
  shape.scale(factor);
  const point_t after = shape.getFrameRect().pos;
  const double target_x = pivot.x + factor * (before.x - pivot.x);
  const double target_y = pivot.y + factor * (before.y - pivot.y);
  shape.move(target_x - after.x, target_y - after.y);
}

safarbekov::rectangle_t safarbekov::uniteFrames(const rectangle_t& first, const rectangle_t& second)
{
  const double min_x = std::min(first.pos.x - first.width / 2, second.pos.x - second.width / 2);
  const double max_x = std::max(first.pos.x + first.width / 2, second.pos.x + second.width / 2);
  const double min_y = std::min(first.pos.y - first.height / 2, second.pos.y - second.height / 2);
  const double max_y = std::max(first.pos.y + first.height / 2, second.pos.y + second.height / 2);
  return {max_x - min_x, max_y - min_y, {(min_x + max_x) / 2, (min_y + max_y) / 2}};
}

void safarbekov::printFrame(std::ostream& output, const rectangle_t& frame)
{
  output << "center (" << frame.pos.x << ", " << frame.pos.y << "), ";
  output << "width " << frame.width << ", height " << frame.height << '\n';
}

void safarbekov::printShape(std::ostream& output, const Shape& shape)
{
  output << "  area: " << shape.getArea() << '\n';
  output << "  frame: ";
  printFrame(output, shape.getFrameRect());
}

void safarbekov::printTotal(std::ostream& output, double total_area, const rectangle_t& total_frame)
{
  validation::checkFrame(total_frame);
  output << "Total area: " << total_area << '\n';
  output << "Total frame: ";
  printFrame(output, total_frame);
  output.flush();
  if (!output)
  {
    throw std::runtime_error("cannot write shape parameters");
  }
}

int safarbekov::reportError(const std::exception& error, int code)
{
  std::cerr << "Error: " << error.what() << '\n';
  return code;
}
