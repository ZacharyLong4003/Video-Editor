#ifndef FADE_TRANSITION_H_
#define FADE_TRANSITION_H_

#include "Transition.h"

namespace csci3081 {

// Actual transition effect
class FadeEffect : public TransitionEffect {
 public:
  void Apply(const Image &imageA, const Image &imageB, double progress,
             Image &output) const override {
    for (int y = 0; y < output.getHeight(); y++) {
      for (int x = 0; x < output.getWidth(); x++) {
        Color colorA = imageA.getPixel(x, y);
        Color colorB = imageB.getPixel(x, y);

        int r = colorA.red() * (1 - progress) + colorB.red() * progress;
        int g = colorA.green() * (1 - progress) + colorB.green() * progress;
        int b = colorA.blue() * (1 - progress) + colorB.blue() * progress;
        int a = colorA.alpha() * (1 - progress) + colorB.alpha() * progress;

        output.setPixel(x, y, Color(r, g, b, a));
      }
    }
  }

  std::string getName() const override { return "Fade"; }
};

// This is the Iasset portion of the code so most of this will be left alone
// making other transitions
class FadeTransition : public Transition {
 public:
  FadeTransition()
      : Transition("Fade Transition", 1.0), effect(new FadeEffect()) {}

  ~FadeTransition() { delete effect; }

  TransitionEffect *getEffect() const override { return effect; }

 private:
  FadeEffect *effect;
};

}  // namespace csci3081

#endif
