#ifndef RECTANGLE_HPP
#define RECTANGLE_HPP

#include "shape.hpp"

namespace antonov
{

  class Rectangle: public Shape
  {
  public:
    Rectangle(point_t center, double width, double height);
    Rectangle(point_t corner1, point_t corner2);

    bool operator==(const Rectangle &other) const noexcept;
    bool operator!=(const Rectangle &other) const noexcept;

    double getArea() const noexcept override;
    rectangle_t getFrameRect() const noexcept override;
    void scale(double factor) override;
    Shape *clone() const override;

  private:
    double width_;
    double height_;
  };

}

#endif
