#include <cassert>
#include <vector>
#include "processing.hpp"
#include "Matrix.hpp"
#include "Image.hpp"

using namespace std;

// v DO NOT CHANGE v ------------------------------------------------
// The implementation of rotate_left is provided for you.
// REQUIRES: img points to a valid Image
// MODIFIES: *img
// EFFECTS:  The image is rotated 90 degrees to the left (counterclockwise).
void rotate_left(Image* img) {

  // for convenience
  int width = Image_width(img);
  int height = Image_height(img);

  // auxiliary image to temporarily store rotated image
  Image aux;
  Image_init(&aux, height, width); // width and height switched

  // iterate through pixels and place each where it goes in temp
  for (int r = 0; r < height; ++r) {
    for (int c = 0; c < width; ++c) {
      Image_set_pixel(&aux, width - 1 - c, r, Image_get_pixel(img, r, c));
    }
  }

  // Copy data back into original
  *img = aux;
}
// ^ DO NOT CHANGE ^ ------------------------------------------------

// v DO NOT CHANGE v ------------------------------------------------
// The implementation of rotate_right is provided for you.
// REQUIRES: img points to a valid Image.
// MODIFIES: *img
// EFFECTS:  The image is rotated 90 degrees to the right (clockwise).
void rotate_right(Image* img){

  // for convenience
  int width = Image_width(img);
  int height = Image_height(img);

  // auxiliary image to temporarily store rotated image
  Image aux;
  Image_init(&aux, height, width); // width and height switched

  // iterate through pixels and place each where it goes in temp
  for (int r = 0; r < height; ++r) {
    for (int c = 0; c < width; ++c) {
      Image_set_pixel(&aux, c, height - 1 - r, Image_get_pixel(img, r, c));
    }
  }

  // Copy data back into original
  *img = aux;
}
// ^ DO NOT CHANGE ^ ------------------------------------------------


// v DO NOT CHANGE v ------------------------------------------------
// The implementation of diff2 is provided for you.
static int squared_difference(Pixel p1, Pixel p2) {
  int dr = p2.r - p1.r;
  int dg = p2.g - p1.g;
  int db = p2.b - p1.b;
  // Divide by 100 is to avoid possible overflows
  // later on in the algorithm.
  return (dr*dr + dg*dg + db*db) / 100;
}
// ^ DO NOT CHANGE ^ ------------------------------------------------


// ------------------------------------------------------------------
// You may change code below this line!



// REQUIRES: img points to a valid Image.
//           energy points to a Matrix.
// MODIFIES: *energy
// EFFECTS:  energy serves as an "output parameter".
//           The Matrix pointed to by energy is initialized to be the same
//           size as the given Image, and then the energy matrix for that
//           image is computed and written into it.
//           See the project spec for details on computing the energy matrix.
void compute_energy_matrix(const Image* img, Matrix* energy) {
  // intialize energy matrix
  int w = Image_width(img);
  int h =  Image_height(img);
  Matrix_init(energy, w, h);
  
  // fill energy matrix with 0
  Matrix_fill(energy, 0);
  
  // calculate energy for non-border cells
  int max = 0;
  int energy_p = 0;

  // i++ or ++i?
  for (int i=1; i < h-1; i++){
    for (int j=1; j < w-1; j++){
      Pixel up = Image_get_pixel(img, i, j-1);
      int sq1 = squared_difference(up, Image_get_pixel(img, i, j+1));

      Pixel left = Image_get_pixel(img, i + 1, j);
      int sq2 = squared_difference(left, Image_get_pixel(img, i - 1, j));
      energy_p = sq1 + sq2;
      if(energy_p > max){
        max = energy_p; // take maximum
      }
    *Matrix_at(energy, i, j) = energy_p;    
    // assign energy to energy matrix
    }
  }
  // fill border with max
  Matrix_fill_border(energy, max);
  // TODO delete me, this is here to make it compile
}


// REQUIRES: energy points to a valid Matrix.
//           cost points to a Matrix.
//           energy and cost aren't pointing to the same Matrix
// MODIFIES: *cost
// EFFECTS:  cost serves as an "output parameter".
//           The Matrix pointed to by cost is initialized to be the same
//           size as the given energy Matrix, and then the cost matrix is
//           computed and written into it.
//           See the project spec for details on computing the cost matrix.
void compute_vertical_cost_matrix(const Matrix* energy, Matrix *cost) {
  int w = Matrix_width(energy);
  int h = Matrix_height(energy);

  // initialize cost matrix
  Matrix_init(cost, w, h);
  // fill frist line, and every other line, to 0
  Matrix_fill(cost, 0);

  // fill 1st line with energy
  for (int i=0; i < w; i++){
    *Matrix_at(cost, 0, i) = *Matrix_at(energy, 0, i);
  }

  // cost for each
  int cost_p = 0;

  // calculate cost
  for (int i=1; i < h; i++){
    for (int j=0; j < w; j++){
      // find border pixels, matrix_min_value takes lower bound not upper
      // column 1
      if (j == 0){
        cost_p = *Matrix_at(energy, i, j) + Matrix_min_value_in_row(cost, i-1, j, j+2);
        *Matrix_at(cost, i, j) = cost_p;
      }
      else if (j == w-1){
      // column end
        cost_p = *Matrix_at(energy, i, j) + Matrix_min_value_in_row(cost, i-1, j-1, j+1);
        *Matrix_at(cost, i, j) = cost_p;
      }
      else{
      // everything else
        cost_p = *Matrix_at(energy, i, j) + Matrix_min_value_in_row(cost, i-1, j-1, j+2);
        *Matrix_at(cost, i, j) = cost_p;
      }
    }
  }
}


