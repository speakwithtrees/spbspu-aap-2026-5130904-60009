#ifndef KORCHEVSKII_DIAMOND_HPP
#define KORCHEVSKII_DIAMOND_HPP

#include "shape.hpp"

namespace korchevskii
{
  class Diamond: public Shape
  {
  public:
    Diamond(point_t pos, double horizontalDiagonal, double verticalDiagonal);
    double getArea() const noexcept override;
    rectangle_t getFrameRect() const noexcept override;
    void move(point_t pos) noexcept override;
    void move(double dx, double dy) noexcept override;
    void scale(double coefficient) override;

  private:
    point_t pos_;
    double horizontalDiagonal_;
    double verticalDiagonal_;
  };
}

#endif
