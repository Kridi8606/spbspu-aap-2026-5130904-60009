#include "triangle.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace
{

  const double half = 0.5;
  const double vertex_count = 3.0;

  bool isFinitePoint(const antonov::point_t point)
  {
    return std::isfinite(point.x) && std::isfinite(point.y);
  }

  double areaOf(const antonov::point_t first, const antonov::point_t second, const antonov::point_t third)
  {
    const double cross = (second.x - first.x) * (third.y - first.y) - (third.x - first.x) * (second.y - first.y);
    return std::abs(cross) * half;
  }

  antonov::point_t centroidOf(const antonov::point_t first, const antonov::point_t second, const antonov::point_t third)
  {
    return {(first.x + second.x + third.x) / vertex_count, (first.y + second.y + third.y) / vertex_count};
  }

  antonov::point_t shiftPoint(const antonov::point_t point, const double dx, const double dy)
  {
    return {point.x + dx, point.y + dy};
  }

  antonov::point_t scalePoint(const antonov::point_t point, const antonov::point_t center, const double factor)
  {
    return {center.x + (point.x - center.x) * factor, center.y + (point.y - center.y) * factor};
  }

  bool samePoint(const antonov::point_t left, const antonov::point_t right)
  {
    return (left.x == right.x) && (left.y == right.y);
  }

}

antonov::Triangle::Triangle(const point_t first, const point_t second, const point_t third):
  Shape(centroidOf(first, second, third)),
  first_(first),
  second_(second),
  third_(third)
{
  const bool points_ok = isFinitePoint(first) && isFinitePoint(second) && isFinitePoint(third);
  if (!points_ok || !(areaOf(first, second, third) > 0.0))
  {
    throw std::invalid_argument("Triangle is degenerate");
  }
}

bool antonov::Triangle::operator==(const Triangle &other) const noexcept
{
  return samePoint(first_, other.first_) && samePoint(second_, other.second_) && samePoint(third_, other.third_);
}

bool antonov::Triangle::operator!=(const Triangle &other) const noexcept
{
  return !(*this == other);
}

double antonov::Triangle::getArea() const noexcept
{
  return areaOf(first_, second_, third_);
}

antonov::rectangle_t antonov::Triangle::getFrameRect() const noexcept
{
  const double left = std::min(first_.x, std::min(second_.x, third_.x));
  const double right = std::max(first_.x, std::max(second_.x, third_.x));
  const double bottom = std::min(first_.y, std::min(second_.y, third_.y));
  const double top = std::max(first_.y, std::max(second_.y, third_.y));
  return {right - left, top - bottom, {(left + right) * half, (bottom + top) * half}};
}

void antonov::Triangle::move(const point_t center) noexcept
{
  const point_t current = getCenter();
  move(center.x - current.x, center.y - current.y);
}

void antonov::Triangle::move(const double dx, const double dy) noexcept
{
  first_ = shiftPoint(first_, dx, dy);
  second_ = shiftPoint(second_, dx, dy);
  third_ = shiftPoint(third_, dx, dy);
  Shape::move(dx, dy);
}

void antonov::Triangle::scale(const double factor)
{
  checkScale(factor);
  const point_t center = getCenter();
  first_ = scalePoint(first_, center, factor);
  second_ = scalePoint(second_, center, factor);
  third_ = scalePoint(third_, center, factor);
}

antonov::Shape *antonov::Triangle::clone() const
{
  return new Triangle(*this);
}
