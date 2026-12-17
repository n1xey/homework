#include "idraw_rectangle.hpp"
#include <climits>
#include <stdexcept>

nosov::Rectangle::Rectangle(kas::p_t bottomLeft, int width, int height):
  bottomLeft_(bottomLeft),
  topRight_(bottomLeft)
{
  if (width <= 0 || height <= 0)
  {
    throw std::invalid_argument("Invalid rectangle size");
  }
  if (bottomLeft.x > INT_MAX - (width - 1) || bottomLeft.y > INT_MAX - (height - 1))
  {
    throw std::overflow_error("Rectangle coordinates overflow");
  }
  topRight_.x += width - 1;
  topRight_.y += height - 1;
}

kas::p_t nosov::Rectangle::begin() const
{
  return bottomLeft_;
}

kas::p_t nosov::Rectangle::next(kas::p_t curr) const
{
  if (curr.y == bottomLeft_.y && curr.x < topRight_.x)
  {
    return {curr.x + 1, curr.y, bottomLeft_.glyph};
  }
  if (curr.x == topRight_.x && curr.y < topRight_.y)
  {
    return {curr.x, curr.y + 1, bottomLeft_.glyph};
  }
  if (bottomLeft_.x == topRight_.x || bottomLeft_.y == topRight_.y)
  {
    return bottomLeft_;
  }
  if (curr.y == topRight_.y && curr.x > bottomLeft_.x)
  {
    return {curr.x - 1, curr.y, bottomLeft_.glyph};
  }
  return {curr.x, curr.y - 1, bottomLeft_.glyph};
}
