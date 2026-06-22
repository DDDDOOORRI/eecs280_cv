#include "Matrix.hpp"
#include "Image_test_helpers.hpp"
#include "unit_test_framework.hpp"
#include <iostream>
#include <string>
#include <sstream>
#include <cassert>

using namespace std;

// Here's a free test for you! Model yours after this one.
// Test functions have no interface and thus no RMEs, but
// add a comment like the one here to say what it is testing.
// -----
// Sets various pixels in a 2x2 Image and checks
// that Image_print produces the correct output.
TEST(test_print_basic) {
  Image img;
  const Pixel red = {255, 0, 0};
  const Pixel green = {0, 255, 0};
  const Pixel blue = {0, 0, 255};
  const Pixel white = {255, 255, 255};

  Image_init(&img, 2, 2);
  Image_set_pixel(&img, 0, 0, red);
  Image_set_pixel(&img, 0, 1, green);
  Image_set_pixel(&img, 1, 0, blue);
  Image_set_pixel(&img, 1, 1, white);

  // Capture our output
  ostringstream s;
  Image_print(&img, s);

  // Correct output
  ostringstream correct;
  correct << "P3\n2 2\n255\n";
  correct << "255 0 0 0 255 0 \n";
  correct << "0 0 255 255 255 255 \n";
  ASSERT_EQUAL(s.str(), correct.str());
}

// IMPLEMENT YOUR TEST FUNCTIONS HERE
// You are encouraged to use any functions from Image_test_helpers.hpp as needed.

TEST(Image_width_height){
  Image img;

  Image_init(&img, 2, 1);
  ASSERT_EQUAL(Image_width(&img), 2);
  ASSERT_EQUAL(Image_height(&img), 1);
}

TEST(Image_init_test){
  Image img1;
  Image_init(&img1, 3, 4);
  const Pixel black = {0, 0, 0};
  Image_fill(&img1, black);

  ASSERT_TRUE(Pixel_equal(Image_get_pixel(&img1, 0, 0), black));
  ASSERT_TRUE(Pixel_equal(Image_get_pixel(&img1, 1, 2), black));
  ASSERT_TRUE(Pixel_equal(Image_get_pixel(&img1, 3, 2), black));
}

TEST(Image_init_test2){
  Image img2;
  const Pixel white = {255, 255, 250};
  const Pixel black = {0, 0, 0};
  const Pixel brown = {126,66,0};

  string sampleImg = "P3\n5 2 \n255 \n0 0 0 0 0 0 255 255 250 0 0 0 0 0 0 \n255 255 250 126 66 0 126 66 0 126 66 0 255 255 250\n";
  std::istringstream ss_input(sampleImg);
  Image_init(&img2, ss_input);

  ASSERT_TRUE(Pixel_equal(Image_get_pixel(&img2, 0, 0), black));
  ASSERT_TRUE(Pixel_equal(Image_get_pixel(&img2, 0, 2), white));
  ASSERT_TRUE(Pixel_equal(Image_get_pixel(&img2, 1, 2), brown));
  ASSERT_FALSE(Pixel_equal(Image_get_pixel(&img2, 1, 2), black));
}

TEST(Image_get_set_pixel){
  const Pixel red = {255, 0, 0};
  const Pixel green = {0, 255, 0};
  const Pixel blue = {0, 0, 255};
  const Pixel white = {255, 255, 255};
  const Pixel black = {0, 0, 0};
  Image img;
  Image_init(&img, 4, 5);

  ASSERT_EQUAL(Image_width(&img), 4);
  ASSERT_EQUAL(Image_height(&img), 5);

  Image_set_pixel(&img, 0, 0, green);
  ASSERT_TRUE(Pixel_equal(Image_get_pixel(&img, 0, 0), green));
  ASSERT_FALSE(Pixel_equal(Image_get_pixel(&img, 0, 0), black));

  Image_set_pixel(&img, 1, 0, white);
  ASSERT_TRUE(Pixel_equal(Image_get_pixel(&img, 1, 0), white));
  ASSERT_FALSE(Pixel_equal(Image_get_pixel(&img, 1, 0), red));

  Image_set_pixel(&img, 0, 0, white);
  ASSERT_TRUE(Pixel_equal(Image_get_pixel(&img, 0, 0), white));
  ASSERT_FALSE(Pixel_equal(Image_get_pixel(&img, 0, 0), black));

  Image_set_pixel(&img, 3, 2, blue);
  ASSERT_TRUE(Pixel_equal(Image_get_pixel(&img, 3, 2), blue));
  ASSERT_FALSE(Pixel_equal(Image_get_pixel(&img, 3, 2), white));
}

TEST(Image_fill_test){
  Image img;
  Image_init(&img, 4, 5);
  Pixel color1;
  color1.r = 111;
  color1.b = 33;
  color1.g = 220;
  Image_fill(&img, color1);
  ASSERT_TRUE(Pixel_equal(Image_get_pixel(&img, 0, 0), color1));
  ASSERT_TRUE(Pixel_equal(Image_get_pixel(&img, 2, 2), color1));
  ASSERT_TRUE(Pixel_equal(Image_get_pixel(&img, 3, 1), color1));
  ASSERT_TRUE(Pixel_equal(Image_get_pixel(&img, 4, 3), color1));

  Pixel color2;
  color2.r = 223;
  color2.b = 41;
  color2.g = 31;
  ASSERT_FALSE(Pixel_equal(Image_get_pixel(&img, 0, 0), color2));
  Image_fill(&img, color2);
  ASSERT_TRUE(Pixel_equal(Image_get_pixel(&img, 0, 0), color2));
  ASSERT_TRUE(Pixel_equal(Image_get_pixel(&img, 2, 2), color2));
  ASSERT_TRUE(Pixel_equal(Image_get_pixel(&img, 3, 1), color2));
  ASSERT_TRUE(Pixel_equal(Image_get_pixel(&img, 4, 3), color2));
}

TEST_MAIN() // Do NOT put a semicolon here
