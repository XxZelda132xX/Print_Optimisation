#include "geometry.h"

void offset_vertex(Vector* v, Vector offset) {
    v->x -= offset.x;
    v->y -= offset.y;
    v->z -= offset.z;
}

Vector geo_centroid(Stl* stl) {
    Vector centroid = {0, 0, 0};
    unsigned int f;
    
    for (f = 0; f < stl->numTriangles; f++) {
        centroid.x += stl->facets[f].p1.x + stl->facets[f].p2.x + stl->facets[f].p3.x;
        centroid.y += stl->facets[f].p1.y + stl->facets[f].p2.y + stl->facets[f].p3.y;
        centroid.z += stl->facets[f].p1.z + stl->facets[f].p2.z + stl->facets[f].p3.z;
    }
    
    centroid.x /= (stl->numTriangles * 3);
    centroid.y /= (stl->numTriangles * 3);
    centroid.z /= (stl->numTriangles * 3);
    
    return centroid;
}

float get_min_z(Stl* stl) {
    float min_z = stl->facets[0].p1.z;

    for (unsigned int f = 0; f < stl->numTriangles; f++) {
        if (min_z > stl->facets[f].p1.z) {min_z = stl->facets[f].p1.z;} 
        if (min_z > stl->facets[f].p2.z) {min_z = stl->facets[f].p2.z;}
        if (min_z > stl->facets[f].p3.z) {min_z = stl->facets[f].p3.z;}
    }

    return min_z;
}

void center_stl(Stl* stl) {
    Facet* fct;
    unsigned int f;

    Vector centroid = geo_centroid(stl);
    float min_z = get_min_z(stl);
    Vector offset = {centroid.x, centroid.y, min_z};

    for (f=0; f<stl->numTriangles; f++) {
        fct = &stl->facets[f];
        offset_vertex(&fct->p1, offset);
        offset_vertex(&fct->p2, offset);
        offset_vertex(&fct->p3, offset);
    }
}

/* Function Calculates the Surface Area of a Facet */
float fct_surface_area(Facet *fct) {
    Vector sd1, sd2, x_prod;
    float area;
    /* get first side vector */
    sd1.x = fct->p2.x - fct->p1.x;
    sd1.y = fct->p2.y - fct->p1.y;
    sd1.z = fct->p2.z - fct->p1.z;
    /* get second side vector */
    sd2.x = fct->p3.x - fct->p1.x;
    sd2.y = fct->p3.y - fct->p1.y;
    sd2.z = fct->p3.z - fct->p1.z;
    /* cross product of side vectors */
    x_prod.x = sd1.y * sd2.z - sd1.z * sd2.y;
    x_prod.y = sd1.z * sd2.x - sd1.x * sd2.z;
    x_prod.z = sd1.x * sd2.y - sd1.y * sd2.x;
    /* area formula */
    area = 0.5*sqrt(x_prod.x*x_prod.x + x_prod.y*x_prod.y + x_prod.z*x_prod.z);
    return area;
}

Vector rotate_vector(Vector v, float angle_deg, char axis) {
    Vector result;
    float rad = angle_deg*PI/180.0;
    float c = cos(rad);
    float s = sin(rad);

    switch (axis) {
        case 'x':
            result.x = v.x;
            result.y = v.y * c - v.z * s;
            result.z = v.y * s + v.z * c;
            break;
        case 'y':
            result.x =  v.x * c - v.z * s;
            result.y =  v.y;
            result.z =  v.x * s + v.z * c;
            break;
        case 'z':
            result.x = v.x * c - v.y * s;
            result.y = v.x * s + v.y * c;
            result.z = v.z;
            break;
        default:
            printf("unknown axis %c in rotate_vector()", axis);
            break;
    }
    return result;
}

void rotate_stl(Stl* stl, Vector rotation) {
    for (unsigned int f=0; f<stl->numTriangles; f++) {
        Facet* fct = &stl->facets[f];

        fct-> p1 = rotate_vector(fct->p1, rotation.x, 'x');
        fct-> p1 = rotate_vector(fct->p1, rotation.y, 'y');
        fct-> p1 = rotate_vector(fct->p1, rotation.z, 'z');

        fct-> p2 = rotate_vector(fct->p2, rotation.x, 'x');
        fct-> p2 = rotate_vector(fct->p2, rotation.y, 'y');
        fct-> p2 = rotate_vector(fct->p2, rotation.z, 'z');

        fct-> p3 = rotate_vector(fct->p3, rotation.x, 'x');
        fct-> p3 = rotate_vector(fct->p3, rotation.y, 'y');
        fct-> p3 = rotate_vector(fct->p3, rotation.z, 'z');

        fct-> normal = rotate_vector(fct->normal, rotation.x, 'x');
        fct-> normal = rotate_vector(fct->normal, rotation.y, 'y');
        fct-> normal = rotate_vector(fct->normal, rotation.z, 'z');
    }
}

void initGeomData(GeomData* data, const Stl* stl) {}

void updateGeomData(GeomData* data, const Stl* stl) {

    float xmax = stl->facets[0].p1.x;
    float xmin = stl->facets[0].p1.x;
    float ymax = stl->facets[0].p1.y;
    float ymin = stl->facets[0].p1.y;
    float zmax = stl->facets[0].p1.z;
    float zmin = stl->facets[0].p1.z;

    for (int i = 0; i<stl->numTriangles; i++) {

    }
}