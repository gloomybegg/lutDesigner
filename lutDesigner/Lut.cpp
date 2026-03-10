#include <iostream>
#include <fstream>
#include "Lut.h"
#include <cmath>
#include <vector>
#include <QDebug>
#include <string>

void TableElement::set(const Pixel &pixel) {
    r = pixel.r;
    g = pixel.g;
    b = pixel.b;
    assigned = true;
}

Lut::Lut() {
    locked = false;
    description = "";
    enabled = true;
    size = 0;
}

void Lut::initialiseLut(int aSize, double aMaxValue) {
    size = aSize;
    maxValue = aMaxValue;

    data.resize(size);

    for (int width=0; width<size; width++) {
        std::vector<std::vector<TableElement> > &plane = data[width];
        plane.resize(size);

        for (int depth=0; depth<size; depth++)
            plane[depth].resize(size);
    }

    
    for (int r=0; r<size; r++) {
        for (int g=0; g<size; g++) {
            for (int b=0; b<size; b++) {
                //	qDebug() << "Constructing element " << r << ", " << g << ", " << b << "\n";
                data[r][g][b].assigned = false;
            }
        }
    }
}

Lut::Lut(int aSize, double aMaxValue=1.0) {
    locked = false;
    description = "";
    enabled = true;

    initialiseLut(aSize, aMaxValue);
}

Lut::Lut(const string filename) {
    locked = false;
    description = "";
    enabled = true;

    loadCube(filename);
}

void Lut::loadCube(const string &filename) {
    ifstream inFile;
    inFile.open(filename.c_str());

    if (!inFile.is_open()) {
        throw("Could not open file");
    }

    loadCube(inFile);

    inFile.close();
}

void Lut::loadCube(ifstream &inFile) {
    string line;

    size = -1;
    int posR=0, posG=0, posB=0, dataCountdown=1;
    TableElement element;
    char word[100];
    maxValue = 1; //  default value (some Cubes don't specify

    while (!inFile.eof() && (dataCountdown>0)) {

        std::getline(inFile, line);

        qDebug() << QString::fromStdString(line) << " : " << size << "\n";

        const char *lineAsCstr = line.c_str();

        if (size != -1) {
            if (sscanf(lineAsCstr, "%lf%lf%lf", &element.r, &element.g, &element.b) != 3) {
                if (sscanf(lineAsCstr, "%99s", word) == 1) {
                    // not three numbers but also not just whitespace
                    qDebug() << "malformed data line '" << line.c_str() << "'\n";
                    throw "malformed data line";
                } else
                    continue;
            }

            set(posR, posG, posB, element);

            if (++posR == size) {
                posR = 0;
                if (++posG == size) {
                    posG = 0;
                    if (++posB == size)
                        posB = 0;
                }
            }

            dataCountdown--;
            continue;
        }


        if (sscanf(lineAsCstr, "%99s", word) < 1)
            continue;

        if (*word == '#')
            continue;

        if (!strcmp(word, "TITLE"))
            continue;

        if (!strcmp(word, "DOMAIN_MIN")) {
            //          puts("ignoring the domain minimum value directive\n");
            continue;
        }

        if (!strcmp(word, "DOMAIN_MAX")) {
            double x, y, z;
            if (sscanf(lineAsCstr+10, "%lf%lf%lf", &x, &y, &z) != 3) {
                throw("could not parse DOMAIN_MAX arguments\n");
            }

            if ((x != y) ||
                    (x != z)) {
                throw("can not deal with cubes with different values in domain max\n");
            }

            maxValue = x;
            continue;
        }

        if (!strcmp(word, "LUT_3D_SIZE")) {
            int sizeFromStr = 0;
            if (sscanf(lineAsCstr+11, "%d", &sizeFromStr) != 1) {
                throw("could not parse LUT_3D_SIZE argument\n");
            }

            initialiseLut((double) sizeFromStr, maxValue);
            dataCountdown = size * size * size;
            continue;
        }

        qDebug() << "unknown line: " <<  line.c_str() << "\n";
        throw  "unknown line";
    }
}

TableElement& Lut::get(int r, int g, int b) {
#ifdef QT_DEBUG
    return data.at(r).at(g).at(b); // includes error checking
#else
    return data[r][g][b];  // faster
#endif
}

void Lut::set(int r, int g, int b, const TableElement& value) {
    TableElement &te = data[r][g][b];
    te = value;
    te.assigned = true;
}

int Lut::getSize() {
    return size;
}

double Lut::getMaxValue() {
    return maxValue;
}

