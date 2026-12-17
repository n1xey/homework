#include "segment.hpp"

nosov::Segment::Segment(int x1, int x2, int y):
  a_{x1, y},
  b_{x2, y}
{}

nosov::p_t nosov::Segment::begin() const
{
  return a_;
}

nosov::p_t nosov::Segment::next(p_t curr) const
{
  if (curr == b_)
  {
    return a_;
  }
  const int step = (a_.x < b_.x) ? 1 : -1;
  return {curr.x + step, curr.y};
}
