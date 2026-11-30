#ifndef KORCHEVSKII_BASE_TYPES_HPP
#define KORCHEVSKII_BASE_TYPES_HPP

namespace korchevskii
{
  struct point_t
  {
    double x;
    double y;
  };

  struct rectangle_t
  {
    double width;
    double height;
    point_t pos;
  };
}

#endif
