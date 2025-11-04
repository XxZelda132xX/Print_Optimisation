#include "utils.h"

void print_facet(Facet* fct, float area) {
    printf("facet: sa=%f p1=(%f,%f,%f) p2=(%f,%f,%f) p3=(%f,%f,%f)\n",
                area,
                fct->p1.x, fct->p1.y, fct->p1.z,
                fct->p2.x, fct->p2.y, fct->p2.z,
                fct->p3.x, fct->p3.y, fct->p3.z);
}