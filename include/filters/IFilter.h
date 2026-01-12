#ifndef IFILTER_H_
#define IFILTER_H_

#include "Image.h"

namespace csci3081 {

/**
 * @brief Strategy Pattern Interface for Image Filters
 *
 * IFilter defines the common interface for all image filtering strategies.
 * Different filter implementations can be swapped at runtime while maintaining
 * a consistent interface.
 *
 * Design Pattern: Strategy Pattern
 * - Context: The image processing system
 * - Strategy: IFilter (this interface)
 * - Concrete Strategies: RedFilter, GreyscaleFilter, ThresholdFilter, MeanBlurFilter
 */
class IFilter {
public:
    virtual ~IFilter() {}

    virtual std::string GetGPUCode() const { return ""; }

    /**
     * @brief Apply the filter to an image
     *
     * Takes an original image and produces a filtered result.
     * The filtered image is passed by reference and will be modified.
     *
     * @param original The input image (not modified)
     * @param filtered The output image (will be modified)
     */
    virtual void Apply(const Image& original, Image& filtered) const = 0;
};

class NoFilter : public IFilter {
public:
    static NoFilter& instance() {
        static NoFilter none;
        return none;
    }
    void Apply(const Image& original, Image& filtered) const {}
};

class GpuOnlyFilter : public IFilter {
public:
    GpuOnlyFilter(const std::string& code) : code(code) {}
    std::string GetGPUCode() const { return code; }
    void Apply(const Image& original, Image& filtered) const {}

private:
    std::string code;
};

} // namespace csci3081

#endif // IFILTER_H_
