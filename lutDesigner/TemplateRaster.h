#ifndef _TEMPLATE_RASTER_H
#define _TEMPLATE_RASTER_H

#include <stdint.h>
#include <cstddef>
#include <cstdio>
#include <new>
#include <QtGlobal> // for QT_ASSERT
#include <cmath> // for ceil and floor
#include <QtDebug>

using namespace std;

template <class PixType>
class TemplateRaster {
private:
         void averageOverPatch(PixType &pixel, double firstx, double firsty, double lastx, double lasty);

public:
         PixType **data;
         int width;
         int height;
         
         TemplateRaster();
         ~TemplateRaster();
         
         void allocateRaster(int w, int h);
         TemplateRaster(const TemplateRaster &other);
         TemplateRaster& operator=(const TemplateRaster &other);
         bool isAllocated();
         void deleteRaster();
         bool shrinkInto(TemplateRaster &shrinkDest);
};


template <class PixType>
TemplateRaster<PixType>::TemplateRaster() {
  //  printf("default constructor. new raster being set to NULL\n");
  data = NULL;
}

template <class PixType>
void TemplateRaster<PixType>::allocateRaster(int w, int h) {
   if (data != NULL)
      throw "attempt to allocate a raster that is already allocated";

  width = w;
  height = h;
  int i, j;

  // Allocate memory 
  data = new PixType*[width]; 
  try {
     for (i=0; i<width; i++) 
       data[i] = new PixType[height]; 
   } catch (std::bad_alloc &) {
     for (j=0; j<i; j++)
       delete[] data[j];
    delete[] data;
    data = NULL;
    throw "raster ran out of memory";
   }
}

template <class PixType>
TemplateRaster<PixType>::TemplateRaster(const TemplateRaster<PixType> &other) {
  //  printf("raster in copy constructor\n");
  data = NULL;
  allocateRaster(other.width, other.height);

  for (int y=0; y<height; y++)
    for (int x=0; x<width; x++) 
      data[x][y] = other.data[x][y];
}

template <class PixType>
TemplateRaster<PixType> &TemplateRaster<PixType>::operator=(const TemplateRaster<PixType> &other) {
  //  printf("raster in assignment operator\n");
  if (this != &other) {
    deleteRaster();

    allocateRaster(other.width, other.height);

    for (int y=0; y<height; y++)
      for (int x=0; x<width; x++) 
	data[x][y] = other.data[x][y];
  }

  return *this;
}

template <class PixType>
bool TemplateRaster<PixType>::isAllocated() {
  return data != NULL;
}

template <class PixType>
void TemplateRaster<PixType>::deleteRaster() {
  if (data != NULL) {
    //    printf("Raster being deleted\n");
     
    // De-Allocate memory to prevent memory leak      
    for (int i = 0; i<width; i++) 
      delete[] data[i]; 
     
    delete[] data;
    data = NULL;
  }
}

template <class PixType>
TemplateRaster<PixType>::~TemplateRaster() {
   deleteRaster();
}

template <class PixType>
bool TemplateRaster<PixType>::shrinkInto(TemplateRaster<PixType> &shrinkDest) {
    const double widthRatio = (double) (width-0.1) / (double) shrinkDest.width;
    const double heightRatio = (double) (height-0.1) / (double) shrinkDest.height;


    // patch x and patch y
    double px = 0.0, py = 0.0, nextx, nexty;
    PixType pixel;

//    averageOverPatch(pixel, 0.0, 367.4, 3.1, 371.2);

    for (int sy = 0; sy < shrinkDest.height; sy++) {
        nexty = py + heightRatio;


        for (int sx = 0; sx < shrinkDest.width; sx++) {
            nextx = px + widthRatio;

            Q_ASSERT(nextx < (double) width);
            Q_ASSERT(nexty < (double) height);

//            if (sy == 99)
//                qDebug() << sx << ": " << pixel.r << " " << pixel.g << " " << pixel.b << "\n";

            averageOverPatch(pixel, px, py, nextx, nexty);

            shrinkDest.data[sx][sy] = pixel;

            px = nextx;
        }

        px = 0.0;
        py = nexty;
    }

    return true;
}

template <class PixType>
void TemplateRaster<PixType>::averageOverPatch(PixType &pixel, double firstx, double firsty, double lastx, double lasty) {
    double firstPartialx = ceil(firstx) - firstx;
    double firstPartialy = ceil(firsty) - firsty;
    double lastPartialx = lastx - floor(lastx);
    double lastPartialy = lasty - floor(lasty);
    double patchSize, partialSize;

    int firstPatchx = (int) ceil(firstx);
    int firstPatchy = (int) ceil(firsty);

    // the -1 makes sense with the diagram in front of me!
    // floor(lastx),floor(lasty) is the coords of the last partial. We need the pixel above left which is whole
    int lastPatchx = (int) floor(lastx) - 1;
    int lastPatchy =(int) floor(lasty) - 1;

    PixType average;

    average.set(0.0);

    // add up the full PixTypes in the centre of the patch
    for (int iy=firstPatchy; iy<=lastPatchy; iy++)
        for (int ix=firstPatchx; ix<=lastPatchx; ix++) {
            average = average + data[ix][iy];
        }

    patchSize = (double) ((1 + lastPatchx - firstPatchx) * (1 + lastPatchy - firstPatchy));

    // now add the partial PixTypes at the ends of the patch
    // PixType at top left
    partialSize = firstPartialx * firstPartialy;
    average = average + (data[(int) floor(firstx)][(int) floor(firsty)] * partialSize);
    patchSize += partialSize;

    // PixType at top right
    partialSize = lastPartialx * firstPartialy;
    average = average + (data[(int) floor(lastx)][(int) floor(firsty)] * partialSize);
    patchSize += partialSize;

    // PixType at bot left
    partialSize = firstPartialx * lastPartialy;
    average = average + (data[(int) floor(firstx)][(int) floor(lasty)] * partialSize);
    patchSize += partialSize;

    // PixType at bot right
    partialSize = lastPartialx * lastPartialy;
    average = average + (data[(int) floor(lastx)][(int) floor(lasty)] * partialSize);
    patchSize += partialSize;

    // PixTypes across top and bot
    for (int ix=firstPatchx; ix<=lastPatchx; ix++) {
        partialSize = firstPartialy;
        average = average + (data[ix][(int) floor(firsty)] * partialSize);
        patchSize += partialSize;

        partialSize = lastPartialy;
        average = average + (data[ix][(int) floor(lasty)]) * partialSize;
        patchSize += partialSize;
    }

    // PixTypes along left and right sides of the patch
    for (int iy=firstPatchy; iy<=lastPatchy; iy++) {
        partialSize = firstPartialx;
        average = average + (data[(int) floor(firstx)][iy]) * partialSize;
        patchSize += partialSize;

        partialSize = lastPartialx;
        average = average + (data[(int) floor(lastx)][iy]) * partialSize;
        patchSize += partialSize;
    }

    if (patchSize == 0.0) {
        qDebug() << "patch size is 0, so just returning black";
        pixel.set(0.0);
        return;
    }

    pixel = average / patchSize;
}

#endif
