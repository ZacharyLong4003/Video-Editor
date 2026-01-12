#ifndef ZOOMTRANSITION_H_
#define ZOOMTRANSITION_H_

#include "transitions/ITransition.h"
#include <stdexcept>

namespace csci3081 {
/**
 * @brief Zoom Transition Strategy
 *
 * Transition by zooming out image A and then zooming in image B
 */
class ZoomTransition : public ITransition {
public:
  void Apply(const Image &imageA, const Image &imageB, double progress,
             Image &output) const override {
    int width = output.getWidth();
    int height = output.getHeight();

    // Ensure dimensions match
    if (imageA.getWidth() != width || imageA.getHeight() != height ||
        imageB.getWidth() != width || imageB.getHeight() != height) {
      throw std::runtime_error("Images must have the same dimensions");
    }

    const unsigned char *dataA = imageA.getData();
    const unsigned char *dataB = imageB.getData();
    unsigned char *dataOut = output.getData();

    double centerX = width / 2.0;
    double centerY = height / 2.0;

    // Scale factors
    double scaleA = 1.0 - 0.5 * progress;
    double scaleB = 0.5 + 0.5 * progress;

    for (int y = 0; y < height; y++) {
      for (int x = 0; x < width; x++) {
        double cx = x - centerX;
        double cy = y - centerY;

        int idx = (y * width + x) * 4;

        int ax = static_cast<int>(cx / scaleA + centerX);
        int ay = static_cast<int>(cy / scaleA + centerY);
        int bx = static_cast<int>(cx / scaleB + centerX);
        int by = static_cast<int>(cy / scaleB + centerY);

        bool aIn = (ax >= 0 && ax < width && ay >= 0 && ay < height);
        bool bIn = (bx >= 0 && bx < width && by >= 0 && by < height);

        double blend = progress;

        for (int c = 0; c < 4; c++) {
          double valA = aIn ? dataA[(ay * width + ax) * 4 + c] : 0;
          double valB = bIn ? dataB[(by * width + bx) * 4 + c] : 0;

          dataOut[idx + c] =
              static_cast<unsigned char>(valA * (1.0 - blend) + valB * blend);
        }
      }
    }
  }
  std::string getName() const override { return "Zoom"; }
};
} // namespace csci3081
#endif // ZOOMTRANSITION_H_