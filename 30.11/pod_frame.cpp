#include "pod_frame.hpp"
#include <algorithm>
#include <limits>
#include <ostream>
#include <stdexcept>

nosov::frame_t nosov::frame(const p_t* pts, std::size_t sz)
{
  if (sz == 0) {
    throw std::invalid_argument("Empty frame");
  }
  int minx = pts[0].x, maxx = minx;
  int miny = pts[0].y, maxy = miny;
  for (std::size_t i = 1; i < sz; ++i) {
    minx = std::min(minx, pts[i].x);
    maxx = std::max(maxx, pts[i].x);
    miny = std::min(miny, pts[i].y);
    maxy = std::max(maxy, pts[i].y);
  }
  return {{minx, miny}, {maxx, maxy}};
}

std::size_t nosov::cols(frame_t fr)
{
  return static_cast<long long>(fr.bb.x) - fr.aa.x + 1;
}

std::size_t nosov::rows(frame_t fr)
{
  return static_cast<long long>(fr.bb.y) - fr.aa.y + 1;
}

char* nosov::canvas(frame_t fr)
{
  if (cols(fr) > std::numeric_limits<std::size_t>::max() / rows(fr)) {
    throw std::overflow_error("Canvas too large");
  }
  return new char[cols(fr) * rows(fr)];
}

void nosov::out(std::ostream& os, frame_t fr, const char* chs)
{
  const std::size_t c = cols(fr);
  for (std::size_t i = 0; i < rows(fr); ++i) {
    for (std::size_t j = 0; j < c; ++j) {
      os << chs[i * c + j];
    }
    os << '\n';
  }
}

void nosov::draw(frame_t fr, char* cnv, const p_t* pts, std::size_t size)
{
  const std::size_t c = cols(fr);
  std::fill_n(cnv, rows(fr) * c, '.');
  for (std::size_t i = 0; i < size; ++i) {
    const std::size_t dx = static_cast<long long>(pts[i].x) - fr.aa.x;
    const std::size_t dy = static_cast<long long>(fr.bb.y) - pts[i].y;
    char& cell = cnv[dy * c + dx];
    cell = cell == '.' ? pts[i].glyph : '@';
  }
}
