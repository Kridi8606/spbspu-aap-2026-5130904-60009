#ifndef RECTANGLE_HPP
#define RECTANGLE_HPP

#include "shape.hpp"

namespace safarbekov
{
  class Rectangle final: public Shape
  {
  public:
    Rectangle(const point_t& pos, double width, double height);
    Rectangle(const point_t& bottom_left, const point_t& top_right);

    double getArea() const override;
    rectangle_t getFrameRect() const override;
    void move(const point_t& pos) override;
    void move(double dx, double dy) override;
    void scale(double factor) override;
    Shape* clone() const override;

  private:
    rectangle_t rect_;
  };
}

#endif
