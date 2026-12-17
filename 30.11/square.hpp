#ifndef SQUARE_HPP
#define SQUARE_HPP

#include "rectangle.hpp"

namespace nosov
{
  class Square: public Rectangle
  {
  public:
    Square(p_t topLeft, int side);
  };
}

#endif
