#include <cctype>
#include <cmath>
#include <cstddef>
#include <iomanip>
#include <iostream>
#include <stdexcept>

#include "../common/diamond.hpp"
#include "../common/rectangle.hpp"
#include "../common/regular.hpp"

namespace korchevskii
{
  constexpr int success = 0;
  constexpr int inputError = 1;
  constexpr int outputError = 2;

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
  double totalArea = 0.0;

  for (std::size_t i = 0; i < count; ++i)
  {
    const double area = shapes[i]->getArea();
    const rectangle_t frame = shapes[i]->getFrameRect();
    const double x = frame.pos.x - reference.x;
    const double y = frame.pos.y - reference.y;
    const double halfWidth = frame.width * half;
    const double halfHeight = frame.height * half;

    totalArea += area;
    left = std::fmin(left, x - halfWidth);
    right = std::fmax(right, x + halfWidth);
    bottom = std::fmin(bottom, y - halfHeight);
    top = std::fmax(top, y + halfHeight);

    if (!std::isfinite(totalArea) || !std::isfinite(frame.width) || !std::isfinite(frame.height)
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
  std::cout << "Total area = " << totalArea << '\n';
  std::cout << "Combined frame = ";
  printFrame({width, height, center});
}

void korchevskii::scaleShapes(Shape* const* shapes, std::size_t count, point_t pivot, double coefficient)
{
  constexpr double identityScale = 1.0;
  if (coefficient == identityScale)
  {
    return;
  }

  for (std::size_t i = 0; i < count; ++i)
  {
    Shape& shape = *shapes[i];
    const point_t frameCenter = shape.getFrameRect().pos;
    shape.move({0.0, 0.0});

    const point_t frameOffset = shape.getFrameRect().pos;
    const point_t center{frameCenter.x - frameOffset.x, frameCenter.y - frameOffset.y};
    const point_t scaledCenter{
        std::fma(coefficient, center.x - pivot.x, pivot.x),
        std::fma(coefficient, center.y - pivot.y, pivot.y),
    };
    if (!std::isfinite(scaledCenter.x) || !std::isfinite(scaledCenter.y))
    {
      throw std::overflow_error("Scaled center is outside the double range");
    }
    shape.scale(coefficient);
    shape.move(scaledCenter.x, scaledCenter.y);
  }
}

int main()
{
  try
  {
    korchevskii::Rectangle rect1({1.0, -0.3}, 10.0, 20.0);
    korchevskii::Rectangle rect2({2.7, -10.5}, 3.0, 0.5);
    korchevskii::Diamond diamond1({0.0, 0.0}, 8.0, 6.0);
    korchevskii::Diamond diamond2({-4.0, 2.0}, 3.0, 7.0);
    korchevskii::Regular regular1({0.0, 0.0}, 3.0, 2.0, 0.0);
    korchevskii::Regular regular2({4.0, 3.0}, 5.0, 2.5, 0.4);
    korchevskii::Shape* const shapes[]{&rect1, &rect2, &diamond1, &diamond2, &regular1, &regular2};
    constexpr std::size_t shapeCount = sizeof(shapes) / sizeof(shapes[0]);
    const char* const names[shapeCount]{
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
    korchevskii::printShapes(shapes, names, shapeCount);

    korchevskii::point_t pivot{};
    double coefficient = 0.0;
    if (!(std::cin >> pivot.x >> pivot.y >> coefficient) || !std::isfinite(pivot.x) || !std::isfinite(pivot.y)
        || !std::isfinite(coefficient) || (coefficient <= 0.0))
    {
      std::cerr << "Expected finite coordinates and a positive scale coefficient\n";
      return korchevskii::inputError;
    }
    if (!std::cin.eof() && (std::isspace(std::cin.peek()) == 0))
    {
      std::cerr << "Invalid scale coefficient\n";
      return korchevskii::inputError;
    }

    korchevskii::scaleShapes(shapes, shapeCount, pivot, coefficient);
    std::cout << "After scaling\n";
    korchevskii::printShapes(shapes, names, shapeCount);
    if (!std::cout.flush())
    {
      std::cerr << "Output error\n";
      return korchevskii::outputError;
    }
  }
  catch (const std::invalid_argument& error)
  {
    std::cerr << error.what() << '\n';
    return korchevskii::inputError;
  }
  catch (const std::overflow_error& error)
  {
    std::cerr << error.what() << '\n';
    return korchevskii::inputError;
  }
  return korchevskii::success;
}
