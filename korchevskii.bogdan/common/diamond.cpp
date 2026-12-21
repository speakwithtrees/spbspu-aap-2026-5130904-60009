#include "diamond.hpp"

#include <cmath>
#include <stdexcept>

#include "base-types.hpp"

korchevskii::Diamond::Diamond(point_t pos, double horizontal_diagonal, double vertical_diagonal):
  pos_(pos),
  horizontal_diagonal_(horizontal_diagonal),
  vertical_diagonal_(vertical_diagonal)
{
  if (!std::isfinite(pos_.x) || !std::isfinite(pos_.y))
  {
    throw std::invalid_argument("Diamond center must be finite");
  }
  if (!std::isfinite(horizontal_diagonal_) || !std::isfinite(vertical_diagonal_) || (horizontal_diagonal_ <= 0.0)
      || (vertical_diagonal_ <= 0.0))
  {
    throw std::invalid_argument("Diamond diagonals must be positive and finite");
  }
}

korchevskii::Shape* korchevskii::Diamond::clone() const
{
  return new Diamond(*this);
}

double korchevskii::Diamond::getArea() const noexcept
{
  constexpr double half = 0.5;
  const double longer = std::fmax(horizontal_diagonal_, vertical_diagonal_);
  const double shorter = std::fmin(horizontal_diagonal_, vertical_diagonal_);
  return (longer * half) * shorter;
}

korchevskii::rectangle_t korchevskii::Diamond::getFrameRect() const noexcept
{
  return {horizontal_diagonal_, vertical_diagonal_, pos_};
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
  *this = Diamond(pos_, horizontal_diagonal_ * coefficient, vertical_diagonal_ * coefficient);
}
