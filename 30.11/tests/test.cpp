#include <cassert>
#include <sstream>
#include <stdexcept>
#include "canvas.hpp"
#include "pt.hpp"
#include "rectangle.hpp"
#include "segment.hpp"
#include "square.hpp"

namespace
{
  using namespace nosov;

  void check(const IDraw& shape, const p_t* expected, std::size_t count)
  {
    p_t* dots = nullptr;
    std::size_t size = 0;
    points(shape, &dots, size);
    assert(size == count);
    for (std::size_t i = 0; i < size; ++i)
    {
      assert(dots[i] == expected[i]);
    }
    delete[] dots;
  }
}

int main()
{
  using namespace nosov;
  const p_t dot[] = {{1, 2}};
  check(Pt({1, 2}), dot, 1);
  check(Square({1, 2}, 1), dot, 1);

  const p_t line[] = {{1, 2}, {2, 2}, {3, 2}, {4, 2}};
  const p_t reverse[] = {{4, 2}, {3, 2}, {2, 2}, {1, 2}};
  check(Segment(1, 4, 2), line, 4);
  check(Segment(4, 1, 2), reverse, 4);
  check(Rectangle({1, 2}, 4, 1), line, 4);

  const p_t column[] = {{0, 0}, {0, 1}, {0, 2}};
  check(Rectangle({0, 0}, 1, 3), column, 3);
  const p_t rect[] = {{0, 0}, {1, 0}, {2, 0}, {2, 1}, {1, 1}, {0, 1}};
  check(Rectangle({0, 0}, 3, 2), rect, 6);
  const p_t square[] = {{0, 0}, {1, 0}, {2, 0}, {2, 1}, {2, 2}, {1, 2}, {0, 2}, {0, 1}};
  check(Square({0, 0}, 3), square, 8);

  try
  {
    Square bad({0, 0}, 0);
    assert(false);
  }
  catch (const std::invalid_argument&)
  {}

  Canvas canvas;
  canvas.draw(Rectangle({0, 0}, 3, 2), '#');
  canvas.draw(Square({2, 0}, 2), '*');
  std::ostringstream result;
  canvas.out(result);
  assert(result.str().substr(0, 7) == "# # @ *");
}
