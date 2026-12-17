#include "pt.hpp"

nosov::Pt::Pt(p_t point):
  point_(point)
{}

nosov::p_t nosov::Pt::begin() const
{
  return point_;
}

nosov::p_t nosov::Pt::next(p_t) const
{
  return point_;
}
