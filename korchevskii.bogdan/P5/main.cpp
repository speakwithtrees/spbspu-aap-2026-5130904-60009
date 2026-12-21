#include <cstddef>
#include <exception>
#include <iostream>

#include <base-types.hpp>
#include <demo.hpp>
#include <diamond.hpp>
#include <rectangle.hpp>
#include <regular.hpp>
#include <shape.hpp>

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

    const auto get_shape = [&shapes](std::size_t index) -> korchevskii::Shape&
    {
      return *shapes[index];
    };
    return korchevskii::runDemo(get_shape, names, shape_count);
  }
  catch (const std::exception& error)
  {
    std::cerr << error.what() << '\n';
    return 1;
  }
}