void Lut::setZero() {
    for (int r=0; r<size; r++)
        for (int g=0; g<size; g++)
            for (int b=0; b<size; b++) {
                data[r][g][b].r = 0;
                data[r][g][b].g = 0;
                data[r][g][b].b = 0;
                data[r][g][b].assigned = true;
            }
}

void Lut::setMax() {
    for (int r=0; r<size; r++)
        for (int g=0; g<size; g++)
            for (int b=0; b<size; b++) {
                data[r][g][b].r = maxValue;
                data[r][g][b].g = maxValue;
                data[r][g][b].b = maxValue;
            }
}

/* unsigned elements take on the value of their nearest assigned element.
   good to use the colours of a restricted palette */
/* basically "clamp to a palette. The palette of assigned elements in this lut" */
void Lut::nearest() {
    int assignedCount = 0;

    for (int r=0; r<size; r++) {
        for (int g=0; g<size; g++) {
            for (int b=0; b<size; b++)
                if (data[r][g][b].assigned)
                    assignedCount++;
        }
    }

    AssignedTableEntry *assignedList = new AssignedTableEntry[assignedCount];
    assignedCount = 0;

    for (int r=0; r<size; r++) {
        for (int g=0; g<size; g++) {
            for (int b=0; b<size; b++)
                if (data[r][g][b].assigned) {
                    assignedList[assignedCount].r = r;
                    assignedList[assignedCount].g = g;
                    assignedList[assignedCount++].b = b;
                }
        }
    }

    double diffr, diffg, diffb;
    AssignedTableEntry *currentAssignedTableEntry;
    double dist, shortestDistance;
    int indexOfShortestDistance = -1;

    //qDebug() << "assignedCount "<< assignedCount << "\n";


    for (int r=0; r<size; r++) {
        qDebug() << r << " of " << size << "\n";
        for (int g=0; g<size; g++) {
            for (int b=0; b<size; b++)
                if (!data[r][g][b].assigned) {
                    indexOfShortestDistance = -1;
                    for (int assignedIndex=0; assignedIndex<assignedCount; assignedIndex++) {
                        currentAssignedTableEntry = &assignedList[assignedIndex];
                        diffr = currentAssignedTableEntry->r - r;
                        diffg = currentAssignedTableEntry->g - g;
                        diffb = currentAssignedTableEntry->b - b;
                        dist = sqrt((double) (diffr*diffr + diffg*diffg + diffb*diffb));
                        if (indexOfShortestDistance == -1) {
                            indexOfShortestDistance = assignedIndex;
                            shortestDistance = dist;
                        } else if (dist < shortestDistance) {
                            indexOfShortestDistance = assignedIndex;
                            shortestDistance = dist;
                        }

                        currentAssignedTableEntry = &assignedList[indexOfShortestDistance];

                        data[r][g][b] = data[currentAssignedTableEntry->r][currentAssignedTableEntry->g][currentAssignedTableEntry->b];
                    }
                } // if assigned
        } // g
    } // r

    delete[] assignedList;
}

void Lut::print(bool as8bit) {

    for (int r=0; r<size; r++) {
        for (int g=0; g<size; g++) {
            for (int b=0; b<size; b++) {
                qDebug() << "Entry at " << r << "," << g << "," << b << ":\t";
                if (data[r][g][b].assigned)
                    if (as8bit)
                        qDebug() << "R " << ((int) data[r][g][b].r * 255.0) << "\tG " << ((int) data[r][g][b].g * 255.0) << "\tB " << ((int) data[r][g][b].b * 255.0) << "\tA " << "\n";
                    else
                        qDebug() << "R " << data[r][g][b].r << "\tG " << data[r][g][b].g << "\tB " << data[r][g][b].b << "\tA " << "\n";
                else
                    qDebug() << "unassigned\n";
            }
        }
    }
}

void Lut::saveCubeFile(string filename, string blockname, bool makeMaxEqualOne, bool sony) {
    ofstream cubeFile(filename.c_str());

    if (!cubeFile.is_open()) {
        throw("Can not write to file");
        return;
    }

    saveCubeFile(cubeFile, blockname, makeMaxEqualOne, sony);

    cubeFile.close();
}

