#include "assets/TransitionAsset.h"
#include <iostream>

namespace csci3081 {

TransitionAsset::TransitionAsset(ITransition *transition)
    : transition(transition) {
  thumbnail = new Image(100, 100); // Placeholder thumbnail
  placeholder = new Image(1, 1);   // Empty placeholder
}

TransitionAsset::~TransitionAsset() {
  delete thumbnail;
  delete placeholder;
  // Note: we don't own the transition object currently,
  // typically it's managed by Application or a factory
}

const Image &TransitionAsset::getFrame(double time) {
  // Returns empty/placeholder.
  // Actual transition rendering happens in Track::renderFrameAt
  return *placeholder;
}

const Image &TransitionAsset::getThumbnail() { return *thumbnail; }

} // namespace csci3081
