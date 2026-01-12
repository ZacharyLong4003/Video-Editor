#ifndef GALLERYTRANSITION_H_
#define GALLERYTRANSITION_H_

#include <stdexcept>

#include "transitions/ITransition.h"

namespace csci3081 {

inline Image scaleImage(const Image &source, int width, int height);
inline Image drawImageOn(const Image &source, const Image &top, int x, int y);

/**
 * @brief Gallery Transition Strategy
 *
 * Transition in three phases
 * 1) Zoom image a out
 * 2) Move image a out left and image b in right
 * 3) Zoom image b in
 */

class GalleryTransition : public ITransition {
 public:
  void Apply(const Image &imageA, const Image &imageB, double progress,
             Image &output) const override {
    int width = output.getWidth();
    int height = output.getHeight();

    // Ensure dimensions match (simplified for this assignment)
    // Ideally we should handle mismatches or resize
    if (imageA.getWidth() != width || imageA.getHeight() != height ||
        imageB.getWidth() != width || imageB.getHeight() != height) {
      throw std::runtime_error("Images must have the same dimensions");
    }

    // Get raw data pointers
    const unsigned char *dataA = imageA.getData();
    const unsigned char *dataB = imageB.getData();
    unsigned char *dataOut = output.getData();

    int totalPixels = width * height;

    // Technically unnecesary becuase background is black but I like the
    // assurance
    Image black(width, height);

    for (int y = 0; y < height; y++) {
      for (int x = 0; x < width; x++) {
        black.setPixel(x, y, Color(0, 0, 0, 0));
      }
    }
    // Phase 1
    if (progress < 0.33) {
      double t = progress / 0.33;
      double scale = 1.0 - 0.5 * t;

      int newW = std::max(1, static_cast<int>(width * scale));
      int newH = std::max(1, static_cast<int>(height * scale));

      Image scaled = scaleImage(imageA, newW, newH);

      int x = (width - newW) / 2;
      int y = (height - newH) / 2;

      output = drawImageOn(black, scaled, x, y);

      return;
    }  // Phase 2
    else if (progress < 0.66) {
      double t = (progress - 0.33) / 0.33;

      // Scale both images to 50%
      int newW = std::max(1, static_cast<int>(width * 0.5));
      int newH = std::max(1, static_cast<int>(height * 0.5));

      Image scaledA = scaleImage(imageA, newW, newH);
      Image scaledB = scaleImage(imageB, newW, newH);

      int yPos = (height - newH) / 2;

      int startX_A = (width - newW) / 2;
      int endX_A = -newW;
      int xPos_A = static_cast<int>(startX_A + (endX_A - startX_A) * t);

      int startX_B = width;
      int endX_B = (width - newW) / 2;
      int xPos_B = static_cast<int>(startX_B + (endX_B - startX_B) * t);

      // Draw A first, then B on top
      output = drawImageOn(black, scaledA, xPos_A, yPos);
      output = drawImageOn(output, scaledB, xPos_B, yPos);

      return;
    }
    // Phase 3
    else {
      double t = (progress - 0.66) / 0.34;
      double scale = 0.5 + 0.5 * t;

      int newW = std::max(1, static_cast<int>(width * scale));
      int newH = std::max(1, static_cast<int>(height * scale));

      Image scaled = scaleImage(imageB, newW, newH);

      int x = (width - newW) / 2;
      int y = (height - newH) / 2;

      output = drawImageOn(black, scaled, x, y);

      return;
    }
  }
  std::string getName() const override { return "Gallery Transition"; }
};

Image scaleImage(const Image &source, int width, int height) {
  if (source.getWidth() == width && source.getHeight() == height) {
    return source;
  }

  Image scaled(width, height);
  for (int y = 0; y < height; y++) {
    for (int x = 0; x < width; x++) {
      int srcX = (x * source.getWidth()) / width;
      int srcY = (y * source.getHeight()) / height;
      srcX = std::min(srcX, source.getWidth() - 1);
      srcY = std::min(srcY, source.getHeight() - 1);
      scaled.setPixel(x, y, source.getPixel(srcX, srcY));
    }
  }
  return scaled;
}

Image drawImageOn(const Image &source, const Image &top, int x, int y) {
  // Start with a copy of the source to draw onto
  Image result(source);

  int srcW = source.getWidth();
  int srcH = source.getHeight();
  int topW = top.getWidth();
  int topH = top.getHeight();

  for (int ty = 0; ty < topH; ty++) {
    int dstY = y + ty;
    if (dstY < 0 || dstY >= srcH) continue;

    for (int tx = 0; tx < topW; tx++) {
      int dstX = x + tx;
      if (dstX < 0 || dstX >= srcW) continue;

      result.setPixel(dstX, dstY, top.getPixel(tx, ty));
    }
  }

  return result;
}

}  // namespace csci3081

#endif  // GALLERYTRANSITION_H_
