#ifndef REGULAR_HPP
#define REGULAR_HPP

#include "base-types.hpp"
#include "shape.hpp"

namespace korchevskii
{
  class Regular: public Shape
  {
  public:
    Regular(point_t pos, double vertex_count, double radius, double angle);
    Shape* clone() const override;
    double getArea() const noexcept override;
    rectangle_t getFrameRect() const noexcept override;
    void move(point_t pos) noexcept override;
    void move(double dx, double dy) noexcept override;
    void scale(double coefficient) override;

  private:
    point_t pos_;
    double vertex_count_;
    double radius_;
    double angle_;
    double getExtent(double direction, double angle_step) const noexcept;
  };
}

#endif
