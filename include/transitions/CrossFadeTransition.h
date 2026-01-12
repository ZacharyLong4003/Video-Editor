#ifndef CROSSFADETRANSITION_H_
#define CROSSFADETRANSITION_H_

#include "transitions/ITransition.h"
#include <stdexcept>

namespace csci3081 {

/**
 * @brief CrossFade Transition Strategy
 *
 * Implements a linear cross-fade between two images.
 * Output = ImageA * (1 - progress) + ImageB * progress
 */
class CrossFadeTransition : public ITransition {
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
    
    // Calculate integer progress (0-256 scale for faster math)
    int prog = static_cast<int>(progress * 256);
    int invProg = 256 - prog;

    for (int i = 0; i < totalPixels; i++) {
      int idx = i * 4; // 4 channels (RGBA)
      
      // R
      dataOut[idx] = (dataA[idx] * invProg + dataB[idx] * prog) >> 8;
      // G
      dataOut[idx + 1] = (dataA[idx + 1] * invProg + dataB[idx + 1] * prog) >> 8;
      // B
      dataOut[idx + 2] = (dataA[idx + 2] * invProg + dataB[idx + 2] * prog) >> 8;
      // A
      dataOut[idx + 3] = (dataA[idx + 3] * invProg + dataB[idx + 3] * prog) >> 8;
    }
  }


  std::string getName() const override {
    return "Cross Fade";
  }
};

} // namespace csci3081

#endif // CROSSFADETRANSITION_H_
