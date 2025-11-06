#ifndef MESH_H
#define MESH_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#pragma pack(push, 1) // stop compiler padding
typedef struct {
    float x, y, z;
} Vector;

typedef struct {
    Vector normal;
    Vector p1, p2, p3;
    unsigned short attribute_byte_count;
    float area;
} Facet;
#pragma pack(pop)

typedef struct {
    char header[80];
    unsigned int numTriangles;
    Facet* facets;
} Stl;

Stl* read_stl(const char *path);
void free_stl(Stl* stl);
Stl* copy_stl(Stl* stl);

#endif