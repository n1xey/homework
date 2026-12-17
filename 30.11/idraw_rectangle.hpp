#ifndef IDRAW_RECTANGLE_HPP
#define IDRAW_RECTANGLE_HPP

#include "idraw.hpp"

namespace nosov
{
  class Rectangle: public IDraw
  {
  public:
    Rectangle(p_t bottomLeft, int width, int height);
    p_t begin() const override;
    p_t next(p_t curr) const override;

  private:
    p_t bottomLeft_;
    p_t topRight_;
  };
}

#endif
