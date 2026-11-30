#include "diamond.hpp"

#include <cmath>
#include <stdexcept>

korchevskii::Diamond::Diamond(point_t pos, double horizontalDiagonal, double verticalDiagonal):
  pos_(pos),
  horizontalDiagonal_(horizontalDiagonal),
  verticalDiagonal_(verticalDiagonal)
{
  if (!std::isfinite(pos_.x) || !std::isfinite(pos_.y))
  {
    throw std::invalid_argument("Diamond center must be finite");
  }
  if (!std::isfinite(horizontalDiagonal_) || !std::isfinite(verticalDiagonal_) || (horizontalDiagonal_ <= 0.0)
      || (verticalDiagonal_ <= 0.0))
  {
    throw std::invalid_argument("Diamond diagonals must be positive and finite");
  }
}

double korchevskii::Diamond::getArea() const noexcept
{
  constexpr double half = 0.5;
  const double longer = std::fmax(horizontalDiagonal_, verticalDiagonal_);
  const double shorter = std::fmin(horizontalDiagonal_, verticalDiagonal_);
  return (longer * half) * shorter;
}

korchevskii::rectangle_t korchevskii::Diamond::getFrameRect() const noexcept
{
  return {horizontalDiagonal_, verticalDiagonal_, pos_};
}

void korchevskii::Diamond::move(point_t pos) noexcept
{
  pos_ = pos;
}

void korchevskii::Diamond::move(double dx, double dy) noexcept
{
  move({pos_.x + dx, pos_.y + dy});
}

void korchevskii::Diamond::scale(double coefficient)
{
  *this = Diamond(pos_, horizontalDiagonal_ * coefficient, verticalDiagonal_ * coefficient);
}