void Lut::saveCubeFile(ofstream &cubeFile, string blockname, bool makeMaxEqualOne, bool sony) {
    if (sony) {
        makeMaxEqualOne = true;
        cubeFile << "# " << blockname << "\n\n";
        cubeFile << "TITLE \t\n";
    } else {
        cubeFile << "#\n";
        cubeFile << "# Generated by Andrew Begg's software Lut\n";
        cubeFile << "# (C) 2015 Andrew Begg - pub@gloomy.org\n";
        cubeFile << "#\n";
        cubeFile << "TITLE \"" << blockname << "\"\n";
        if (!makeMaxEqualOne) {
            cubeFile << "DOMAIN_MIN 0 0 0\n";
            cubeFile << "DOMAIN_MAX " << maxValue << " " << maxValue << " " << maxValue << "\n";
        }
    }

    cubeFile << "LUT_3D_SIZE " << size << "\n";

    if (sony)
        cubeFile << "\n";

    cubeFile << std::fixed;

    bool warningNotGiven = true;

    if (makeMaxEqualOne) {
        for (int b=0; b<size; b++)
            for (int g=0; g<size; g++)
                for (int r=0; r<size; r++) {
                    if (!data[r][g][b].assigned && warningNotGiven) {
                        qDebug() << "Writing a cube file with unassigned table entries\n";
                        warningNotGiven = false;
                    }
                    cubeFile
                            << (data[r][g][b].r / maxValue) << " "
                            << (data[r][g][b].g / maxValue) << " "
                            << (data[r][g][b].b / maxValue) << "\n";
                }
    } else
        for (int b=0; b<size; b++)
            for (int g=0; g<size; g++)
                for (int r=0; r<size; r++) {
                    if (!data[r][g][b].assigned && warningNotGiven) {
                        qDebug()  << "Writing a cube file with unassigned table entries\n";
                        warningNotGiven = false;
                    }
                    cubeFile << data[r][g][b].r << " " << data[r][g][b].g << " " << data[r][g][b].b << "\n";
                }
}

void Lut::saveAcvFile(string &ootFilename) {
    ofstream acvFile(ootFilename.c_str());

    if (!acvFile.is_open()) {
        throw("Can not write to file");
        return;
    }

    acvFile.put(0x00);
    acvFile.put(0x04); // version 4
    acvFile.put(0x00);
    acvFile.put(0x04); // 4 curves. 1 master then r, g & b

    acvFile.put(0x00);
    acvFile.put(0x02); // 1st curve. 2 sample points

    acvFile.put(0x00);
    acvFile.put(0x00); // after
    acvFile.put(0x00);
    acvFile.put(0x00); // before
    acvFile.put(0x00);
    acvFile.put(0xFF); // after
    acvFile.put(0x00);
    acvFile.put(0xFF); // before

    const int acvSamples = 18;
    const double expander = 1.0 / (double) (acvSamples-1);
    Pixel pixel;

    for (int ic=0; ic<3; ic++) {
        acvFile.put(0x00);
        acvFile.put(acvSamples); //  sample points count

        for (int ix=0; ix<acvSamples; ix++) {
            pixel.r = (double) ix * expander;
            pixel.g = pixel.r;
            pixel.b = pixel.r;
            apply(pixel);

            // after
            switch (ic) {
            case 0:
                acvFile.put(0x00);
                acvFile.put((char) (pixel.r * 255.0));
                break;
            case 1:
                acvFile.put(0x00);
                acvFile.put((char) (pixel.g * 255.0));
                break;
            case 2:
                acvFile.put(0x00);
                acvFile.put((char) (pixel.b * 255.0));
                break;
            }

            acvFile.put(0x00);
            acvFile.put((char) ((double) ix*expander*255.0)); // before
        }
    }

    acvFile.close();
}


// 0 <= along <= 1
void Lut::interpolatePixel(Pixel &left, Pixel &right, Pixel &answer, double along) {
    answer.r = left.r + (double) (right.r-left.r)*along;
    answer.g = left.g + (double) (right.g-left.g)*along;
    answer.b = left.b + (double) (right.b-left.b)*along;
}

// 0 <= r,g,b < size
inline void Lut::apply(Pixel &pixel, int r, int g, int b) {
    const TableElement &ve = get(r, g, b);

    // now 0 <= r,g,b <= maxValue
    // so correct the range to 1.0
    pixel.r = ve.r / maxValue;
    pixel.g = ve.g / maxValue;
    pixel.b =ve.b / maxValue;
}

// 0 <= pixel <= 1.0

