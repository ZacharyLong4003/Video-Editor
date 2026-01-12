#include "Image.h"
#include "graphics/Color.h"
#include "transitions/CrossFadeTransition.h"
#include <gtest/gtest.h>

using namespace csci3081;

class TransitionTest : public ::testing::Test {
protected:
  void SetUp() override {
    // Setup code if needed
  }
};

TEST_F(TransitionTest, CrossFadeTest) {
  // Create two 1x1 images
  Image imgA(1, 1);
  Image imgB(1, 1);
  Image output(1, 1);

  // Set colors: Red and Blue
  imgA.setPixel(0, 0, Color(255, 0, 0, 255));
  imgB.setPixel(0, 0, Color(0, 0, 255, 255));

  CrossFadeTransition transition;

  // Test at 0.0 progress (Should be A)
  transition.Apply(imgA, imgB, 0.0, output);
  Color res = output.getPixel(0, 0);
  EXPECT_EQ(res.red(), 255);
  EXPECT_EQ(res.blue(), 0);

  // Test at 1.0 progress (Should be B)
  transition.Apply(imgA, imgB, 1.0, output);
  res = output.getPixel(0, 0);
  EXPECT_EQ(res.red(), 0);
  EXPECT_EQ(res.blue(), 255);

  // Test at 0.5 progress (Should be Blend)
  transition.Apply(imgA, imgB, 0.5, output);
  res = output.getPixel(0, 0);
  // 255 * 0.5 = 127.5 -> 127
  EXPECT_NEAR(res.red(), 127, 1);
  EXPECT_NEAR(res.blue(), 127, 1);
}
