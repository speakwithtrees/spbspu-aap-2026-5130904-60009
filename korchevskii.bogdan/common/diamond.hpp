#ifndef DIAMOND_HPP
#define DIAMOND_HPP

#include "base-types.hpp"
#include "shape.hpp"

namespace korchevskii
{
  class Diamond: public Shape
  {
  public:
    Diamond(point_t pos, double horizontal_diagonal, double vertical_diagonal);
    Shape* clone() const override;
    double getArea() const noexcept override;
    rectangle_t getFrameRect() const noexcept override;
    void move(point_t pos) noexcept override;
    void move(double dx, double dy) noexcept override;
    void scale(double coefficient) override;

  private:
    point_t pos_;
    double horizontal_diagonal_;
    double vertical_diagonal_;
  };
}

#endif
