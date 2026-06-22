#include <iostream>
#include <ostream>
#include <fstream>
#include <cassert>
#include <vector>
#include "processing.hpp"
#include "Matrix.hpp"
#include "Image.hpp"
using namespace std;

int main(int argc, char *argv[]) {
    
    // check input
    if (argc!=5 && argc !=4){
        cout << "Usage: resize.exe IN_FILENAME OUT_FILENAME WIDTH [HEIGHT]\n"
     << "WIDTH and HEIGHT must be less than or equal to original" << endl;
        return 1;
    }
    // record h and w
    int DesireW = stoi(argv[3]);
    int DesireH = 0;

    string InputName = argv[1];
    string OutputName = argv[2];

    // load process image
    // open image.ppm
    Image *img = new Image; 
    ifstream in;
    in.open(InputName);
    if (in.fail()){
        cout << "Error opening file: " << InputName << endl;
        return 1;
    }
    
    // initialize image from ppm file
    Image_init(img, in);

    // check width and height
    if (argc==4 && (Image_width(img)<DesireW || DesireW<=0)){
        cout << "Usage: resize.exe IN_FILENAME OUT_FILENAME WIDTH [HEIGHT]\n"
     << "WIDTH and HEIGHT must be less than or equal to original" << endl;
     return 1;
    }

    if (argc == 4){ 
        DesireH = Image_height(img);
    }
    else{
        DesireH = stoi(argv[4]);
    }

    if (argc==5 && (Image_height(img)<DesireH || DesireH<=0)){
        cout << "Usage: resize.exe IN_FILENAME OUT_FILENAME WIDTH [HEIGHT]\n"
     << "WIDTH and HEIGHT must be less than or equal to original" << endl;
     return 1;
    }

    //run the carve process
    seam_carve(img, DesireW, DesireH);
    
    // write the new image into file
    ofstream outFile;
    outFile.open(OutputName);
    Image_print(img, outFile);
    outFile.close();
    
    // delete the image
    delete img;

    



}











