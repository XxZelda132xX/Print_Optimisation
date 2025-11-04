#include "mesh.h"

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

void free_stl(Stl* stl) {
    free(stl->facets);
    free(stl);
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