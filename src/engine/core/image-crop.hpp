#pragma once

#include <cmath>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <vector>

namespace relay {
/** A pixel rectangle inside a frame. */
struct CropRect {
  int x = 0;
  int y = 0;
  int width = 0;
  int height = 0;

  bool empty() const { return width <= 0 || height <= 0; }
};

/** Whether the rectangle is non-empty and lies entirely inside a frame of this size. */
inline bool validCrop(const CropRect& rect, int frame_width, int frame_height) {
  return rect.width > 0 && rect.height > 0 && rect.x >= 0 && rect.y >= 0 && rect.x + rect.width <= frame_width &&
         rect.y + rect.height <= frame_height;
}

/**
 * Converts a rectangle in logical points to pixels at a backing scale. The right and bottom edges are rounded
 * once, so a 2x conversion never loses or duplicates a column between adjacent requests.
 */
inline CropRect pointsToPixels(int x, int y, int width, int height, double scale) {
  const int left = int(std::llround(double(x) * scale));
  const int top = int(std::llround(double(y) * scale));
  const int right = int(std::llround(double(x + width) * scale));
  const int bottom = int(std::llround(double(y + height) * scale));
  return {left, top, right - left, bottom - top};
}

/** Copies a BGRA rectangle out of a frame with the given row stride. */
inline std::vector<uint8_t> cropBgra(const uint8_t* pixels, size_t stride, const CropRect& rect) {
  std::vector<uint8_t> out;
  if (!pixels || rect.empty()) return out;
  out.resize(size_t(rect.width) * size_t(rect.height) * 4);
  for (int row = 0; row < rect.height; ++row)
    std::memcpy(out.data() + size_t(row) * size_t(rect.width) * 4,
                pixels + size_t(rect.y + row) * stride + size_t(rect.x) * 4, size_t(rect.width) * 4);
  return out;
}
}  // namespace relay
