#include "idraw_pt.hpp"

nosov::Pt::Pt(p_t t):
  a{t}
{}

nosov::p_t nosov::Pt::begin() const
{
  return a;
}

nosov::p_t nosov::Pt::next(p_t) const
{
  return a;
}
