#ifndef SPINTRANSITION_H_
#define SPINTRANSITION_H_

#include "transitions/ITransition.h"
#include <cmath>
#include <stdexcept>

namespace csci3081 {

/**
 * @brief Spin Transition Strategy
 *
 * Implements a 360-degree rotation transition.
 * The image rotates around its center while cross-fading.
 */
class SpinTransition : public ITransition {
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

    // Get raw data pointers
    const unsigned char *dataA = imageA.getData();
    const unsigned char *dataB = imageB.getData();
    unsigned char *dataOut = output.getData();

    double angle = progress * 2.0 * M_PI; // 0 to 360 degrees
    double cosA = std::cos(angle);
    double sinA = std::sin(angle);
    
    double centerX = width / 2.0;
    double centerY = height / 2.0;

    for (int y = 0; y < height; y++) {
      for (int x = 0; x < width; x++) {
        // Translate to center
        double cx = x - centerX;
        double cy = y - centerY;

        // Rotate (inverse rotation to find source pixel)
        // x_src = x_dest * cos(-a) - y_dest * sin(-a) = x*c + y*s
        // y_src = x_dest * sin(-a) + y_dest * cos(-a) = -x*s + y*c
                
        double srcX = cx * cosA + cy * sinA + centerX;
        double srcY = -cx * sinA + cy * cosA + centerY;

        int srcXi = static_cast<int>(srcX);
        int srcYi = static_cast<int>(srcY);

        // Check bounds
        bool inBounds = (srcXi >= 0 && srcXi < width && srcYi >= 0 && srcYi < height);

        int idx = (y * width + x) * 4;

        if (inBounds) {
          int srcIdx = (srcYi * width + srcXi) * 4;
          
          // Cross-fade blend
          // Both images spin together
          
          double blend = progress;
          
          dataOut[idx] = static_cast<unsigned char>(
              dataA[srcIdx] * (1.0 - blend) + dataB[srcIdx] * blend);
          dataOut[idx + 1] = static_cast<unsigned char>(
              dataA[srcIdx + 1] * (1.0 - blend) + dataB[srcIdx + 1] * blend);
          dataOut[idx + 2] = static_cast<unsigned char>(
              dataA[srcIdx + 2] * (1.0 - blend) + dataB[srcIdx + 2] * blend);
          dataOut[idx + 3] = static_cast<unsigned char>(
              dataA[srcIdx + 3] * (1.0 - blend) + dataB[srcIdx + 3] * blend);
          
        } else {
           // Out of bounds - black
           dataOut[idx] = 0;
           dataOut[idx + 1] = 0;
           dataOut[idx + 2] = 0;
           dataOut[idx + 3] = 255;
        }
      }
    }
  }

  std::string getName() const override {
    return "Spin";
  }
};

} // namespace csci3081

#endif // SPINTRANSITION_H_
