#include "regular.hpp"

#include <cmath>
#include <stdexcept>

namespace
{
  constexpr double pi = 3.14159265358979323846;
  constexpr double fullTurn = pi + pi;
  constexpr double half = 0.5;
}

korchevskii::Regular::Regular(point_t pos, double vertexCount, double radius, double angle):
  pos_(pos),
  vertexCount_(vertexCount),
  radius_(radius),
  angle_(angle)
{
  constexpr double minVertexCount = 3.0;
  if (!std::isfinite(pos_.x) || !std::isfinite(pos_.y) || !std::isfinite(angle_))
  {
    throw std::invalid_argument("Regular center and angle must be finite");
  }
  if (!std::isfinite(vertexCount_) || (vertexCount_ < minVertexCount) || (vertexCount_ != std::trunc(vertexCount_)))
  {
    throw std::invalid_argument("Regular vertex count must be an integer of at least 3");
  }
  if (!std::isfinite(radius_) || (radius_ <= 0.0))
  {
    throw std::invalid_argument("Regular radius must be positive and finite");
  }
  angle_ = std::remainder(angle_, fullTurn);
}

double korchevskii::Regular::getArea() const noexcept
{
  const double angleStep = fullTurn / vertexCount_;
  return (radius_ * half) * (radius_ * (vertexCount_ * std::sin(angleStep)));
}

korchevskii::rectangle_t korchevskii::Regular::getFrameRect() const noexcept
{
  const double angleStep = fullTurn / vertexCount_;
  const double right = getExtent(0.0, angleStep);
  const double left = getExtent(pi, angleStep);
  const double top = getExtent(pi * half, angleStep);
  const double bottom = getExtent(-pi * half, angleStep);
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

double korchevskii::Regular::getExtent(double direction, double angleStep) const noexcept
{
  const double difference = std::remainder(direction - angle_, angleStep);
  return radius_ * std::cos(difference);
}
