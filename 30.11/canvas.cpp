#include "canvas.hpp"
#include <ostream>

void nosov::Canvas::draw(const IDraw& shape, char glyph)
{
  p_t* dots = nullptr;
  std::size_t size = 0;
  points(shape, &dots, size);
  for (std::size_t i = 0; i < size; ++i)
  {
    const int x = dots[i].x;
    const int y = dots[i].y;
    if (x >= 0 && x < width && y >= 0 && y < height)
    {
      char& cell = cells_[y][x];
      cell = cell == '\0' ? glyph : '@';
    }
  }
  delete[] dots;
}

void nosov::Canvas::out(std::ostream& stream) const
{
  for (int y = 0; y < height; ++y)
  {
    for (int x = 0; x < width; ++x)
    {
      if (x != 0)
      {
        stream << ' ';
      }
      stream << (cells_[y][x] == '\0' ? ' ' : cells_[y][x]);
    }
    stream << '\n';
  }
}
