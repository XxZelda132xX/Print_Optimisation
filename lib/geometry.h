#ifndef GEOMETRY_H
#define GEOMETRY_H

#include "mesh.h"
#include "utils.h"

typedef struct {
    float x_min, x_max, y_min, y_max, z_min, z_max, centroid;
} GeomData;

void offset_vertex(Vector* v, Vector offset);
Vector geo_centroid(Stl* stl);
float get_min_z(Stl* stl);
void center_stl(Stl* stl);
float fct_surface_area(Facet *fct);
Vector rotate_vector(Vector v, float angle_deg, char axis);
void rotate_stl(Stl* stl, Vector rotation);

#endif