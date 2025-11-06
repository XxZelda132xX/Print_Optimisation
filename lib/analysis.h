#ifndef ANALYSIS_H
#define ANALYSIS_H

#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#include "mesh.h"
#include "geometry.h"
#include "utils.h"

int check_overhang(Facet *fct, float angle_deg);
int check_buildplate(Facet *fct, float tol);
float overhang_area(Stl* stl, float angle, float lay_h);
Vector optimal_rotation(Stl* stl, float increment_deg, float overhang_deg, float layerh);



#endif