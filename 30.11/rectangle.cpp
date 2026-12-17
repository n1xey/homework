#include "rectangle.hpp"
#include <climits>
#include <stdexcept>

nosov::Rectangle::Rectangle(p_t topLeft, int width, int height):
  topLeft_(topLeft),
  bottomRight_(topLeft)
{
  if (width <= 0 || height <= 0)
  {
    throw std::invalid_argument("Invalid rectangle size");
  }
  if (topLeft.x > INT_MAX - (width - 1) || topLeft.y > INT_MAX - (height - 1))
  {
    throw std::overflow_error("Rectangle coordinates overflow");
  }
  bottomRight_.x += width - 1;
  bottomRight_.y += height - 1;
}

nosov::p_t nosov::Rectangle::begin() const
{
  return topLeft_;
}

nosov::p_t nosov::Rectangle::next(p_t curr) const
{
  if (curr.y == topLeft_.y && curr.x < bottomRight_.x)
  {
    return {curr.x + 1, curr.y};
  }
  if (curr.x == bottomRight_.x && curr.y < bottomRight_.y)
  {
    return {curr.x, curr.y + 1};
  }
  if (topLeft_.x == bottomRight_.x || topLeft_.y == bottomRight_.y)
  {
    return topLeft_;
  }
  if (curr.y == bottomRight_.y && curr.x > topLeft_.x)
  {
    return {curr.x - 1, curr.y};
  }
  return {curr.x, curr.y - 1};
}
