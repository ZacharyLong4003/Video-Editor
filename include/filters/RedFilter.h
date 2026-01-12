#ifndef REDFILTER_H_
#define REDFILTER_H_

#include "filters/SimpleFilter.h"

namespace csci3081 {

class RedFilter : public SimpleFilter {
protected:
  std::string GetGPUCode() const { 
    std::string code = "trackColor = vec4(trackColor.r, 0, 0, trackColor.a);\n";
    return code;
  }

  virtual Color applyAtPixel(const Color& color) const override {
    return Color(color.red(), 0, 0, color.alpha());
  }
};

} // namespace csci3081

#endif // REDFILTER_H_
