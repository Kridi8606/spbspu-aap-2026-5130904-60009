#include "shape.hpp"

#include <cmath>
#include <stdexcept>

antonov::Shape::Shape(const point_t center) noexcept:
  center_(center)
{}

antonov::Shape::~Shape() noexcept = default;

void antonov::Shape::move(const point_t center) noexcept
{
  center_ = center;
}

void antonov::Shape::move(const double dx, const double dy) noexcept
{
  center_.x += dx;
  center_.y += dy;
}

antonov::point_t antonov::Shape::getCenter() const noexcept
{
  return center_;
}

void antonov::Shape::checkScale(const double factor)
{
  if (!std::isfinite(factor) || !(factor > 0.0))
  {
    throw std::invalid_argument("Scale coefficient must be positive");
  }
}
