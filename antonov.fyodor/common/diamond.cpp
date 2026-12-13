#include "diamond.hpp"

#include <cmath>
#include <stdexcept>

namespace
{

  const double half = 0.5;

  bool isFinitePoint(const antonov::point_t point)
  {
    return std::isfinite(point.x) && std::isfinite(point.y);
  }

  bool isPositiveFinite(const double value)
  {
    return std::isfinite(value) && (value > 0.0);
  }

}

antonov::Diamond::Diamond(const point_t center, const double horizontal_diagonal, const double vertical_diagonal):
  Shape(center),
  horizontal_diagonal_(horizontal_diagonal),
  vertical_diagonal_(vertical_diagonal)
{
  if (!isFinitePoint(center) || !isPositiveFinite(horizontal_diagonal) || !isPositiveFinite(vertical_diagonal))
  {
    throw std::invalid_argument("Diamond diagonals must be positive");
  }
}

antonov::Diamond::Diamond(const rectangle_t frame):
  Diamond(frame.pos, frame.width, frame.height)
{}

bool antonov::Diamond::operator==(const Diamond &other) const noexcept
{
  const point_t center = getCenter();
  const point_t other_center = other.getCenter();
  return (center.x == other_center.x) && (center.y == other_center.y)
      && (horizontal_diagonal_ == other.horizontal_diagonal_) && (vertical_diagonal_ == other.vertical_diagonal_);
}

bool antonov::Diamond::operator!=(const Diamond &other) const noexcept
{
  return !(*this == other);
}

double antonov::Diamond::getArea() const noexcept
{
  return horizontal_diagonal_ * vertical_diagonal_ * half;
}

antonov::rectangle_t antonov::Diamond::getFrameRect() const noexcept
{
  return {horizontal_diagonal_, vertical_diagonal_, getCenter()};
}

void antonov::Diamond::scale(const double factor)
{
  checkScale(factor);
  horizontal_diagonal_ *= factor;
  vertical_diagonal_ *= factor;
}

antonov::Shape *antonov::Diamond::clone() const
{
  return new Diamond(*this);
}
