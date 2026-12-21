#include "rectangle.hpp"

#include <cmath>
#include <stdexcept>

#include "base-types.hpp"

korchevskii::Rectangle::Rectangle(point_t pos, double width, double height):
  pos_(pos),
  width_(width),
  height_(height)
{
  if (!std::isfinite(pos_.x) || !std::isfinite(pos_.y))
  {
    throw std::invalid_argument("Rectangle center must be finite");
  }
  if (!std::isfinite(width_) || !std::isfinite(height_) || (width_ <= 0.0) || (height_ <= 0.0))
  {
    throw std::invalid_argument("Rectangle dimensions must be positive and finite");
  }
}

korchevskii::Shape* korchevskii::Rectangle::clone() const
{
  return new Rectangle(*this);
}

double korchevskii::Rectangle::getArea() const noexcept
{
  return width_ * height_;
}

korchevskii::rectangle_t korchevskii::Rectangle::getFrameRect() const noexcept
{
  return {width_, height_, pos_};
}

void korchevskii::Rectangle::move(point_t pos) noexcept
{
  pos_ = pos;
}

void korchevskii::Rectangle::move(double dx, double dy) noexcept
{
  move({pos_.x + dx, pos_.y + dy});
}

void korchevskii::Rectangle::scale(double coefficient)
{
  *this = Rectangle(pos_, width_ * coefficient, height_ * coefficient);
}
