#ifndef RECTANGLE_HPP
#define RECTANGLE_HPP

#include "base-types.hpp"
#include "shape.hpp"

namespace korchevskii
{
  class Rectangle: public Shape
  {
  public:
    Rectangle(point_t pos, double width, double height);
    Shape* clone() const override;
    double getArea() const noexcept override;
    rectangle_t getFrameRect() const noexcept override;
    void move(point_t pos) noexcept override;
    void move(double dx, double dy) noexcept override;
    void scale(double coefficient) override;

  private:
    point_t pos_;
    double width_;
    double height_;
  };
}

#endif
