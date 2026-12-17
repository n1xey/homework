#ifndef RECTANGLE_HPP
#define RECTANGLE_HPP

#include "idraw.hpp"

namespace nosov
{
  class Rectangle: public IDraw
  {
  public:
    Rectangle(p_t topLeft, int width, int height);
    p_t begin() const override;
    p_t next(p_t curr) const override;

  private:
    p_t topLeft_;
    p_t bottomRight_;
  };
}

#endif
