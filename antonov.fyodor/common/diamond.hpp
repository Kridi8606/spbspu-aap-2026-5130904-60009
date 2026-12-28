#ifndef DIAMOND_HPP
#define DIAMOND_HPP

#include "shape.hpp"

namespace antonov
{

  class Diamond: public Shape
  {
  public:
    Diamond(point_t center, double horizontal_diagonal, double vertical_diagonal);
    explicit Diamond(rectangle_t frame);

    bool operator==(const Diamond &other) const noexcept;
    bool operator!=(const Diamond &other) const noexcept;

    double getArea() const noexcept override;
    rectangle_t getFrameRect() const noexcept override;
    void scale(double factor) override;
    Shape *clone() const override;

  private:
    double horizontal_diagonal_;
    double vertical_diagonal_;
  };

}

#endif
