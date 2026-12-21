#ifndef DEMO_HPP
#define DEMO_HPP

#include <cstddef>
#include <functional>

#include "shape.hpp"

namespace korchevskii
{
  using ShapeGetter = std::function< Shape&(std::size_t) >;

  int runDemo(const ShapeGetter& get_shape, const char* const* names, std::size_t count);
}

#endif
