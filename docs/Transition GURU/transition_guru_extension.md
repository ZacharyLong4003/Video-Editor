## Transition Guru

### Authors

Team Name

- Anuk Dias
- Carl Gombert
- Zachary Long
- Edo Yawovi

### Overview

- Strategy Pattern Interface for Video Transitions
- A transition system implementation using modular design for expansion.
- Extends Iasset and modifies Track to support a new type of asset called an TransitionAsset.
- When rendering the current frame of the video, the current track first checks to see if it has a transition, then applies it if there is one.

### User Documentation

On the user side add an asset as you would typically then simply click on one of the transitions you want in-between your assets, (you should see a gap appear on the timeline) then add your other asset.

### Developer Documentation

(THIS MODIFIES FUNCTIONS IN THE FILE Track.cpp SO OTHER EXTENSIONS THAT RELY ON OR CHANGE Track.cpp MIGHT BE INCOMPATIBLE WITH OUR EXTENSION)

Describe your detailed design using UML and text. Also describe where a new developer might start if they wanted to extend or modify your feature.

![Transition Example](./images/TransitionExample.png)

First check out the following files:

- [Application.h](/include/Application.h) (EDITED)
- [Application.cpp](/src/Application.cpp) (EDITED)
- [Track.cpp](/src/timeline/Timeline.cpp) (EDITED)
- [TransitionAsset.h](/include/assets/TransitionAsset.h) (NEW)
- [TransitionAsset.cpp](/src/assets/TransitionAsset.cpp) (NEW)
- [ITransition.h](/include/transitions/ITransition.h) (NEW, extends IAsset.h)
  And review the functions, notably, renderFrameAt in Track.cpp and Apply in ITransition.h.

## Important considerations when making your own transition:

Create a new file in ./include/assets/ as {Transition_Name}Transition.h
#include transition file in Application.h
Add a transition button, following logic from existing transitions, in Application.cpp
