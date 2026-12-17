#include "idraw.hpp"

template< class T >
T* extend(const T* a, std::size_t sz, std::size_t d)
{
  T* r = new T[sz + d];
  try {
    for (std::size_t i = 0; i < sz; ++i) {
      r[i] = a[i];
    }
  } catch (...) {
    delete[] r;
    throw;
  }
  return r;
}

void nosov::clear(IDraw** shps, std::size_t size)
{
  for (std::size_t i = 0; i < size; ++i) {
    delete shps[i];
  }
}

static void points(const nosov::IDraw& shp, nosov::p_t** pts, std::size_t& sz, std::size_t& cap)
{
  using nosov::p_t;
  const p_t start = shp.begin();
  p_t curr = start;
  do {
    if (sz == cap) {
      const std::size_t delta = cap ? cap : 1;
      p_t* tmp = extend(*pts, sz, delta);
      delete[] *pts;
      *pts = tmp;
      cap += delta;
    }
    (*pts)[sz++] = curr;
    curr = shp.next(curr);
  } while (curr != start);
}

void nosov::points(const IDraw* const* shps, std::size_t sz_shps, p_t** pts, std::size_t& sz)
{
  std::size_t cap = 0;
  sz = 0;
  *pts = nullptr;
  for (std::size_t i = 0; i < sz_shps; ++i) {
    ::points(*shps[i], pts, sz, cap);
  }
}
