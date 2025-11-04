#include "analysis.h"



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