#include <cstddef>
#include <exception>
#include <iostream>

#include <base-types.hpp>
#include <demo.hpp>
#include <diamond.hpp>
#include <rectangle.hpp>
#include <regular.hpp>
#include <shape.hpp>

#include "composite-shape.hpp"

int main()
{
  try
  {
    constexpr korchevskii::rectangle_t rectangle{6.0, 4.0, {-2.0, 1.0}};
    constexpr korchevskii::point_t diamond_center{3.0, -1.0};
    constexpr double horizontal_diagonal = 4.0;
    constexpr double vertical_diagonal = 6.0;
    constexpr korchevskii::point_t pentagon_center{1.0, 4.0};
    constexpr double vertices = 5.0;
    constexpr double radius = 2.0;

    const char* const names[]{"Rectangle", "Regular", "Diamond"};
    korchevskii::CompositeShape shapes;
    shapes.reserve(sizeof(names) / sizeof(names[0]));
    shapes.append(korchevskii::Diamond(diamond_center, horizontal_diagonal, vertical_diagonal));
    shapes.preappend(korchevskii::Rectangle(rectangle.pos, rectangle.width, rectangle.height));
    shapes.add(1, korchevskii::Regular(pentagon_center, vertices, radius, 0.0));

    const auto get_shape = [&shapes](std::size_t index) -> korchevskii::Shape&
    {
      return shapes.get(index);
    };
    return korchevskii::runDemo(get_shape, names, shapes.size());
  }
  catch (const std::exception& error)
  {
    std::cerr << error.what() << '\n';
    return 1;
  }
}
