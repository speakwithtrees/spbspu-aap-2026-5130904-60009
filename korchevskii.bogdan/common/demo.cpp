#include "demo.hpp"

#include <cctype>
#include <cmath>
#include <cstddef>
#include <iomanip>
#include <iostream>
#include <stdexcept>

#include "base-types.hpp"
#include "shape.hpp"

namespace korchevskii
{
  constexpr int success = 0;
  constexpr int input_error = 1;
  constexpr int output_error = 2;

  constexpr int precision = 10;

  static void printFrame(const rectangle_t& frame);
  static rectangle_t getCombinedFrame(const ShapeGetter& get_shape, std::size_t count);
  static void printShapes(
      const ShapeGetter& get_shape, const char* const* names, std::size_t count, rectangle_t bounds);
  static point_t scalePoint(point_t point, point_t pivot, double coefficient);
  static void scaleShapes(const ShapeGetter& get_shape, std::size_t count, point_t pivot, double coefficient);
}

void korchevskii::printFrame(const rectangle_t& frame)
{
  std::cout << frame.width << ' ' << frame.height << ' ' << frame.pos.x << ' ' << frame.pos.y << '\n';
}

korchevskii::rectangle_t korchevskii::getCombinedFrame(const ShapeGetter& get_shape, std::size_t count)
{
  constexpr double half = 0.5;
  const point_t reference = get_shape(0).getFrameRect().pos;
  double left = 0.0;
  double right = 0.0;
  double bottom = 0.0;
  double top = 0.0;

  for (std::size_t i = 0; i < count; ++i)
  {
    const rectangle_t frame = get_shape(i).getFrameRect();
    const double x = frame.pos.x - reference.x;
    const double y = frame.pos.y - reference.y;
    const double half_width = frame.width * half;
    const double half_height = frame.height * half;

    left = std::fmin(left, x - half_width);
    right = std::fmax(right, x + half_width);
    bottom = std::fmin(bottom, y - half_height);
    top = std::fmax(top, y + half_height);
  }

  const double width = right - left;
  const double height = top - bottom;
  const point_t center{reference.x + (left * half + right * half), reference.y + (bottom * half + top * half)};
  return {width, height, center};
}

void korchevskii::printShapes(
    const ShapeGetter& get_shape, const char* const* names, std::size_t count, rectangle_t bounds)
{
  if (!std::isfinite(bounds.width) || !std::isfinite(bounds.height) || !std::isfinite(bounds.pos.x)
      || !std::isfinite(bounds.pos.y))
  {
    throw std::overflow_error("Combined frame is outside the double range");
  }
  double total_area = 0.0;
  for (std::size_t i = 0; i < count; ++i)
  {
    const Shape& shape = get_shape(i);
    const double area = shape.getArea();
    const rectangle_t frame = shape.getFrameRect();
    if (area == 0.0)
    {
      throw std::underflow_error("Shape area is too small to represent");
    }
    total_area += area;
    if (!std::isfinite(total_area) || !std::isfinite(frame.width) || !std::isfinite(frame.height)
        || !std::isfinite(frame.pos.x) || !std::isfinite(frame.pos.y))
    {
      throw std::overflow_error("Shape geometry is outside the double range");
    }
    std::cout << names[i] << ": area = " << area << ", frame = ";
    printFrame(frame);
  }
  std::cout << "Total area = " << total_area << '\n';
  std::cout << "Combined frame = ";
  printFrame(bounds);
}

korchevskii::point_t korchevskii::scalePoint(point_t point, point_t pivot, double coefficient)
{
  constexpr double half = 0.5;
  constexpr double twice = 2.0;
  if ((coefficient >= half) && (coefficient <= twice))
  {
    return {std::fma(coefficient - 1.0, point.x - pivot.x, point.x),
        std::fma(coefficient - 1.0, point.y - pivot.y, point.y)};
  }
  return {std::fma(coefficient, point.x - pivot.x, pivot.x), std::fma(coefficient, point.y - pivot.y, pivot.y)};
}

void korchevskii::scaleShapes(const ShapeGetter& get_shape, std::size_t count, point_t pivot, double coefficient)
{
  constexpr double identity_scale = 1.0;
  if (coefficient == identity_scale)
  {
    return;
  }

  for (std::size_t i = 0; i < count; ++i)
  {
    Shape& shape = get_shape(i);
    const point_t frame_center = shape.getFrameRect().pos;
    shape.move({0.0, 0.0});

    const point_t frame_offset = shape.getFrameRect().pos;
    const point_t center{frame_center.x - frame_offset.x, frame_center.y - frame_offset.y};
    const point_t scaled_center = scalePoint(center, pivot, coefficient);
    if (!std::isfinite(scaled_center.x) || !std::isfinite(scaled_center.y))
    {
      throw std::overflow_error("Scaled center is outside the double range");
    }
    shape.scale(coefficient);
    shape.move(scaled_center.x, scaled_center.y);
  }
}

int korchevskii::runDemo(const ShapeGetter& get_shape, const char* const* names, std::size_t count)
{
  if (count == 0)
  {
    throw std::invalid_argument("At least one shape is required");
  }
  std::cout << std::setprecision(precision);
  std::cout << "Frame values: width height center_x center_y\n";
  std::cout << "Before scaling\n";
  rectangle_t bounds = getCombinedFrame(get_shape, count);
  printShapes(get_shape, names, count, bounds);

  point_t pivot{};
  double coefficient = 0.0;
  if (!(std::cin >> pivot.x) || !std::isspace(std::cin.peek()) || !(std::cin >> pivot.y)
      || !std::isspace(std::cin.peek()) || !(std::cin >> coefficient) || !std::isfinite(pivot.x)
      || !std::isfinite(pivot.y) || !std::isfinite(coefficient) || (coefficient <= 0.0))
  {
    std::cerr << "Expected finite coordinates and a positive scale coefficient\n";
    return input_error;
  }
  if (!std::cin.eof() && (std::isspace(std::cin.peek()) == 0))
  {
    std::cerr << "Invalid scale coefficient\n";
    return input_error;
  }

  scaleShapes(get_shape, count, pivot, coefficient);
  bounds.pos = scalePoint(bounds.pos, pivot, coefficient);
  bounds.width *= coefficient;
  bounds.height *= coefficient;
  std::cout << "After scaling\n";
  printShapes(get_shape, names, count, bounds);
  if (!std::cout.flush())
  {
    std::cerr << "Output error\n";
    return output_error;
  }
  return success;
}
