#include "regular.hpp"
#include <algorithm>
#include <cmath>
#include "validation.hpp"

namespace safarbekov
{
  const double pi = std::acos(-1.0);
}

safarbekov::Regular::Regular(const point_t& center, const point_t& vertex, std::size_t n):
  center_(center),
  radius_(std::hypot(vertex.x - center.x, vertex.y - center.y)),
  angle_(std::atan2(vertex.y - center.y, vertex.x - center.x)),
  n_(n)
{
  validation::checkPoint(vertex);
  checkState();
}

safarbekov::Regular::Regular(const point_t& center, double radius, std::size_t n):
  center_(center),
  radius_(radius),
  angle_(pi / 2),
  n_(n)
{
  checkState();
}

double safarbekov::Regular::getArea() const
{
  const double n = static_cast< double >(n_);
  return n * std::sin(2 * pi / n) * radius_ * radius_ / 2;
}

safarbekov::rectangle_t safarbekov::Regular::getFrameRect() const
{
  const double step = 2 * pi / static_cast< double >(n_);
  double min_x = center_.x + radius_ * std::cos(angle_);
  double max_x = min_x;
  double min_y = center_.y + radius_ * std::sin(angle_);
  double max_y = min_y;
  for (std::size_t i = 1; i < n_; ++i)
  {
    const double angle = angle_ + step * static_cast< double >(i);
    const double x = center_.x + radius_ * std::cos(angle);
    const double y = center_.y + radius_ * std::sin(angle);
    min_x = std::min(min_x, x);
    max_x = std::max(max_x, x);
    min_y = std::min(min_y, y);
    max_y = std::max(max_y, y);
  }
  return {max_x - min_x, max_y - min_y, {(min_x + max_x) / 2, (min_y + max_y) / 2}};
}

void safarbekov::Regular::move(const point_t& pos)
{
  validation::checkPoint(pos);
  Regular moved(*this);
  moved.center_ = pos;
  moved.checkState();
  *this = moved;
}

void safarbekov::Regular::move(double dx, double dy)
{
  move(point_t{center_.x + dx, center_.y + dy});
}

void safarbekov::Regular::scale(double factor)
{
  validation::checkScaleFactor(factor);
  Regular scaled(*this);
  scaled.radius_ = radius_ * factor;
  scaled.checkState();
  *this = scaled;
}

safarbekov::Shape* safarbekov::Regular::clone() const
{
  return new Regular(*this);
}

void safarbekov::Regular::checkState() const
{
  validation::checkVertexCount(n_);
  validation::checkPoint(center_);
  validation::checkPositive(radius_, "radius must be finite and positive");
  validation::checkFrame(getFrameRect());
}
