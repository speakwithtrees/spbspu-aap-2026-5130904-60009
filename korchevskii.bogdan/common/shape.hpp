#ifndef SHAPE_HPP
#define SHAPE_HPP

#include "base-types.hpp"

namespace korchevskii
{
  class Shape
  {
  public:
    virtual ~Shape() = default;
    virtual Shape* clone() const = 0;
    virtual double getArea() const noexcept = 0;
    virtual rectangle_t getFrameRect() const noexcept = 0;
    virtual void move(point_t pos) noexcept = 0;
    virtual void move(double dx, double dy) noexcept = 0;
    virtual void scale(double coefficient) = 0;
  };
}

#endif
