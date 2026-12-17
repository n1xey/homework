#ifndef CANVAS_HPP
#define CANVAS_HPP

#include <iosfwd>
#include "idraw.hpp"

namespace nosov
{
  class Canvas
  {
  public:
    void draw(const IDraw& shape, char glyph);
    void out(std::ostream& stream) const;

  private:
    static const int width = 19;
    static const int height = 11;
    char cells_[height][width] = {};
  };
}

#endif
