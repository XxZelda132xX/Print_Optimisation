#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>

#include "lib/mesh.h"
#include "lib/geometry.h"


#ifndef isnan
#define isnan(x) ((x) != (x))
#endif

#define STL_PATH "models/helmet_face.stl"
#define PI 3.14159265358979323846
#define LAYER_TOL 0.2f
#define OVERHANG_TOL 30.0f

#pragma pack(push, 1) // stop compiler padding
typedef struct {
    float x, y, z;
} Vector;

typedef struct {
    Vector normal;
    Vector p1, p2, p3;
    unsigned short attribute_byte_count;
} Facet;
#pragma pack(pop)

typedef struct {
    char header[80];
    unsigned int numTriangles;
    Facet* facets;
} Stl;

/* Function Reads STL and Makes STL Struct */
Stl* read_stl(const char *path) {
    FILE* f;
    Stl* stl;

    stl = (Stl*)malloc(sizeof(Stl));
    if (!stl) {
        printf("Malloc failed for stl\n");
        return NULL;
    }

    f = fopen(path, "rb");
    if (!f) {
        perror("Error opening file");
        return NULL;
    }

    fread(stl->header, 1, 80, f);
    fread(&stl->numTriangles, 4, 1, f);

    stl->facets = malloc(stl->numTriangles * sizeof(Facet));
    if (!stl->facets) {
        printf("Malloc failed for facets\n");
        fclose(f);
        return NULL;
    }

    fread(stl->facets, sizeof(Facet), stl->numTriangles, f);
    fclose(f);
    return stl;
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

void offset_vertex(Vector* v, Vector offset) {
    v->x -= offset.x;
    v->y -= offset.y;
    v->z -= offset.z;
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

void free_stl(Stl* stl) {
    free(stl->facets);
    free(stl);
}

/* Function Checks if a Facet is Past an Overhang Angle*/
int check_overhang(Facet *fct, float angle_deg) {
    float z_threshold = (float)cos(angle_deg * PI / 180.0);
    return (fct->normal.z < 0.0f && -fct->normal.z > z_threshold);
}

/* Function Checks if Facet is Flat on Buildplate */
int check_buildplate(Facet *fct, float tol) {
    if (fct->p1.z < tol && fct->p2.z < tol && fct->p3.z < tol) {
        return 1;
    }
    return 0;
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

void print_facet(Facet* fct, float area) {
    printf("facet: sa=%f p1=(%f,%f,%f) p2=(%f,%f,%f) p3=(%f,%f,%f)\n",
                area,
                fct->p1.x, fct->p1.y, fct->p1.z,
                fct->p2.x, fct->p2.y, fct->p2.z,
                fct->p3.x, fct->p3.y, fct->p3.z);
}

float overhang_area(Stl* stl, float angle, float lay_h) {
    unsigned int f;
    float area = 0;
    Facet* fct;

    for (f=0; f<stl->numTriangles; f++) {
        fct = &stl->facets[f];

        if (check_overhang(fct, angle) && !check_buildplate(fct, lay_h)) {
            area += fct_surface_area(fct);;
        }
    }
    return area;
}

Stl* copy_stl(Stl* stl) {
    Stl* copy = malloc(sizeof(Stl));
    if (!copy) {
        printf("Malloc failed for copy stl\n");
        return NULL;
    }

    memcpy(copy->header, stl->header, 80);
    copy->numTriangles = stl->numTriangles;
    

    copy->facets = malloc(sizeof(Facet) * stl->numTriangles);
    if (!copy->facets) {
        printf("Malloc failed for copy facets\n");
        free(copy);
        return NULL;
    }
    memcpy(copy->facets, stl->facets, sizeof(Facet) * stl->numTriangles);

    return copy;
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

Vector optimal_rotation(Stl* stl, float increment_deg, float overhang_deg, float layerh) {
    Vector opt_rotation = {0, 0, 0};
    float min_overhang, overhang;

    Stl* temp = copy_stl(stl);
    if (!temp) {
        printf("Failed to allocate temp STL\n");
        return opt_rotation;
    }

    // baseline
    min_overhang = overhang_area(stl, overhang_deg, layerh);
    int steps = (int)(180.0f / increment_deg);

    for (int i = 0; i <= steps; i++) {
        float x = i*increment_deg;

        for (int j = 0; j <= steps; j++) {
            float y = j * increment_deg;
            memcpy(temp->facets, stl->facets, sizeof(Facet) * stl->numTriangles);
            Vector rotation = {x, y, 0};
            rotate_stl(temp, rotation);
            center_stl(temp);
            overhang = overhang_area(temp, overhang_deg, layerh);

            if (overhang < min_overhang) {
                min_overhang = overhang;
                opt_rotation = rotation;
            }
        }
    }

    free_stl(temp);
    return opt_rotation;
}

int main(void) {
    clock_t start, end;
    double cpu_time_used;
    Stl *model;
    float ohArea, min_z;
    Vector centroid;


    start = clock();

    model = read_stl(STL_PATH);
    printf("Read %u triangles from STL file.\n", model->numTriangles);

    
    centroid = geo_centroid(model);
    min_z = get_min_z(model);
    printf("[pre] centroid is %.2f %.2f %.2f\n min_z is %.2f\n", centroid.x, centroid.y, centroid.z, min_z);
    center_stl(model);
    centroid = geo_centroid(model);
    min_z = get_min_z(model);
    printf("[post] centroid is %.2f %.2f %.2f\n min_z is %.2f\n", centroid.x, centroid.y, centroid.z, min_z);

    ohArea = overhang_area(model, OVERHANG_TOL, LAYER_TOL);
    printf("Total Overhang Area: %f\n", ohArea);

    printf("===Starting Optimisation===\n");
    Vector rotation = optimal_rotation(model, 10, OVERHANG_TOL, LAYER_TOL);
    printf("optimal rotation: %f %f %f\n", rotation.x, rotation.y, rotation.z);
    rotate_stl(model, rotation);
    printf("optimised overhang area: %f\n", overhang_area(model, OVERHANG_TOL, LAYER_TOL));

    end = clock();
    cpu_time_used = ((double)(end - start)) / CLOCKS_PER_SEC;
    printf("Time taken: %.6f seconds\n", cpu_time_used);

    free_stl(model);
    return 0;
}



