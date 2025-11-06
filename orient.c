#include "orient.h"

#define STL_PATH "models/helmet_face.stl"
#define LAYER_TOL 0.2f
#define OVERHANG_TOL 30.0f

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



