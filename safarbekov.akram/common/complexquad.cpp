#include "complexquad.hpp"
#include <algorithm>
#include <cmath>
#include <cstddef>
#include <stdexcept>
#include "validation.hpp"

namespace safarbekov
{
  static double orient(const point_t& p, const point_t& q, const point_t& r)
  {
    return (q.x - p.x) * (r.y - p.y) - (q.y - p.y) * (r.x - p.x);
  }
}

safarbekov::Complexquad::Complexquad(const point_t& a, const point_t& b, const point_t& c, const point_t& d):
  vertices_{a, b, c, d},
  center_{0.0, 0.0}
{
  checkState();
  const double d1 = orient(a, b, c);
  const double d2 = orient(a, b, d);
  const double d3 = orient(c, d, a);
  const double d4 = orient(c, d, b);
  if (!(d1 * d2 < 0.0 && d3 * d4 < 0.0))
  {
    throw std::invalid_argument("sides ab and cd must intersect");
  }
  const double s = d1 / (d1 - d2);
  center_ = {c.x + s * (d.x - c.x), c.y + s * (d.y - c.y)};
  checkState();
}

double safarbekov::Complexquad::getArea() const
{
  const double first = std::abs(orient(center_, vertices_[1], vertices_[2]));
  const double second = std::abs(orient(center_, vertices_[3], vertices_[0]));
  return (first + second) / 2;
}

safarbekov::rectangle_t safarbekov::Complexquad::getFrameRect() const
{
  double min_x = vertices_[0].x;
  double max_x = vertices_[0].x;
  double min_y = vertices_[0].y;
  double max_y = vertices_[0].y;
  for (std::size_t i = 1; i < 4; ++i)
  {
    min_x = std::min(min_x, vertices_[i].x);
    max_x = std::max(max_x, vertices_[i].x);
    min_y = std::min(min_y, vertices_[i].y);
    max_y = std::max(max_y, vertices_[i].y);
  }
  return {max_x - min_x, max_y - min_y, {(min_x + max_x) / 2, (min_y + max_y) / 2}};
}

void safarbekov::Complexquad::move(const point_t& pos)
{
  validation::checkPoint(pos);
  move(pos.x - center_.x, pos.y - center_.y);
}

void safarbekov::Complexquad::move(double dx, double dy)
{
  Complexquad moved(*this);
  for (std::size_t i = 0; i < 4; ++i)
  {
    moved.vertices_[i].x += dx;
    moved.vertices_[i].y += dy;
  }
  moved.center_.x += dx;
  moved.center_.y += dy;
  moved.checkState();
  *this = moved;
}

void safarbekov::Complexquad::scale(double factor)
{
  validation::checkScaleFactor(factor);
  Complexquad scaled(*this);
  for (std::size_t i = 0; i < 4; ++i)
  {
    scaled.vertices_[i].x = center_.x + factor * (vertices_[i].x - center_.x);
    scaled.vertices_[i].y = center_.y + factor * (vertices_[i].y - center_.y);
  }
  scaled.checkState();
  *this = scaled;
}

safarbekov::Shape* safarbekov::Complexquad::clone() const
{
  return new Complexquad(*this);
}

void safarbekov::Complexquad::checkState() const
{
  for (std::size_t i = 0; i < 4; ++i)
  {
    validation::checkPoint(vertices_[i]);
  }
  validation::checkPoint(center_);
  validation::checkFrame(getFrameRect());
}
