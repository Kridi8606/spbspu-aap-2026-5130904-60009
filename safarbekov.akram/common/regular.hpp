#ifndef REGULAR_HPP
#define REGULAR_HPP

#include <cstddef>
#include "shape.hpp"

namespace safarbekov
{
  class Regular final: public Shape
  {
  public:
    Regular(const point_t& center, const point_t& vertex, std::size_t n);
    Regular(const point_t& center, double radius, std::size_t n);

    double getArea() const override;
    rectangle_t getFrameRect() const override;
    void move(const point_t& pos) override;
    void move(double dx, double dy) override;
    void scale(double factor) override;
    Shape* clone() const override;

  private:
    point_t center_;
    double radius_;
    double angle_;
    std::size_t n_;

    void checkState() const;
  };
}

#endif
