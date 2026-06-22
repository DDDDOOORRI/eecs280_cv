#include "Matrix.hpp"
#include "Matrix_test_helpers.hpp"
#include "unit_test_framework.hpp"

using namespace std;

// Here's a free test for you! Model yours after this one.
// Test functions have no interface and thus no RMEs, but
// add a comment like the one here to say what it is testing.
// -----
// Fills a 3x5 Matrix with a value and checks
// that Matrix_at returns that value for each element.

TEST(test_fill_basic) {
Matrix mat;
const int width = 3;
const int height = 5;
const int value = 42;
Matrix_init(&mat, 3, 5);
Matrix_fill(&mat, value);

for(int r = 0; r < height; ++r){
for(int c = 0; c < width; ++c){
ASSERT_EQUAL(*Matrix_at(&mat, r, c), value);
}
}
}

// ADD YOUR TESTS HERE
// You are encouraged to use any functions from Matrix_test_helpers.hpp as needed.

TEST(test_at){
Matrix mat;
const int value = 1;

Matrix_init(&mat, 3, 4);
Matrix_fill(&mat, value);

ASSERT_EQUAL(*Matrix_at(&mat, 0, 0), 1);
ASSERT_EQUAL(*Matrix_at(&mat, 1, 2), 1);
}


TEST(test_width_height){
Matrix mat;
const int width = 3;
const int height = 4;
Matrix_init(&mat, width, height);
ASSERT_EQUAL(Matrix_width(&mat), width);
ASSERT_EQUAL(Matrix_height(&mat), height);
}

TEST(test_print){
Matrix mat;
ostringstream oss;
const int value = 1;

Matrix_init(&mat, 4, 3);
Matrix_fill(&mat, value);

string result = "4 3\n1 1 1 1 \n1 1 1 1 \n1 1 1 1 \n";

Matrix_print(&mat, oss);
ASSERT_EQUAL(oss.str(), result);

}

TEST(test_fill_border){
Matrix mat;
ostringstream oss;
const int value = 1;
const int newValue = 4;

Matrix_init(&mat, 4, 3);
Matrix_fill(&mat, value);

Matrix_fill_border(&mat, newValue);

string result = "4 3\n4 4 4 4 \n4 1 1 4 \n4 4 4 4 \n";

Matrix_print(&mat, oss);
ASSERT_EQUAL(oss.str(), result);
}


TEST(test_max){
Matrix mat;
const int value = 1;
const int maxValue = 3;

Matrix_init(&mat, 4, 3);
Matrix_fill(&mat, value);
*Matrix_at(&mat, 2, 2) = maxValue;

ASSERT_EQUAL(Matrix_max(&mat), maxValue);
}

TEST(test_column_of_min_value_in_row){
Matrix mat;
const int value = 5;

Matrix_init(&mat, 3, 3);
Matrix_fill(&mat, value);

*Matrix_at(&mat, 0, 2) = 2;
*Matrix_at(&mat, 1, 1) = 2;
*Matrix_at(&mat, 1, 2) = 4;
*Matrix_at(&mat, 2, 0) = 3;
*Matrix_at(&mat, 2, 2) = 7;

ASSERT_EQUAL(Matrix_column_of_min_value_in_row(&mat, 0, 0, 3), 2);
ASSERT_EQUAL(Matrix_column_of_min_value_in_row(&mat, 0, 0, 2), 0);
ASSERT_EQUAL(Matrix_column_of_min_value_in_row(&mat, 1, 0, 3), 1);
ASSERT_EQUAL(Matrix_column_of_min_value_in_row(&mat, 1, 1, 3), 1);
ASSERT_EQUAL(Matrix_column_of_min_value_in_row(&mat, 2, 0, 2), 0);
}

TEST(test_min_value_in_row_basic){
Matrix* mat = new Matrix;
const int value = 6;

Matrix_init(mat, 4, 4);
Matrix_fill(mat, value);

*Matrix_at(mat, 1, 2) = 4;
*Matrix_at(mat, 1, 1) = 1;
*Matrix_at(mat, 0, 2) = 3;
*Matrix_at(mat, 0, 3) = 8;
*Matrix_at(mat, 0, 0) = 0;
*Matrix_at(mat, 2, 3) = 3;
*Matrix_at(mat, 2, 2) = 7;
*Matrix_at(mat, 3, 2) = 2;
*Matrix_at(mat, 3, 3) = 2;

ASSERT_EQUAL(Matrix_min_value_in_row(mat, 1, 1, 4), 1);
ASSERT_EQUAL(Matrix_min_value_in_row(mat, 2, 1, 3), 6);
ASSERT_EQUAL(Matrix_min_value_in_row(mat, 2, 1, 4), 3);
ASSERT_EQUAL(Matrix_min_value_in_row(mat, 0, 0, 3), 0);
ASSERT_EQUAL(Matrix_min_value_in_row(mat, 0, 1, 3), 3);
ASSERT_EQUAL(Matrix_min_value_in_row(mat, 3, 1, 3), 2);

delete mat;
}

TEST_MAIN() // Do NOT put a semicolon here
