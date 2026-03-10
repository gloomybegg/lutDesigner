#include "Png.h"

string Png::exceptionMessage = "";

// returns true the raster is REALLY 16 bit, ie if there's non zero bytes in the lower significant bit of the 16bit colours coming in
bool Png::load(const string &filename, Raster &into) {
    unsigned char header[8];    // 8 is the maximum size that can be checked
    int x, y;
    int width, height, rowbytes;
    png_byte bit_depth;
    png_byte color_type;
    png_structp png_ptr;
    png_infop info_ptr;
    bool really16bit = false;

    /* open file and test for it being a png */
    FILE *fp = fopen(filename.c_str(), "rb");
    if (!fp) {
        exceptionMessage = "[read_png_file] File could not be opened for reading ";
        exceptionMessage += filename;
        throw exceptionMessage;
    }

    fread(header, 1, 8, fp);
    if (png_sig_cmp(header, 0, 8)) {
        exceptionMessage = "[read_png_file] File is not recognized as a PNG file ";
        exceptionMessage += filename;
        fclose(fp);
        throw exceptionMessage;
    }

    /* initialize stuff */
    png_ptr = png_create_read_struct(PNG_LIBPNG_VER_STRING, NULL, NULL, NULL);
    if (!png_ptr) {
        exceptionMessage = "[read_png_file] png_create_read_struct failed ";
        exceptionMessage += filename;
        fclose(fp);
        throw exceptionMessage;
    }

    info_ptr = png_create_info_struct(png_ptr);
    if (!info_ptr) {
        exceptionMessage = "[read_png_file] png_create_info_struct failed ";
        exceptionMessage += filename;
        fclose(fp);
        throw exceptionMessage;
    }

    if (setjmp(png_jmpbuf(png_ptr))) {
        exceptionMessage = "[read_png_file] Error during init_io ";
        exceptionMessage += filename;
        fclose(fp);
        throw exceptionMessage;
    }

    png_init_io(png_ptr, fp);
    png_set_sig_bytes(png_ptr, 8);

    png_read_info(png_ptr, info_ptr);

    width = png_get_image_width(png_ptr, info_ptr);
    height = png_get_image_height(png_ptr, info_ptr);
    color_type = png_get_color_type(png_ptr, info_ptr);
    bit_depth = png_get_bit_depth(png_ptr, info_ptr);

    //  number_of_passes = png_set_interlace_handling(png_ptr);
    png_read_update_info(png_ptr, info_ptr);


    /* read file */
    if (setjmp(png_jmpbuf(png_ptr))) {
        exceptionMessage = "[read_png_file] Error during read_image: ";
        exceptionMessage += filename;
        fclose(fp);
        throw exceptionMessage;
    }

    png_bytep *row_pointers = (png_bytep*) malloc(sizeof(png_bytep) * height);

    if (row_pointers == NULL) {
        exceptionMessage = "[read_png_file] Error out of memory: ";
        exceptionMessage += filename;
        fclose(fp);
        throw exceptionMessage;
    }

    if (color_type == PNG_COLOR_TYPE_RGB_ALPHA)
        if (bit_depth == 16)
            rowbytes = width*8;
        else
            rowbytes = width*4;
    else if (color_type == PNG_COLOR_TYPE_RGB)
        if (bit_depth == 16)
            rowbytes = width*6;
        else
            rowbytes = width*3;
    else {
        exceptionMessage = "[read_png_file] can only read RGB or RGBA images: ";
        exceptionMessage += filename;
        free(row_pointers);
        fclose(fp);
        throw exceptionMessage;
    }

    for (y=0; y<height; y++) {
        row_pointers[y] = (png_byte*) malloc(rowbytes);
        if (row_pointers[y] == NULL) {
            exceptionMessage = "[read_png_file] Error out of memory";
            exceptionMessage += filename;
            for (x=0; x<y; x++)
                free(row_pointers[x]);
            free(row_pointers);
            fclose(fp);
            throw exceptionMessage;
        }
    }

    png_read_image(png_ptr, row_pointers);

    into.width = width;
    into.height = height;
    into.allocateRaster(into.width, into.height);

    png_bytep pngPixel;

    if (bit_depth == 16)
        for (y=0; y<height; y++) {
            pngPixel = row_pointers[y];
            for (x=0; x<width; x++) {
                /*
    if (y == 100) {
      printf(" read %d,100: %d, %d, %d, %d, %d, %d\n", x,
         *(pngPixel+0),
         *(pngPixel+1),
         *(pngPixe		 *(pngPixel+5));
    }
    */
                into.data[x][y].r  = (*pngPixel++ & 0xFF) * 256.0;
                if (!really16bit && (*pngPixel & 0xFF))
                    really16bit = true;
                into.data[x][y].r += *pngPixel++ & 0xFF;
                into.data[x][y].r = into.data[x][y].r / 65535.0;

                into.data[x][y].g  = (*pngPixel++ & 0xFF) * 256.0;
                if (!really16bit && (*pngPixel & 0xFF))
                    really16bit = true;
                into.data[x][y].g += *pngPixel++ & 0xFF;
                into.data[x][y].g = into.data[x][y].g / 65535.0;

                into.data[x][y].b  = (*pngPixel++ & 0xFF) * 256.0;
                if (!really16bit && (*pngPixel & 0xFF))
                    really16bit = true;
                into.data[x][y].b += *pngPixel++ & 0xFF;
                into.data[x][y].b = into.data[x][y].b / 65535.0;

                if (color_type == PNG_COLOR_TYPE_RGB_ALPHA) {
                    pngPixel++; // skip alpha
                    pngPixel++; // skip alpha
                }
            }
        }
    else
        for (y=0; y<height; y++) {
            pngPixel = row_pointers[y];
            for (x=0; x<width; x++) {
                into.data[x][y].r = (double) (*pngPixel++ & 0xFF) / 255.0;
                into.data[x][y].g = (double) (*pngPixel++ & 0xFF) / 255.0;
                into.data[x][y].b = (double) (*pngPixel++ & 0xFF) / 255.0;
                if (color_type == PNG_COLOR_TYPE_RGB_ALPHA)
                    pngPixel++; // skip alpha
            }
        }

    for (y=0; y<height; y++)
        free(row_pointers[y]);
    free(row_pointers);

    fclose(fp);

    return really16bit;
}


