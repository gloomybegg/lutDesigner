#ifndef _PNG_H
#define _PNG_H

#include <cstdio>
#include <cstring>
#include <cstdlib>
#include <string>

#define PNG_DEBUG 3

#include <png.h>
#include "globals.h"

using namespace std;

class Png {
public:
	static string exceptionMessage;

    // returns true the raster is REALLY 16 bit, ie if there's non zero bytes in the lower significant bit of the 16bit colours coming in
    static bool load(const string &filename, Raster &into);
	static void save(const string &filename, Raster &into);
};

#endif
