#ifndef CARLTRANSITION_H_
#define CARLTRANSITION_H_

#include "transitions/ITransition.h"
#include <cmath>
#include <stdexcept>

namespace csci3081 {

class CarlTransition : public ITransition {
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

    double angle = progress * M_PI * 2.0;
    double sinAngle = sin(angle);
    double cosAngle = cos(angle);
    
    int centerX = width / 2;
    int centerY = height / 2;
    
    for (int y = 0; y < height; y++) {
      for (int x = 0; x < width; x++) {
        int idx = (y * width + x) * 4;
        
        double dx = x - centerX;
        double dy = y - centerY;
        
        double distance = sqrt(dx*dx + dy*dy);
        double maxDist = sqrt(centerX*centerX + centerY*centerY);
        
        double normalizedDist = distance / maxDist;
        
        double wave = sin(normalizedDist * 10.0 - angle * 3.0) * 0.3;
        double threshold = progress + wave;
        
        int srcX = (static_cast<int>(dx * cosAngle - dy * sinAngle) + centerX + width) % width;
        int srcY = (static_cast<int>(dx * sinAngle + dy * cosAngle) + centerY + height) % height;
        
        if (normalizedDist < threshold) {
          int srcIdx = (srcY * width + srcX) * 4;
          dataOut[idx] = dataB[srcIdx];
          dataOut[idx + 1] = dataB[srcIdx + 1];
          dataOut[idx + 2] = dataB[srcIdx + 2];
          dataOut[idx + 3] = dataB[srcIdx + 3];
        } else {
          int srcIdx = (srcY * width + srcX) * 4;
          dataOut[idx] = dataA[srcIdx];
          dataOut[idx + 1] = dataA[srcIdx + 1];
          dataOut[idx + 2] = dataA[srcIdx + 2];
          dataOut[idx + 3] = dataA[srcIdx + 3];
        }
      }
    }
  }

  std::string getName() const override {
    return "Carl";
  }
};

} // namespace csci3081

#endif // CARLTRANSITION_H_