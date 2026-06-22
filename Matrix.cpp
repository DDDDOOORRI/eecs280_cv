#include <cassert>
#include "Matrix.hpp"

using namespace std;

// REQUIRES: mat points to a Matrix
//           0 < width && 0 < height
// MODIFIES: *mat
// EFFECTS:  Initializes *mat as a Matrix with the given width and height,
//           with all elements initialized to 0.
void Matrix_init(Matrix* mat, int width, int height) {
  assert(0 < width && 0 < height); 
  mat->width = width;
  mat->height = height;
  mat->data.clear();
  mat->data.resize(width * height);
  //int* end = Matrix_at(mat, 0, 0) + width * height;
  //  for (int* ptr = Matrix_at(mat, 0, 0); ptr < end; ++ptr) {
  //      *ptr = 0;
  //  } 

}

// REQUIRES: mat points to a valid Matrix
// MODIFIES: os
// EFFECTS:  First, prints the width and height for the Matrix to os:
//             WIDTH [space] HEIGHT [newline]
//           Then prints the rows of the Matrix to os with one row per line.
//           Each element is followed by a space and each row is followed
//           by a newline. This means there will be an "extra" space at
//           the end of each line.
void Matrix_print(const Matrix* mat, std::ostream& os) {
  int w = Matrix_width(mat);
  int h = Matrix_height(mat);

  os << w << " " << h << std::endl;

// for loop but does not call back to the original matrix
// use Matrix_at instead to find element
  for (int i = 0; i < h; i++){
    for(int n = 0; n < w; n++){
      os << *Matrix_at(mat, i, n) << " ";
    }
    os << endl;
  }
}

// REQUIRES: mat points to a valid Matrix
// EFFECTS:  Returns the width of the Matrix.
int Matrix_width(const Matrix* mat) {
  return mat->width; 
}

// REQUIRES: mat points to a valid Matrix
// EFFECTS:  Returns the height of the Matrix.
int Matrix_height(const Matrix* mat) {
  return mat->height; 
}

// REQUIRES: mat points to a valid Matrix
//           0 <= row && row < Matrix_height(mat)
//           0 <= column && column < Matrix_width(mat)
//
// MODIFIES: (The returned pointer may be used to modify an
//            element in the Matrix.)
// EFFECTS:  Returns a pointer to the element in the Matrix
//           at the given row and column.

int* Matrix_at(Matrix* mat, int row, int column) {
  assert(0 <= row && row < Matrix_height(mat));
  assert(0 <= column && column < Matrix_width(mat));
  // make sure points to a valid matrix
  //vector<int> data = mat->data;
  // index = (row)*(columns of matrix +1) + column
  return &mat->data [row * Matrix_width(mat) + column];
  //int* ptr = mat->data + Matrix_width(mat) * (row + 1) + column;
}


// REQUIRES: mat points to a valid Matrix
//           0 <= row && row < Matrix_height(mat)
//           0 <= column && column < Matrix_width(mat)
//
// EFFECTS:  Returns a pointer-to-const to the element in
//           the Matrix at the given row and column.
// THIS ACCEPTS 0 AS COLUMN AND ROW
// THIS IS THE COMPUTER INDEX, NOT REAL INDEX
const int* Matrix_at(const Matrix* mat, int row, int column) {
  assert(0 <= row && row < Matrix_height(mat));
  assert(0 <= column && column < Matrix_width(mat));
  // return pointer, but take in vector that has constant int 
   return &mat -> data[row * Matrix_width(mat) + column];
}

// REQUIRES: mat points to a valid Matrix
// MODIFIES: *mat
// EFFECTS:  Sets each element of the Matrix to the given value.
void Matrix_fill(Matrix* mat, int value) {
  // find elements one by one, change them to 'value'
assert(Matrix_height(mat) != 0 && Matrix_width(mat) != 0);
  
  for (int i=0; i<Matrix_height(mat); i++){
    for (int n=0; n<Matrix_width(mat); n++){
      *Matrix_at(mat, i, n) = value;
    }
  }
  //int totalElements = Matrix_height(mat) * Matrix_width(mat);
  //for (int i = 0; i < totalElements; i++) {
  //     mat->data[i] = value;
  //}

}

// REQUIRES: mat points to a valid Matrix
// MODIFIES: *mat
// EFFECTS:  Sets each element on the border of the Matrix to
//           the given value. These are all elements in the first/last
//           row or the first/last column.
void Matrix_fill_border(Matrix* mat, int value) {
assert(Matrix_height(mat) != 0 && Matrix_width(mat) != 0);

  for(int n = 0; n < Matrix_width(mat); n++){
    *Matrix_at(mat, 0, n) = value;
    if (Matrix_height(mat)>1){
    *Matrix_at(mat, Matrix_height(mat)-1, n) = value;}
  } // change line 1 & end

  for (int i = 0; i < Matrix_height(mat); i++){
    *Matrix_at(mat, i, 0) = value;
    if (Matrix_width(mat) > 1){
    *Matrix_at(mat, i, Matrix_width(mat)-1) = value;}
  } // change column 1 & end

}

// REQUIRES: mat points to a valid Matrix
// EFFECTS:  Returns the value of the maximum element in the Matrix
int Matrix_max(const Matrix* mat) {
assert(Matrix_height(mat) != 0 && Matrix_width(mat) != 0);
  // find max
int max = *Matrix_at(mat, 0, 0);
  for (int i=0; i<Matrix_height(mat); i++){
    for(int n=0; n<Matrix_width(mat); n++){
      if(max < *Matrix_at(mat, i, n)){
        max = *Matrix_at(mat, i, n);
      }
    }
  }
return max;
}

// REQUIRES: mat points to a valid Matrix
//           0 <= row && row < Matrix_height(mat)
//           0 <= column_start && column_end <= Matrix_width(mat)
//           column_start < column_end
// EFFECTS:  Returns the column of the element with the minimal value
//           in a particular region. The region is defined as elements
//           in the given row and between column_start (inclusive) and
//           column_end (exclusive).
//           If multiple elements are minimal, returns the column of
//           the leftmost one.
int Matrix_column_of_min_value_in_row(const Matrix* mat, int row,
                                      int column_start, int column_end) {
  assert(column_start<column_end);
  bool a = (0 <= row && row < Matrix_height(mat));
  bool b = (0 <= column_start && column_end <= Matrix_width(mat));
  assert(a == b);

  int min = *Matrix_at(mat, row, column_start);
  int index = column_start;
  
  for(int i = column_start; i < column_end; i++){
    if(min > *Matrix_at(mat, row, i)){
      min = *Matrix_at(mat, row, i);
      index = i;
    }
  }
  return index;
  // returns the index of the min value from the given region in a row
}

// REQUIRES: mat points to a valid Matrix
//           0 <= row && row < Matrix_height(mat)
//           0 <= column_start && column_end <= Matrix_width(mat)
//           column_start < column_end
// EFFECTS:  Returns the minimal value in a particular region. The region
//           is defined as elements in the given row and between
//           column_start (inclusive) and column_end (exclusive).
int Matrix_min_value_in_row(const Matrix* mat, int row,
                            int column_start, int column_end) {
                                
  assert(column_start<column_end);
  bool a = (0 <= row && row < Matrix_height(mat));
  bool b = (0 <= column_start && column_end <= Matrix_width(mat));
  assert(a == b);

  int min = *Matrix_at(mat, row, column_start);
  
  for(int i = column_start; i < column_end; i++){
    if(min > *Matrix_at(mat, row, i)){
       min = *Matrix_at(mat, row, i);
    }
  }
  return min;
}
