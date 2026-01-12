#ifndef SLIDETRANSITION_H_
#define SLIDETRANSITION_H_

#include "transitions/ITransition.h"
#include <cmath>
#include <stdexcept>

namespace csci3081 {

/**
 * @brief Simple Slide Transition Strategy
 *
 * Implements a sliding transition where both images slide together.
 */
class SlideTransition : public ITransition {
public:

  void Apply(const Image &imageA, const Image &imageB, double progress,
             Image &output) const override {
    int width = output.getWidth();
    int height = output.getHeight();
    if (imageA.getWidth() != width || imageA.getHeight() != height ||
        imageB.getWidth() != width || imageB.getHeight() != height) {
    throw std::runtime_error("Images must have the same dimensions");
    }

    const unsigned char *dataA = imageA.getData();
    const unsigned char *dataB = imageB.getData();
    unsigned char *dataOut = output.getData();

    int slideOffset = static_cast<int>(progress * width);

    for (int y = 0; y < height; y++) {
    for (int x = 0; x < width; x++) {
        int idx = (y * width + x) * 4;
        
        if (x < slideOffset) {
        int srcX = x + (width - slideOffset);
        if (srcX >= width) srcX -= width;
        
        int srcIdx = (y * width + srcX) * 4;
        
        dataOut[idx] = dataB[srcIdx];
        dataOut[idx + 1] = dataB[srcIdx + 1];
        dataOut[idx + 2] = dataB[srcIdx + 2];
        dataOut[idx + 3] = dataB[srcIdx + 3];
        } else {
        int srcX = x - slideOffset;
        int srcIdx = (y * width + srcX) * 4;
        
        dataOut[idx] = dataA[srcIdx];
        dataOut[idx + 1] = dataA[srcIdx + 1];
        dataOut[idx + 2] = dataA[srcIdx + 2];
        dataOut[idx + 3] = dataA[srcIdx + 3];
        }
    }
  }
}
  std::string getName() const override {
    return "Slide";
  }

};

} // namespace csci3081

#endif // SLIDETRANSITION_H_