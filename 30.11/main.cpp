#include <iostream>
#include <cstddef>
#include "paint.hpp"

int main()
{
  using nosov::IDraw;
  using nosov::p_t;
  using nosov::frame_t;
  constexpr std::size_t SIZE = 2;
  IDraw* shps[SIZE] = {};
  p_t* dots = nullptr;
  char* cnv = nullptr;
  int ret = 0;
  try {
    shps[0] = new nosov::Rectangle({-9, -1, '#'}, 15, 7);
    shps[1] = new nosov::Square({1, -5, '*'}, 9);
    std::size_t sz = 0;
    points(shps, SIZE, &dots, sz);
    const frame_t fr = frame(dots, sz);
    cnv = canvas(fr);
    draw(fr, cnv, dots, sz);
    out(std::cout, fr, cnv);
  } catch (...) {
    ret = 1;
  }
  delete[] dots;
  clear(shps, SIZE);
  delete[] cnv;
  return ret;
}
