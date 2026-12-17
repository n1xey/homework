#include <iostream>
#include <exception>
#include "canvas.hpp"
#include "pt.hpp"
#include "rectangle.hpp"
#include "segment.hpp"
#include "square.hpp"

int main()
{
  using namespace nosov;
  try
  {
    Rectangle rectangle({0, 0}, 15, 7);
    Square square({10, 2}, 9);
    Pt point({5, 3});
    Segment segment(12, 16, 8);

    Canvas canvas;
    canvas.draw(rectangle, '#');
    canvas.draw(square, '*');
    canvas.draw(point, '+');
    canvas.draw(segment, '-');
    canvas.out(std::cout);
  }
  catch (const std::exception& e)
  {
    std::cerr << e.what() << '\n';
    return 1;
  }
}
