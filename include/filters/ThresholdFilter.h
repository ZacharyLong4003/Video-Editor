#ifndef THRESHOLDFILTER_H_
#define THRESHOLDFILTER_H_

#include "filters/SimpleFilter.h"
#include <iostream>

namespace csci3081 {

class ThresholdFilter : public SimpleFilter {
public:
  ThresholdFilter(int threshold = 128) : thresholdValue(threshold) {}

  int getThreshold() const { return thresholdValue; }
  void setThreshold(int threshold) { thresholdValue = threshold; }

  std::string GetGPUCode() const { 
    float val = 1.0 * thresholdValue / 255.0;
    
    std::string code = 
    "if (trackColor.r < " + std::to_string(val) + ") {\n"
    "   trackColor = vec4(0, 0, 0, 0);\n"
    "}\n";

    return code;
  }

protected:
  virtual Color applyAtPixel(const Color& color) const override {
    int luminance = color.getLuminance();
    if (luminance < thresholdValue) {
      return Color(0, 0, 0, 0);
    } else {
      return color;
    }
  }

private:
  int thresholdValue;
};

} // namespace csci3081

#endif // THRESHOLDFILTER_H_
