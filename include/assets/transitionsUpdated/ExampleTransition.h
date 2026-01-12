#ifndef EXAMPLE_TRANSITION_H
#define EXAMPLE_TRANSITION_H

#include "Transition.h"

namespace csci3081 {

// Actual transition effect
class ExampleEffect : public TransitionEffect {
 public:
  void Apply(const Image &imageA, const Image &imageB, double progress,
             Image &output) const override {
    for (int y = 0; y < output.getHeight(); y++) {
      for (int x = 0; x < output.getWidth(); x++) {
        Color colorA = imageA.getPixel(x, y);
        Color colorB = imageB.getPixel(x, y);

        int r = colorA.red();
        int g = colorA.green();
        int b = colorA.blue();
        int a = colorA.alpha();
        if (progress > .5) {
          r = colorB.red();
          g = colorB.green();
          b = colorB.blue();
          a = colorB.alpha();
        }

        output.setPixel(x, y, Color(r, g, b, a));
      }
    }
  }

  std::string getName() const override { return "Fade"; }
};

// This is the Iasset portion of the code so most of this will be left alone
// making other transitions
class ExampleTransition : public Transition {
 public:
  ExampleTransition()
      : Transition("Example Transition", 1.0), effect(new ExampleEffect()) {}

  ~ExampleTransition() { delete effect; }

  TransitionEffect *getEffect() const override { return effect; }

 private:
  ExampleEffect *effect;
};

}  // namespace csci3081

#endif
