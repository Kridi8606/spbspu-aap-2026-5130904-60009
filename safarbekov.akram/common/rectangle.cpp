#include "rectangle.hpp"
#include "validation.hpp"

safarbekov::Rectangle::Rectangle(const point_t& pos, double width, double height):
  rect_{width, height, pos}
{
  validation::checkFrame(rect_);
}

safarbekov::Rectangle::Rectangle(const point_t& bottom_left, const point_t& top_right):
  Rectangle({(bottom_left.x + top_right.x) / 2, (bottom_left.y + top_right.y) / 2}, top_right.x - bottom_left.x,
      top_right.y - bottom_left.y)
{}

double safarbekov::Rectangle::getArea() const
{
  return rect_.width * rect_.height;
}

safarbekov::rectangle_t safarbekov::Rectangle::getFrameRect() const
{
  return rect_;
}

void safarbekov::Rectangle::move(const point_t& pos)
{
  validation::checkPoint(pos);
  const rectangle_t moved = {rect_.width, rect_.height, pos};
  validation::checkFrame(moved);
  rect_ = moved;
}

void safarbekov::Rectangle::move(double dx, double dy)
{
  move(point_t{rect_.pos.x + dx, rect_.pos.y + dy});
}

void safarbekov::Rectangle::scale(double factor)
{
  validation::checkScaleFactor(factor);
  const rectangle_t scaled = {rect_.width * factor, rect_.height * factor, rect_.pos};
  validation::checkFrame(scaled);
  rect_ = scaled;
}

safarbekov::Shape* safarbekov::Rectangle::clone() const
{
  return new Rectangle(*this);
}