void Png::save(const string &filename, Raster &out) { 
    int x, y, rowbytes;
    png_structp png_ptr;
    png_infop info_ptr;

    /* create file */
    FILE *fp = fopen(filename.c_str(), "wb");
    if (!fp) {
        exceptionMessage = "[write_png_file] File %s could not be opened for writing: ";
        exceptionMessage += filename;
        throw exceptionMessage;
    }

    /* initialize stuff */
    png_ptr = png_create_write_struct(PNG_LIBPNG_VER_STRING, NULL, NULL, NULL);

    if (!png_ptr) {
        exceptionMessage = "[write_png_file] png_create_write_struct failed: ";
        exceptionMessage += filename;
        fclose(fp);
        throw exceptionMessage;
    }

    info_ptr = png_create_info_struct(png_ptr);
    if (!info_ptr) {
        exceptionMessage = "[write_png_file] png_create_info_struct failed: ";
        exceptionMessage += filename;
        fclose(fp);
        throw exceptionMessage;
    }

    if (setjmp(png_jmpbuf(png_ptr))) {
        exceptionMessage = "[write_png_file] Error during init_io: ";
        exceptionMessage += filename;
        fclose(fp);
        throw exceptionMessage;
    }

    png_init_io(png_ptr, fp);

    /* write header */
    if (setjmp(png_jmpbuf(png_ptr))) {
        exceptionMessage = "[write_png_file] Error during writing header: ";
        exceptionMessage += filename;
        fclose(fp);
        throw exceptionMessage;
    }

    png_set_IHDR(png_ptr, info_ptr, out.width, out.height,
                 16 /* bit depth */, PNG_COLOR_TYPE_RGB, PNG_INTERLACE_NONE,
                 PNG_COMPRESSION_TYPE_BASE, PNG_FILTER_TYPE_BASE);

    png_write_info(png_ptr, info_ptr);

    /* write bytes */
    if (setjmp(png_jmpbuf(png_ptr))) {
        exceptionMessage = "[write_png_file] Error during writing bytes: ";
        exceptionMessage += filename;
        fclose(fp);
        throw exceptionMessage;
    }

    png_bytep *row_pointers = (png_bytep*) malloc(sizeof(png_bytep) * out.height);

    if (row_pointers == NULL) {
        exceptionMessage = "[write_png_file] Error out of memory: ";
        exceptionMessage += filename;
        fclose(fp);
        throw exceptionMessage;
    }

    // 16 bit color so ...
    rowbytes = out.width*8;

    for (y=0; y<out.height; y++) {
        row_pointers[y] = (png_byte*) malloc(rowbytes);
        if (row_pointers[y] == NULL) {
            exceptionMessage = "[write_png_file] Error out of memory: ";
            exceptionMessage += filename;
            for (x=0; x<y; x++)
                free(row_pointers[x]);
            free(row_pointers);
            throw exceptionMessage;
        }
    }

    png_bytep pngPixel;
    int iColour;

    for (y=0; y<out.height; y++) {
        pngPixel = row_pointers[y];
        for (x=0; x<out.width; x++) {
            iColour = out.data[x][y].r * 65535.0;
            *pngPixel++ = (iColour & 0xFF00) >> 8;
            *pngPixel++ = iColour & 0xFF;
            iColour = out.data[x][y].g * 65535.0;
            *pngPixel++ = (iColour & 0xFF00) >> 8;
            *pngPixel++ = iColour & 0xFF;
            iColour = out.data[x][y].b * 65535.0;
            *pngPixel++ = (iColour & 0xFF00) >> 8;
            *pngPixel++ = iColour & 0xFF;
            /*
      if (y == 100) {
    pngPixel -= 6;
    printf("write %d,100: %d, %d, %d, %d, %d, %d\n",x,
           *(pngPixel+0),
           *(pngPixel+1),
           *(pngPixel+2),
           *(pngPixel+3),
           *(pngPixel+4),
           *(pngPixel+5));
    pngPixel += 6;
      }
      */
        }
    }

    png_write_image(png_ptr, row_pointers);

    /* end write */
    if (setjmp(png_jmpbuf(png_ptr))) {
        exceptionMessage = "[write_png_file] Error during end of write: ";
        exceptionMessage += filename;
        free(row_pointers);
        throw exceptionMessage;
    }

    png_write_end(png_ptr, NULL);

    /* cleanup heap allocation */
    for (y=0; y<out.height; y++)
        free(row_pointers[y]);
    free(row_pointers);

    fclose(fp);
}

/*
void process_file(void)
{
        /-* Expand any grayscale, RGB, or palette images to RGBA *-/
        png_set_expand(png_ptr);

        /-* Reduce any 16-bits-per-sample images to 8-bits-per-sample *-/
        png_set_strip_16(png_ptr);

        for (y=0; y<height; y++) {

                png_byte* row = row_pointers[y];
                for (x=0; x<width; x++) {
                        png_byte* ptr = &(row[x*4]);
                        printf("Pixel at position [ %d - %d ] has RGBA values: %d - %d - %d - %d\n",
                               x, y, ptr[0], ptr[1], ptr[2], ptr[3]);

                        /-* perform whatever modifications needed, for example to set red value to 0 and green value to the blue one:
                           ptr[0] = 0;
                           ptr[1] = ptr[2]; *-/
                }
        }
}


int main(int argc, char **argv)
{
        if (argc != 3)
                abort_("Usage: program_name <file_in> <file_out>");

        read_png_file(argv[1]);
        process_file();
        write_png_file(argv[2]);

        return 0;
}
*/
