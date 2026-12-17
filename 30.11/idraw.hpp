#ifndef IDRAW_HPP
#define IDRAW_HPP

#include <cstddef>

namespace nosov
{
  struct p_t
  {
    int x, y;
  };

  bool operator==(p_t lhs, p_t rhs);
  bool operator!=(p_t lhs, p_t rhs);

  struct IDraw
  {
    virtual p_t begin() const = 0;
    virtual p_t next(p_t curr) const = 0;
    virtual ~IDraw() = default;
  };

  void points(const IDraw& shp, p_t** pts, std::size_t& sz);
}

#endif