// REQUIRES: cost points to a valid Matrix
// EFFECTS:  Returns the vertical seam with the minimal cost according to the given
//           cost matrix, represented as a vector filled with the column numbers for
//           each pixel along the seam, starting with the lowest numbered row (top
//           of image) and progressing to the highest (bottom of image). The length
//           of the returned vector is equal to Matrix_height(cost).
//           While determining the seam, if any pixels tie for lowest cost, the
//           leftmost one (i.e. with the lowest column number) is used.
//           See the project spec for details on computing the minimal seam.
vector<int> find_minimal_vertical_seam(const Matrix* cost) {
  int w = Matrix_width(cost);
  int h = Matrix_height(cost);
  // initialize seam
  vector<int> seam(h, 0);
  
  // temp store index in a row
  int minvalue = Matrix_column_of_min_value_in_row(cost, h-1, 0, w);
  seam[h-1] = minvalue;

  // store pervious index so know if at border
  int previous = 0;

  // find the smallest cost way up
  for (int i=h-2; i >= 0; i--){
    previous = seam[i+1];
    if (previous == 0){
      seam[i] = Matrix_column_of_min_value_in_row(cost, i, 0, 2); 
    }
    else if (previous == w-1){
      seam[i] = Matrix_column_of_min_value_in_row(cost, i, w-2, w); 
    }
    else{
      seam[i] = Matrix_column_of_min_value_in_row(cost, i, previous-1, previous+2);
    }
  }

  return seam;
}


// REQUIRES: img points to a valid Image with width >= 2
//           seam.size() == Image_height(img)
//           each element x in seam satisfies 0 <= x < Image_width(img)
// MODIFIES: *img
// EFFECTS:  Removes the given vertical seam from the Image. That is, one
//           pixel will be removed from every row in the image. The pixel
//           removed from row r will be the one with column equal to seam[r].
//           The width of the image will be one less than before.
//           See the project spec for details on removing a vertical seam.
// NOTE:     Declare a new variable to hold the smaller Image, and
//           then do an assignment at the end to copy it back into the
//           original image.
void remove_vertical_seam(Image *img, const vector<int> &seam) {
  Image *tempimg = new Image;
  int w = Image_width(img);
  int h = Image_height(img);

  // initialize image to be 1 pixel smaller than origninal
  Image_init(tempimg, w-1, h);
  
  // copy row by row 
  for (int i=0; i < h; i++){
    for (int j=0; j < seam[i]; j++){
      Image_set_pixel(tempimg, i, j, Image_get_pixel(img, i, j)); 
    }

    for (int j = seam[i]+1; j < w; j++){
      Image_set_pixel(tempimg, i, j-1, Image_get_pixel(img, i, j));
    }
  }  

  // copy image back to orginal
  *img = *tempimg;
  delete tempimg;
}


// REQUIRES: img points to a valid Image
//           0 < newWidth && newWidth <= Image_width(img)
// MODIFIES: *img
// EFFECTS:  Reduces the width of the given Image to be newWidth by using
//           the seam carving algorithm. See the spec for details.
// NOTE:     Use a vector to hold the seam, and make sure that it has
//           the right size. You can use .data() on a vector to get
//           the underlying array.
void seam_carve_width(Image *img, int newWidth) {
  //int w = Image_width(img);
  //int h = Image_height(img);

  while (Image_width(img) > newWidth){
    // energy matrix
    Matrix *energy = new Matrix;
    compute_energy_matrix(img, energy);

    // cost matrix
    Matrix *cost = new Matrix;
    compute_vertical_cost_matrix(energy, cost);

    // find seam
    vector<int> seamv = find_minimal_vertical_seam(cost);
    //seamv.data()

    remove_vertical_seam(img, seamv);
    // Free the dynamically allocated matrices
    delete energy;
    delete cost;
  }
}

// REQUIRES: img points to a valid Image
//           0 < newHeight && newHeight <= Image_height(img)
// MODIFIES: *img
// EFFECTS:  Reduces the height of the given Image to be newHeight.
// NOTE:     This is equivalent to first rotating the Image 90 degrees left,
//           then applying seam_carve_width(img, newHeight), then rotating
//           90 degrees right.
void seam_carve_height(Image *img, int newHeight) {
  // rotate 90deg
  rotate_left(img);

  seam_carve_width(img, newHeight);

  // rotate back
  rotate_right(img);

}

// REQUIRES: img points to a valid Image
//           0 < newWidth && newWidth <= Image_width(img)
//           0 < newHeight && newHeight <= Image_height(img)
// MODIFIES: *img
// EFFECTS:  Reduces the width and height of the given Image to be newWidth
//           and newHeight, respectively.
// NOTE:     This is equivalent to applying seam_carve_width(img, newWidth)
//           and then applying seam_carve_height(img, newHeight).
void seam_carve(Image *img, int newWidth, int newHeight) {
  seam_carve_width(img, newWidth);
  seam_carve_height(img, newHeight);
}
