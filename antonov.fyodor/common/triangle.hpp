#ifndef TRIANGLE_HPP
#define TRIANGLE_HPP

#include "shape.hpp"

namespace antonov
{

  class Triangle: public Shape
  {
  public:
    Triangle(point_t first, point_t second, point_t third);

    bool operator==(const Triangle &other) const noexcept;
    bool operator!=(const Triangle &other) const noexcept;

    double getArea() const noexcept override;
    rectangle_t getFrameRect() const noexcept override;
    void scale(double factor) override;
    Shape *clone() const override;
    void move(point_t center) noexcept override;
    void move(double dx, double dy) noexcept override;

  private:
    point_t first_;
    point_t second_;
    point_t third_;
  };

}

#endif
