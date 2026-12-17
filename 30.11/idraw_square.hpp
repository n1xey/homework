#ifndef IDRAW_SQUARE_HPP
#define IDRAW_SQUARE_HPP

#include "idraw_rectangle.hpp"

namespace nosov
{
  class Square: public Rectangle
  {
  public:
    Square(kas::p_t bottomLeft, int side);
  };
}

#endif
