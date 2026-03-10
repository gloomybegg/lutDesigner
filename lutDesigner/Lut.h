#ifndef _LUT_H
#define _LUT_H

#include <vector>
#include <string>
#include <iostream>
#include <fstream>
#include "globals.h"

using namespace std;


class TableElement : public Pixel {
 public:
  bool assigned;
  void set(const Pixel &pixel);
};


class AssignedTableEntry {
 public:
  double r;
  double g;
  double b;
  double distance;
};

typedef std::vector<std::vector<std::vector<TableElement> > > ThreeD_Array;

class Lut {
 private:
  ThreeD_Array data;
  int size;
  double maxValue;
  void interpolatePixel(Pixel &left, Pixel &right, Pixel &answer, double along);
  void apply(Pixel &pixel, int r, int g, int b);

  // here to speed apply up.
  double sizem1;
  double integerPartR, integerPartG, integerPartB;
  double requestedR, requestedG, requestedB;
  double fractionalPartR, fractionalPartG, fractionalPartB;
  Pixel lll, llh, lhl, lhh, hll, hlh, hhl, hhh, ll, lh, hl, hh, l, h;

 public:
  bool enabled;
  string description;
  bool locked;

  Lut();
  Lut(int size, double aMaxValue);
  Lut(const string filename);
  void initialiseLut(int aSize, double aMaxValue);
  void loadCube(const string &filename);
  void loadCube(ifstream &inFile);
  TableElement& get(int r, int g, int b);
  void set(int r, int g, int b, const TableElement& value);
  void spread();
  int getSize();
  double getMaxValue();
  void setZero();
  void setMax();
  void nearest();
  void print(bool as8bit=false);
  bool isAssigned(int r, int g, int b);
  void saveCubeFile(string filename, string blockname, bool makeMaxEqualOne=true, bool sony=false);
  void saveCubeFile(ofstream &cubeFile, string blockname, bool makeMaxEqualOne, bool sony);
  void saveAcvFile(string &ootFilename);
  void apply(Pixel& pixel, bool debug=false);
  void identity();
  void applyFunction(void (*func)(TableElement &, double));
  double maxColour(double a, double b, double c);
  void loadInto(Lut &newLut);
};

#endif /* _LUT_H */
