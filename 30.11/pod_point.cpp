#include "pod_point.hpp"

bool nosov::operator==(p_t a, p_t b)
{
  return a.x == b.x && a.y == b.y;
}

bool nosov::operator!=(p_t a, p_t b)
{
  return !(a == b);
}
