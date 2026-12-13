#ifndef SHAPE_HPP
#define SHAPE_HPP

#include "base-types.hpp"

namespace antonov
{

  class Shape
  {
  public:
    virtual ~Shape() noexcept;

    virtual double getArea() const noexcept = 0;
    virtual rectangle_t getFrameRect() const noexcept = 0;
    virtual void move(point_t center) noexcept;
    virtual void move(double dx, double dy) noexcept;
    virtual void scale(double factor) = 0;
    virtual Shape *clone() const = 0;

    point_t getCenter() const noexcept;

  protected:
    explicit Shape(point_t center) noexcept;

    static void checkScale(double factor);

  private:
    point_t center_;
  };

}

#endif
