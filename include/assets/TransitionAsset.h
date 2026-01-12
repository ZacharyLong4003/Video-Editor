#ifndef TRANSITION_ASSET_H_
#define TRANSITION_ASSET_H_

#include "assets/IAsset.h"
#include "transitions/ITransition.h"
#include <string>

namespace csci3081 {

class TransitionAsset : public IAsset {
public:
  TransitionAsset(ITransition *transition);
  virtual ~TransitionAsset();

  double getDuration() const override { return 0.0; } // Duration managed by TimelineEntry
  const Image &getFrame(double time = 0.0) override;
  const Image &getThumbnail() override;
  bool isVideo() const override { return false; }
  AssetType getAssetType() const override { return AssetType::TRANSITION; }

  ITransition *getTransitionType() const { return transition; }

private:
  ITransition *transition;
  Image *thumbnail;
  Image *placeholder; // Empty image for getFrame
};

} // namespace csci3081

#endif // TRANSITION_ASSET_H_
