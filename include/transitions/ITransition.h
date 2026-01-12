#ifndef ITRANSITION_H_
#define ITRANSITION_H_

#include "../Image.h"

namespace csci3081 {

/**
 * @brief Strategy Pattern Interface for Image Transitions
 *
 * ITransition defines the common interface for all image transition strategies.
 * Different transition implementations can be swapped at runtime.
 *
 * Design Pattern: Strategy Pattern
 * - Context: The image processing system (Timeline/Track)
 * - Strategy: ITransition (this interface)
 * - Concrete Strategies: CrossFadeTransition, etc.
 */
class ITransition {
public:
  virtual ~ITransition() {}

  /**
   * @brief Apply the transition between two images
   *
   * Takes two source images and produces a transition frame based on the
   * progress.
   *
   * @param imageA The starting image (progress = 0.0)
   * @param imageB The ending image (progress = 1.0)
   * @param progress The progress of the transition (0.0 to 1.0)
   * @param output The output image (will be modified)
   */
  virtual void Apply(const Image &imageA, const Image &imageB, double progress,
                     Image &output) const = 0;

  /**
   * @brief Get the name of the transition type
   */
  virtual std::string getName() const = 0;
};

} // namespace csci3081

#endif // ITRANSITION_H_
