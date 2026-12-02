#include "rectangle.hpp"

#include <cmath>
#include <stdexcept>

namespace
{

  bool isFinitePoint(const antonov::point_t point)
  {
    return std::isfinite(point.x) && std::isfinite(point.y);
  }

  bool isPositiveFinite(const double value)
  {
    return std::isfinite(value) && (value > 0.0);
  }

  antonov::point_t centerOf(const antonov::point_t first, const antonov::point_t second)
  {
    const double half = 0.5;
    return {(first.x + second.x) * half, (first.y + second.y) * half};
  }

}

antonov::Rectangle::Rectangle(const point_t center, const double width, const double height):
  Shape(center),
  width_(width),
  height_(height)
{
  if (!isFinitePoint(center) || !isPositiveFinite(width) || !isPositiveFinite(height))
  {
    throw std::invalid_argument("Rectangle dimensions must be positive");
  }
}

antonov::Rectangle::Rectangle(const point_t corner1, const point_t corner2):
  Rectangle(centerOf(corner1, corner2), std::abs(corner2.x - corner1.x), std::abs(corner2.y - corner1.y))
{}

bool antonov::Rectangle::operator==(const Rectangle &other) const noexcept
{
  const point_t center = getCenter();
  const point_t other_center = other.getCenter();
  return (center.x == other_center.x) && (center.y == other_center.y) && (width_ == other.width_)
      && (height_ == other.height_);
}

bool antonov::Rectangle::operator!=(const Rectangle &other) const noexcept
{
  return !(*this == other);
}

double antonov::Rectangle::getArea() const noexcept
{
  return width_ * height_;
}

antonov::rectangle_t antonov::Rectangle::getFrameRect() const noexcept
{
  return {width_, height_, getCenter()};
}

void antonov::Rectangle::scale(const double factor)
{
  checkScale(factor);
  width_ *= factor;
  height_ *= factor;
}

antonov::Shape *antonov::Rectangle::clone() const
{
  return new Rectangle(*this);
}
