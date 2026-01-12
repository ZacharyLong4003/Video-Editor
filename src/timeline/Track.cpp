#include "timeline/Track.h"
#include "assets/TransitionAsset.h"

#include <algorithm>
#include <iostream>

namespace csci3081 {

Track::Track(const std::string &name, const Color &color)
    : name(name), color(color), visible(true) {}

Track::~Track() {
  // Entries are copied, so no cleanup needed
  // Assets are not owned by Track
}

bool Track::addEntry(const TimelineEntry &entry) {
  // Check for overlap
  if (wouldOverlap(entry)) {
    std::cerr << "Cannot add entry to track '" << name
              << "': overlaps with existing entry" << std::endl;
    return false;
  }

  // Add entry and sort by start time
  entries.push_back(entry);
  std::sort(entries.begin(), entries.end(),
            [](const TimelineEntry &a, const TimelineEntry &b) {
              return a.getStartTime() < b.getStartTime();
            });

  return true;
}

bool Track::removeEntry(size_t index) {
  if (index >= entries.size()) {
    return false;
  }

  entries.erase(entries.begin() + index);
  return true;
}

bool Track::updateEntryStartTime(size_t index, double newStartTime) {
  if (index >= entries.size()) {
    return false;
  }

  // Don't allow negative start times
  if (newStartTime < 0.0) {
    return false;
  }

  // Create a temporary entry with the new start time to test for overlaps
  TimelineEntry &entry = entries[index];
  double oldStartTime = entry.getStartTime();

  // Temporarily update the start time
  entry.setStartTime(newStartTime);

  // Check if it would overlap with other entries (excluding itself)
  for (size_t i = 0; i < entries.size(); i++) {
    if (i != index && entry.overlapsWith(entries[i])) {
      // Restore old start time and return false
      entry.setStartTime(oldStartTime);
      return false;
    }
  }

  // No overlap, keep the new start time and re-sort
  std::sort(entries.begin(), entries.end(),
            [](const TimelineEntry &a, const TimelineEntry &b) {
              return a.getStartTime() < b.getStartTime();
            });

  return true;
}

bool Track::updateEntryDuration(size_t index, double newDuration) {
  if (index >= entries.size()) {
    return false;
  }

  // Don't allow negative or zero durations
  if (newDuration <= 0.1) {  // Minimum 0.1 seconds
    return false;
  }

  TimelineEntry &entry = entries[index];
  double oldDuration = entry.getDuration();

  // Temporarily update the duration
  entry.setDuration(newDuration);

  // Check if it would overlap with other entries (excluding itself)
  for (size_t i = 0; i < entries.size(); i++) {
    if (i != index && entry.overlapsWith(entries[i])) {
      // Restore old duration and return false
      entry.setDuration(oldDuration);
      return false;
    }
  }

  // No overlap, keep the new duration
  return true;
}

void Track::clearEntries() { entries.clear(); }

const TimelineEntry *Track::getEntryAt(double time) const {
  // Find the entry active at the given time
  for (const TimelineEntry &entry : entries) {
    if (entry.isActiveAt(time)) {
      return &entry;
    }
  }
  return nullptr;
}

Image Track::scaleImage(const Image &source, int width, int height) const {
  if (source.getWidth() == width && source.getHeight() == height) {
    return source;
  }

  Image scaled(width, height);
  for (int y = 0; y < height; y++) {
    for (int x = 0; x < width; x++) {
      int srcX = (x * source.getWidth()) / width;
      int srcY = (y * source.getHeight()) / height;
      srcX = std::min(srcX, source.getWidth() - 1);
      srcY = std::min(srcY, source.getHeight() - 1);
      scaled.setPixel(x, y, source.getPixel(srcX, srcY));
    }
  }
  return scaled;
}

Image *Track::renderFrameAt(double time, int width, int height) const {
  if (!visible || entries.empty()) {
    return nullptr;
  }

  // Find the current entry

  const TimelineEntry *currentEntry = nullptr;

  for (size_t i = 0; i < entries.size(); i++) {
    if (entries[i].isActiveAt(time)) {
      currentEntry = &entries[i];


      // Are we at a transition?
      if (currentEntry->getAsset()->getAssetType() == AssetType::TRANSITION) {
        // We need the last from of the early entry and the first fram of the
        // after entry
        const TimelineEntry *beforeEntry;
        if (i > 0) {
          beforeEntry = &entries[i - 1];
        } else {
          beforeEntry = nullptr;
        }
        const TimelineEntry *afterEntry;
        if (i + 1 < entries.size()) {
          afterEntry = &entries[i + 1];
        } else {
          afterEntry = nullptr;
        }

        if (beforeEntry && afterEntry) {
          // Calculate progress through the transition
          double timeIntoTransition = time - currentEntry->getStartTime();
          double progress = timeIntoTransition / currentEntry->getDuration();
          progress = std::max(0.0, std::min(1.0, progress));  // Clamp 0-1

          // What we are about to do is really expensive performance wise as we
          // scale the frames everytime but thats a problem for later

          // Get frames from before and after entries
          const Image &beforeFrame =
              beforeEntry->getFrameAt(beforeEntry->getEndTime());
          const Image &afterFrame =
              afterEntry->getFrameAt(afterEntry->getStartTime());

          // Scale images
          Image scaledBefore = scaleImage(beforeFrame, width, height);
          Image scaledAfter = scaleImage(afterFrame, width, height);

          Transition *transAsset =
              dynamic_cast<Transition *>(currentEntry->getAsset());
          if (transAsset && transAsset->getEffect()) {
            // Retooled the old transition stuff but when we need to optimize
            // this we can just make this a one liner
            Image *result = new Image(width, height);
            transAsset->getEffect()->Apply(scaledBefore, scaledAfter, progress,
                                           *result);
            return result;
          }
        }
      }

      break;
    }
  }

  if (!currentEntry) {
    return nullptr;
  }

  // Check if current entry is a transition asset
  if (currentEntry->getAsset()->getAssetType() == AssetType::TRANSITION) {
    // We need to blend the previous and next assets
    double timeIntoTransition = time - currentEntry->getStartTime();
    double transitionDuration = currentEntry->getDuration();
    double progress = timeIntoTransition / transitionDuration;

    // Find previous and next entries
    TimelineEntry *prevEntry = nullptr;
    TimelineEntry *nextEntry = nullptr;

    const std::vector<TimelineEntry> &entries = getEntries();
    for (size_t i = 0; i < entries.size(); ++i) {
      if (&entries[i] == currentEntry) {
        if (i > 0) prevEntry = const_cast<TimelineEntry*>(&entries[i - 1]);
        if (i < entries.size() - 1) nextEntry = const_cast<TimelineEntry*>(&entries[i + 1]);
        break;
      }
    }

    if (prevEntry && nextEntry) {
      // Get frame from previous asset (extended past its end)
      const Image &prevFrame = prevEntry->getAsset()->getFrame(prevEntry->getDuration() + timeIntoTransition);
      
      // Get frame from next asset (before its start)
      const Image &nextFrame = nextEntry->getAsset()->getFrame(timeIntoTransition);

      // Apply transition
      TransitionAsset *transAsset = dynamic_cast<TransitionAsset*>(currentEntry->getAsset());
      if (transAsset && transAsset->getTransitionType()) {
        Image *result = new Image(width, height);
        
        // Ensure inputs are scaled to output size before blending if necessary
        // For this implementation we'll assume they need scaling or are correct
        // A robust implementation would scale prevFrame and nextFrame to 'width'/'height' here
        // similar to how we scale 'filtered' below. 
        // For now, let's keep it simple and assume they match or let the transition handle it (though CrossFade expects same size usually)
        
        // To be safe against crashes, let's scale them if they don't match output
        Image scaledPrev(width, height);
        if (prevFrame.getWidth() == width && prevFrame.getHeight() == height) {
           scaledPrev = prevFrame;
        } else {
           // Scale prevFrame
           for (int y = 0; y < height; y++) {
             for (int x = 0; x < width; x++) {
               int srcX = (x * prevFrame.getWidth()) / width;
               int srcY = (y * prevFrame.getHeight()) / height;
               srcX = std::min(srcX, prevFrame.getWidth() - 1);
               srcY = std::min(srcY, prevFrame.getHeight() - 1);
               scaledPrev.setPixel(x, y, prevFrame.getPixel(srcX, srcY));
             }
           }
        }

        Image scaledNext(width, height);
        if (nextFrame.getWidth() == width && nextFrame.getHeight() == height) {
           scaledNext = nextFrame;
        } else {
           // Scale nextFrame
           for (int y = 0; y < height; y++) {
             for (int x = 0; x < width; x++) {
               int srcX = (x * nextFrame.getWidth()) / width;
               int srcY = (y * nextFrame.getHeight()) / height;
               srcX = std::min(srcX, nextFrame.getWidth() - 1);
               srcY = std::min(srcY, nextFrame.getHeight() - 1);
               scaledNext.setPixel(x, y, nextFrame.getPixel(srcX, srcY));
             }
           }
        }

        transAsset->getTransitionType()->Apply(scaledPrev, scaledNext, progress, *result);
        return result;
      }
    }
    // If no neighbors or invalid transition, return black
    return new Image(width, height);
  }

  // Normal asset rendering
  const Image &currentFrame = currentEntry->getFrameAt(time);
  
  Image *result = new Image(width, height);
  Image filtered = currentFrame;
  if (filter) {
     filter->Apply(currentFrame, filtered);
  } else {
     filtered = currentFrame; 
  }

  // Scale if needed
  if (filtered.getWidth() == width && filtered.getHeight() == height) {
    *result = filtered;
  } else {
    for (int y = 0; y < height; y++) {
      for (int x = 0; x < width; x++) {
        int srcX = (x * filtered.getWidth()) / width;
        int srcY = (y * filtered.getHeight()) / height;
        srcX = std::min(srcX, filtered.getWidth() - 1);
        srcY = std::min(srcY, filtered.getHeight() - 1);
        result->setPixel(x, y, filtered.getPixel(srcX, srcY));
      }
    }
  }

  return result;
}

double Track::getTotalDuration() const {
  if (entries.empty()) {
    return 0.0;
  }

  // Entries are sorted by start time
  // Find the entry with the latest end time
  double maxEndTime = 0.0;
  for (const TimelineEntry &entry : entries) {
    double endTime = entry.getEndTime();
    if (endTime > maxEndTime) {
      maxEndTime = endTime;
    }
  }

  return maxEndTime;
}

bool Track::wouldOverlap(const TimelineEntry &entry) const {
  for (const TimelineEntry &existing : entries) {
    if (entry.overlapsWith(existing)) {
      return true;
    }
  }
  return false;
}

}  // namespace csci3081
