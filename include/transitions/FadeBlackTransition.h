#ifndef FADEBLACKTRANSITION_H_
#define FADEBLACKTRANSITION_H_

#include <algorithm>
#include <stdexcept>

#include "transitions/ITransition.h"

namespace csci3081 {

class FadeBlackTransition : public ITransition {
 public:
  void Apply(const Image& imageA, const Image& imageB, double progress,
             Image& output) const override {
    int width = output.getWidth();
    int height = output.getHeight();

    if (imageA.getWidth() != width || imageA.getHeight() != height ||
        imageB.getWidth() != width || imageB.getHeight() != height) {
      throw std::runtime_error("Images must have the same dimensions");
    }

    const unsigned char* dataA = imageA.getData();
    const unsigned char* dataB = imageB.getData();
    unsigned char* dataOut = output.getData();

    int totalPixels = width * height;

    double factorA, factorB;
    if (progress <= 0.5) {
      factorA = 1.0 - (progress * 2.0);
      factorB = 0.0;
    } else {
      factorA = 0.0;
      factorB = (progress - 0.5) * 2.0;
    }

    for (int i = 0; i < totalPixels; i++) {
      int idx = i * 4;

      dataOut[idx + 0] = static_cast<unsigned char>(dataA[idx + 0] * factorA +
                                                    dataB[idx + 0] * factorB);
      dataOut[idx + 1] = static_cast<unsigned char>(dataA[idx + 1] * factorA +
                                                    dataB[idx + 1] * factorB);
      dataOut[idx + 2] = static_cast<unsigned char>(dataA[idx + 2] * factorA +
                                                    dataB[idx + 2] * factorB);
      dataOut[idx + 3] = static_cast<unsigned char>(dataA[idx + 3] * factorA +
                                                    dataB[idx + 3] * factorB);
    }
  }

  std::string getName() const override { return "Fade to Black"; }
};

}  // namespace csci3081

#endif  // FADEBLACKTRANSITION_H_
