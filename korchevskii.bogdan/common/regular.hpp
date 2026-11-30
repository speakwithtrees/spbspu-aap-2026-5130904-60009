#ifndef KORCHEVSKII_REGULAR_HPP
#define KORCHEVSKII_REGULAR_HPP

#include "shape.hpp"

namespace korchevskii
{
  class Regular: public Shape
  {
  public:
    Regular(point_t pos, double vertexCount, double radius, double angle);
    double getArea() const noexcept override;
    rectangle_t getFrameRect() const noexcept override;
    void move(point_t pos) noexcept override;
    void move(double dx, double dy) noexcept override;
    void scale(double coefficient) override;

  private:
    point_t pos_;
    double vertexCount_;
    double radius_;
    double angle_;
    double getExtent(double direction, double angleStep) const noexcept;
  };
}

#endif
