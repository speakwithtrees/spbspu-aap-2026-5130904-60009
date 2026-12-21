#include "regular.hpp"

#include <cmath>
#include <stdexcept>

#include "base-types.hpp"

namespace
{
  constexpr double pi = 3.14159265358979323846;
  constexpr double full_turn = pi + pi;
  constexpr double half = 0.5;
}

korchevskii::Regular::Regular(point_t pos, double vertex_count, double radius, double angle):
  pos_(pos),
  vertex_count_(vertex_count),
  radius_(radius),
  angle_(angle)
{
  constexpr double min_vertex_count = 3.0;
  if (!std::isfinite(pos_.x) || !std::isfinite(pos_.y) || !std::isfinite(angle_))
  {
    throw std::invalid_argument("Regular center and angle must be finite");
  }
  if (!std::isfinite(vertex_count_) || (vertex_count_ < min_vertex_count)
      || (vertex_count_ != std::trunc(vertex_count_)))
  {
    throw std::invalid_argument("Regular vertex count must be an integer of at least 3");
  }
  if (!std::isfinite(radius_) || (radius_ <= 0.0))
  {
    throw std::invalid_argument("Regular radius must be positive and finite");
  }
  angle_ = std::remainder(angle_, full_turn);
}

korchevskii::Shape* korchevskii::Regular::clone() const
{
  return new Regular(*this);
}

double korchevskii::Regular::getArea() const noexcept
{
  const double angle_step = full_turn / vertex_count_;
  return (radius_ * half) * (radius_ * (vertex_count_ * std::sin(angle_step)));
}

korchevskii::rectangle_t korchevskii::Regular::getFrameRect() const noexcept
{
  const double angle_step = full_turn / vertex_count_;
  const double right = getExtent(0.0, angle_step);
  const double left = getExtent(pi, angle_step);
  const double top = getExtent(pi * half, angle_step);
  const double bottom = getExtent(-pi * half, angle_step);
  const point_t center{pos_.x + (right - left) * half, pos_.y + (top - bottom) * half};

  return {right + left, top + bottom, center};
}

void korchevskii::Regular::move(point_t pos) noexcept
{
  pos_ = pos;
}

void korchevskii::Regular::move(double dx, double dy) noexcept
{
  move({pos_.x + dx, pos_.y + dy});
}

void korchevskii::Regular::scale(double coefficient)
{
  const double radius = radius_ * coefficient;
  if (!std::isfinite(radius) || (radius <= 0.0))
  {
    throw std::invalid_argument("Scaled Regular radius must be positive and finite");
  }
  radius_ = radius;
}

double korchevskii::Regular::getExtent(double direction, double angle_step) const noexcept
{
  const double difference = std::remainder(direction - angle_, angle_step);
  return radius_ * std::cos(difference);
}
