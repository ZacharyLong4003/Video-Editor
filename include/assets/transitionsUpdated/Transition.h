#ifndef TRANSITION_H_
#define TRANSITION_H_

#include "assets/Caption.h"
#include "assets/IAsset.h"

namespace csci3081 {

class TransitionEffect {
 public:
  virtual ~TransitionEffect() {}
  virtual void Apply(const Image &imageA, const Image &imageB, double progress,
                     Image &output) const = 0;
  virtual std::string getName() const = 0;
};

class Transition : public IAsset {
 public:
  Transition(const std::string &name, double duration = 1.0)
      : caption(new Caption(name, "assets/fonts/GoogleSansCode-Regular.ttf", 48,
                            Color(255, 255, 255, 255))),
        duration(duration) {}

  virtual ~Transition() { delete caption; }

  double getDuration() const override { return duration; }

  // TODO For right now we let the timeline preview just be the caption to show
  // when its transitioning
  const Image &getFrame(double time = 0.0) override {
    return caption->getFrame(time);
  }

  const Image &getThumbnail() override { return caption->getThumbnail(); }

  bool isVideo() const override { return false; }

  AssetType getAssetType() const override { return AssetType::TRANSITION; }

  virtual TransitionEffect *getEffect() const = 0;

 protected:
  Caption *caption;
  double duration;
};

}  // namespace csci3081

#endif
