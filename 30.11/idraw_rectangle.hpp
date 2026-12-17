#ifndef IDRAW_RECTANGLE_HPP
#define IDRAW_RECTANGLE_HPP

#include "idraw.hpp"

namespace nosov
{
  class Rectangle: public kas::IDraw
  {
  public:
    Rectangle(kas::p_t bottomLeft, int width, int height);
    kas::p_t begin() const override;
    kas::p_t next(kas::p_t curr) const override;

  private:
    kas::p_t bottomLeft_;
    kas::p_t topRight_;
  };
}

#endif
