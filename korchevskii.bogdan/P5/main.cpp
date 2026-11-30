#include <cctype>
#include <cmath>
#include <cstddef>
#include <iomanip>
#include <iostream>
#include <stdexcept>

#include "../common/base-types.hpp"
#include "../common/diamond.hpp"
#include "../common/rectangle.hpp"
#include "../common/regular.hpp"
#include "../common/shape.hpp"

namespace korchevskii
{
  constexpr int success = 0;
  constexpr int input_error = 1;
  constexpr int output_error = 2;

  constexpr int precision = 10;

  static void printFrame(const rectangle_t& frame);
  static void printShapes(const Shape* const* shapes, const char* const* names, std::size_t count);
  static void scaleShapes(Shape* const* shapes, std::size_t count, point_t pivot, double coefficient);
}

void korchevskii::printFrame(const rectangle_t& frame)
{
  std::cout << frame.width << ' ' << frame.height << ' ' << frame.pos.x << ' ' << frame.pos.y << '\n';
}

void korchevskii::printShapes(const Shape* const* shapes, const char* const* names, std::size_t count)
{
  constexpr double half = 0.5;
  const point_t reference = shapes[0]->getFrameRect().pos;
  double left = 0.0;
  double right = 0.0;
  double bottom = 0.0;
  double top = 0.0;
  double total_area = 0.0;

  for (std::size_t i = 0; i < count; ++i)
  {
    const double area = shapes[i]->getArea();
    const rectangle_t frame = shapes[i]->getFrameRect();
    const double x = frame.pos.x - reference.x;
    const double y = frame.pos.y - reference.y;
    const double half_width = frame.width * half;
    const double half_height = frame.height * half;

    total_area += area;
    left = std::fmin(left, x - half_width);
    right = std::fmax(right, x + half_width);
    bottom = std::fmin(bottom, y - half_height);
    top = std::fmax(top, y + half_height);

    if (!std::isfinite(total_area) || !std::isfinite(frame.width) || !std::isfinite(frame.height)
        || !std::isfinite(frame.pos.x) || !std::isfinite(frame.pos.y))
    {
      throw std::overflow_error("Shape geometry is outside the double range");
    }
    std::cout << names[i] << ": area = " << area << ", frame = ";
    printFrame(frame);
  }

  const double width = right - left;
  const double height = top - bottom;
  const point_t center{reference.x + (left * half + right * half), reference.y + (bottom * half + top * half)};
  if (!std::isfinite(width) || !std::isfinite(height) || !std::isfinite(center.x) || !std::isfinite(center.y))
  {
    throw std::overflow_error("Combined frame is outside the double range");
  }
  std::cout << "Total area = " << total_area << '\n';
  std::cout << "Combined frame = ";
  printFrame({width, height, center});
}

void korchevskii::scaleShapes(Shape* const* shapes, std::size_t count, point_t pivot, double coefficient)
{
  constexpr double identity_scale = 1.0;
  if (coefficient == identity_scale)
  {
    return;
  }

  for (std::size_t i = 0; i < count; ++i)
  {
    Shape& shape = *shapes[i];
    const point_t frame_center = shape.getFrameRect().pos;
    shape.move({0.0, 0.0});

    const point_t frame_offset = shape.getFrameRect().pos;
    const point_t center{frame_center.x - frame_offset.x, frame_center.y - frame_offset.y};
    const point_t scaled_center{
        std::fma(coefficient, center.x - pivot.x, pivot.x),
        std::fma(coefficient, center.y - pivot.y, pivot.y),
    };
    if (!std::isfinite(scaled_center.x) || !std::isfinite(scaled_center.y))
    {
      throw std::overflow_error("Scaled center is outside the double range");
    }
    shape.scale(coefficient);
    shape.move(scaled_center.x, scaled_center.y);
  }
}

int main()
{
  try
  {
    constexpr korchevskii::rectangle_t rect1_data{10.0, 20.0, {1.0, -0.3}};
    constexpr korchevskii::rectangle_t rect2_data{3.0, 0.5, {2.7, -10.5}};
    korchevskii::Rectangle rect1(rect1_data.pos, rect1_data.width, rect1_data.height);
    korchevskii::Rectangle rect2(rect2_data.pos, rect2_data.width, rect2_data.height);

    constexpr double diamond1_width = 8.0;
    constexpr double diamond1_height = 6.0;
    constexpr korchevskii::point_t diamond2_center{-4.0, 2.0};
    constexpr double diamond2_width = 3.0;
    constexpr double diamond2_height = 7.0;
    korchevskii::Diamond diamond1({0.0, 0.0}, diamond1_width, diamond1_height);
    korchevskii::Diamond diamond2(diamond2_center, diamond2_width, diamond2_height);

    constexpr double triangle_vertices = 3.0;
    constexpr double triangle_radius = 2.0;
    constexpr korchevskii::point_t pentagon_center{4.0, 3.0};
    constexpr double pentagon_vertices = 5.0;
    constexpr double pentagon_radius = 2.5;
    constexpr double pentagon_angle = 0.4;
    korchevskii::Regular regular1({0.0, 0.0}, triangle_vertices, triangle_radius, 0.0);
    korchevskii::Regular regular2(pentagon_center, pentagon_vertices, pentagon_radius, pentagon_angle);

    korchevskii::Shape* const shapes[]{&rect1, &rect2, &diamond1, &diamond2, &regular1, &regular2};
    constexpr std::size_t shape_count = sizeof(shapes) / sizeof(shapes[0]);
    const char* const names[shape_count]{
        "Rectangle 1",
        "Rectangle 2",
        "Diamond 1",
        "Diamond 2",
        "Regular 1",
        "Regular 2",
    };

    std::cout << std::setprecision(korchevskii::precision);
    std::cout << "Frame values: width height center_x center_y\n";
    std::cout << "Before scaling\n";
    korchevskii::printShapes(shapes, names, shape_count);

    korchevskii::point_t pivot{};
    double coefficient = 0.0;
    if (!(std::cin >> pivot.x >> pivot.y >> coefficient) || !std::isfinite(pivot.x) || !std::isfinite(pivot.y)
        || !std::isfinite(coefficient) || (coefficient <= 0.0))
    {
      std::cerr << "Expected finite coordinates and a positive scale coefficient\n";
      return korchevskii::input_error;
    }
    if (!std::cin.eof() && (std::isspace(std::cin.peek()) == 0))
    {
      std::cerr << "Invalid scale coefficient\n";
      return korchevskii::input_error;
    }

    korchevskii::scaleShapes(shapes, shape_count, pivot, coefficient);
    std::cout << "After scaling\n";
    korchevskii::printShapes(shapes, names, shape_count);
    if (!std::cout.flush())
    {
      std::cerr << "Output error\n";
      return korchevskii::output_error;
    }
  }
  catch (const std::invalid_argument& error)
  {
    std::cerr << error.what() << '\n';
    return korchevskii::input_error;
  }
  catch (const std::overflow_error& error)
  {
    std::cerr << error.what() << '\n';
    return korchevskii::input_error;
  }
  return korchevskii::success;
}
