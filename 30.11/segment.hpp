#ifndef SEGMENT_HPP
#define SEGMENT_HPP

#include "idraw.hpp"

namespace nosov
{
  class Segment: public IDraw
  {
  public:
    Segment(int x1, int x2, int y);
    p_t begin() const override;
    p_t next(p_t curr) const override;

  private:
    p_t a_, b_;
  };
}

#endif
