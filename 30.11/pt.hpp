#ifndef PT_HPP
#define PT_HPP

#include "idraw.hpp"

namespace nosov
{
  class Pt: public IDraw
  {
  public:
    explicit Pt(p_t point);
    p_t begin() const override;
    p_t next(p_t curr) const override;

  private:
    p_t point_;
  };
}

#endif
