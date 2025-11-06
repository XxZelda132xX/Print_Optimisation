#ifndef GEOMETRY_H
#define GEOMETRY_H

#include <stdlib.h>
#include <math.h>

#include "mesh.h"
#include "utils.h"

typedef struct {
    float surfaceArea;
    float centroid;
    float xmax, xmin, ymax, ymin, zmax, zmin;
} GeomData;

void offset_vertex(Vector* v, Vector offset);
Vector geo_centroid(Stl* stl);
float get_min_z(Stl* stl);
void center_stl(Stl* stl);
float fct_surface_area(Facet *fct);
Vector rotate_vector(Vector v, float angle_deg, char axis);
void rotate_stl(Stl* stl, Vector rotation);

#endif