void Lut::apply(Pixel& pixel, bool debug) {
    sizem1 = (double) size-1;

    // 0 <= requested colour <= sizem1
    requestedR = sizem1 * pixel.r;
    requestedG = sizem1 * pixel.g;
    requestedB = sizem1 * pixel.b;

    if (debug)
        printf("(%lf, %lf, %lf) => ", requestedR, requestedG, requestedB);

    // if the requested colour divids into size perfectly,
    // there's no need to do any interpolation
    fractionalPartR =  modf(requestedR, &integerPartR);
    fractionalPartG =  modf(requestedG, &integerPartG);
    fractionalPartB =  modf(requestedB, &integerPartB);

    if ((fractionalPartR == 0) &&
            (fractionalPartG == 0) &&
            (fractionalPartB == 0)) {
        apply(pixel, (int) integerPartR, (int) integerPartG, (int) integerPartB);
        if (debug)
            printf("(%lf, %lf, %lf)\n", pixel.r, pixel.g, pixel.b);
        return;
    }

    // the requested pixel is normally at a higher resolution than
    // the vector block
    // so the requested pixel is often inbetween vectors in the block.
    // firstly, get the colours at the corners of the cube
    // surrounding the requested pixel
    // lll stands for low red, low green and low blue

    apply(lll, (int) floor(requestedR), (int) floor(requestedG), (int) floor(requestedB));
    apply(llh, (int) floor(requestedR), (int) floor(requestedG), (int)  ceil(requestedB));
    apply(lhl, (int) floor(requestedR), (int)  ceil(requestedG), (int) floor(requestedB));
    apply(lhh, (int) floor(requestedR), (int)  ceil(requestedG), (int)  ceil(requestedB));
    apply(hll, (int)  ceil(requestedR), (int) floor(requestedG), (int) floor(requestedB));
    apply(hlh, (int)  ceil(requestedR), (int) floor(requestedG), (int)  ceil(requestedB));
    apply(hhl, (int)  ceil(requestedR), (int)  ceil(requestedG), (int) floor(requestedB));
    apply(hhh, (int)  ceil(requestedR), (int)  ceil(requestedG), (int)  ceil(requestedB));

    // think of the cube with a right handed coordinate system. X=red, Y=Green, Z=Blue (+ is into the screen)

    //               rgb  rgb  gb
    interpolatePixel(lll, hll, ll, fractionalPartR);
    interpolatePixel(lhl, hhl, hl, fractionalPartR);
    interpolatePixel(lhh, hhh, hh, fractionalPartR);
    interpolatePixel(llh, hlh, lh, fractionalPartR);

    //               gb  gb  b
    interpolatePixel(ll, hl, l, fractionalPartG);
    interpolatePixel(lh, hh, h, fractionalPartG);

    //               b  b  end result
    interpolatePixel(l, h, pixel, fractionalPartB);

    if (debug)
        printf("(%lf, %lf, %lf)\n", pixel.r, pixel.g, pixel.b);
} 

void Lut::identity() {
    TableElement te;

    double multiplier = maxValue / (double) (size-1);

    for (int r=0; r<size; r++)
        for (int g=0; g<size; g++)
            for (int b=0; b<size; b++) {
                te.r = (double) r * multiplier;
                te.g = (double) g * multiplier;
                te.b = (double) b * multiplier;
                set(r, g, b, te);
            }
}

void Lut::applyFunction(void (*func)(TableElement &, double)) {
    for (int r=0; r<size; r++)
        for (int g=0; g<size; g++)
            for (int b=0; b<size; b++) {
                TableElement &te = get(r, g, b);
                if (!te.assigned)
                    continue;

                (*func)(te, maxValue);
            }
}

bool Lut::isAssigned(int r, int g, int b) {
    TableElement &te = get(r, g, b);
    return te.assigned;
}
double Lut::maxColour(double a, double b, double c) {
    return ((a>b) && (a>c))? a :
                             (b>c)? b : c;
}

void Lut::loadInto(Lut &newLut) {
    double maxMultipler = newLut.getMaxValue() / getMaxValue();
    //    double sizeMultipler = (double) size / (double) newLut.getSize();

    int newSize = newLut.getSize();
    double newSizem1 = newLut.getSize()-1;
    TableElement te;
    Pixel pixel;

    for (int ir=0; ir<newSize; ir++)
        for (int ig=0; ig<newSize; ig++)
            for (int ib=0; ib<newSize; ib++) {
                pixel.r = (double) ir / newSizem1;
                pixel.g = (double) ig / newSizem1;
                pixel.b = (double) ib / newSizem1;

                apply(pixel);

                pixel.r *= maxMultipler;
                pixel.g *= maxMultipler;
                pixel.b *= maxMultipler;

                te.set(pixel);
                newLut.set(ir, ig, ib, te);
            }
}
