#include "idraw.hpp"
#include <cassert>

bool nosov::operator==(p_t lhs, p_t rhs)
{
  return lhs.x == rhs.x && lhs.y == rhs.y;
}

bool nosov::operator!=(p_t lhs, p_t rhs)
{
  return !(lhs == rhs);
}

void nosov::points(const IDraw& shp, p_t** pts, std::size_t& sz)
{
  assert(pts != nullptr);
  const p_t first = shp.begin();
  p_t curr = first;
  std::size_t capacity = 1;
  std::size_t count = 0;
  p_t* res = new p_t[capacity];

  try
  {
    do
    {
      if (count == capacity)
      {
        p_t* tmp = new p_t[capacity * 2];
        for (std::size_t i = 0; i < count; ++i)
        {
          tmp[i] = res[i];
        }
        delete[] res;
        res = tmp;
        capacity *= 2;
      }
      res[count++] = curr;
      curr = shp.next(curr);
    }
    while (curr != first);
  }
  catch (...)
  {
    delete[] res;
    throw;
  }

  *pts = res;
  sz = count;
}
