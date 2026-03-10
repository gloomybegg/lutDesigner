#ifndef _JPEG_H
#define _JPEG_H

#include <cstdio>
#include <cstring>
#include <string>

#define JPEG_DEBUG 3

#include <jpeglib.h>

#include "globals.h"

using namespace std;

class Jpeg {
public:
	static string exceptionMessage;

	static void save(const string &filename, Raster &into, int quality=80);
	static void load(const string &filename, Raster &out);
};

#endif
