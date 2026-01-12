#include "gtest/gtest.h"
#include "timeline/Track.h"
// #include "assets/ImageAsset.h"
#include "assets/TransitionAsset.h"
#include "transitions/CrossFadeTransition.h"
#include "Image.h"
// #include "ColorRect.h"

using namespace csci3081;

class MockAsset : public IAsset {
public:
  MockAsset(Image *img) : img(img) {
      // Create scalar thumbnail
      thumb = new Image(1, 1);
  }
  ~MockAsset() { delete thumb; }
  
  double getDuration() const override { return 100.0; }
  const Image &getFrame(double time) override { return *img; }
  const Image &getThumbnail() override { return *thumb; }
  bool isVideo() const override { return false; }
  AssetType getAssetType() const override { return AssetType::IMAGE; }

private:
  Image *img;
  Image *thumb;
};

TEST(TransitionAssetTest, RenderBlending) {
  // Create red image
  Image red(100, 100);
  for(int i=0; i<100*100; i++) red.setPixel(i%100, i/100, {255, 0, 0, 255});
  MockAsset *assetA = new MockAsset(&red);

  // Create blue image
  Image blue(100, 100);
  for(int i=0; i<100*100; i++) blue.setPixel(i%100, i/100, {0, 0, 255, 255});
  MockAsset *assetB = new MockAsset(&blue);

  // Create transition asset
  CrossFadeTransition crossFade;
  TransitionAsset *transAsset = new TransitionAsset(&crossFade);

  // Setup Track
  Track track;
  
  // A: 0-5s
  track.addEntry(TimelineEntry(assetA, 0.0, 5.0));
  
  // T: 5-7s (2s duration)
  track.addEntry(TimelineEntry(transAsset, 5.0, 2.0));
  
  // B: 7-12s
  track.addEntry(TimelineEntry(assetB, 7.0, 5.0));

  // Render at 6.0s (midpoint of transition, progress 0.5)
  Image *result = track.renderFrameAt(6.0, 100, 100);
  
  ASSERT_NE(result, nullptr);
  
  // Check pixel at 0,0
  // Red: 255, 0, 0
  // Blue: 0, 0, 255
  // Mix 50%: 127, 0, 127
  Color pixel = result->getPixel(0, 0);
  
  // Allow small margin for rounding
  EXPECT_NEAR(pixel.red(), 127, 2); 
  EXPECT_NEAR(pixel.green(), 0, 2);
  EXPECT_NEAR(pixel.blue(), 127, 2);

  delete result;
  delete assetA;
  delete assetB;
  delete transAsset;
}
