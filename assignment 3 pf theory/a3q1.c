#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Shape Type Tags
enum ShapeType {
    TYPE_DOT = 0,
    TYPE_LINE = 1,
    TYPE_TRIANGLE = 2,
    TYPE_SQUARE = 3,
    TYPE_RECTANGLE = 4
};

// Property Type Tags
enum PropertyType {
    PROP_AREA = 0,
    PROP_PERIMETER = 1, // Also represents Length for Line
    PROP_DISTANCE = 2   // Distance from Origin (0,0)
};

// Struct Definitions (all start with int type)
struct Dot {
    int type;
    float x, y;
};

struct Line {
    int type;
    float x1, y1, x2, y2;
};

struct Triangle {
    int type;
    float x1, y1, x2, y2, x3, y3;
};

struct Square {
    int type;
    float x, y, side;
};

struct Rectangle {
    int type;
    float x, y, width, height;
};

// Helper: Euclidean distance between two points
float dist(float x1, float y1, float x2, float y2) {
    return sqrtf((x2 - x1) * (x2 - x1) + (y2 - y1) * (y2 - y1));
}

// Generic Polymorphic Property Calculator
float calculateProperty(void *shapePtr, int propertyType) {
    if (shapePtr == NULL) return 0.0f;

    // Inspect the common first attribute: int type
    int shapeType = *(int *)shapePtr;

    switch (shapeType) {
        case TYPE_DOT: {
            struct Dot *d = (struct Dot *)shapePtr;
            if (propertyType == PROP_AREA) return 0.0f;
            if (propertyType == PROP_PERIMETER) return 0.0f;
            if (propertyType == PROP_DISTANCE) return dist(0.0f, 0.0f, d->x, d->y);
            break;
        }

        case TYPE_LINE: {
            struct Line *l = (struct Line *)shapePtr;
            if (propertyType == PROP_AREA) return 0.0f;
            if (propertyType == PROP_PERIMETER) return dist(l->x1, l->y1, l->x2, l->y2);
            if (propertyType == PROP_DISTANCE) {
                // Distance from origin to midpoint of the line
                float midX = (l->x1 + l->x2) / 2.0f;
                float midY = (l->y1 + l->y2) / 2.0f;
                return dist(0.0f, 0.0f, midX, midY);
            }
            break;
        }

        case TYPE_TRIANGLE: {
            struct Triangle *t = (struct Triangle *)shapePtr;
            if (propertyType == PROP_AREA) {
                // Shoelace / coordinate area formula
                return 0.5f * fabsf(t->x1 * (t->y2 - t->y3) +
                                    t->x2 * (t->y3 - t->y1) +
                                    t->x3 * (t->y1 - t->y2));
            }
            if (propertyType == PROP_PERIMETER) {
                float a = dist(t->x1, t->y1, t->x2, t->y2);
                float b = dist(t->x2, t->y2, t->x3, t->y3);
                float c = dist(t->x3, t->y3, t->x1, t->y1);
                return a + b + c;
            }
            if (propertyType == PROP_DISTANCE) {
                // Distance from origin to centroid
                float cx = (t->x1 + t->x2 + t->x3) / 3.0f;
                float cy = (t->y1 + t->y2 + t->y3) / 3.0f;
                return dist(0.0f, 0.0f, cx, cy);
            }
            break;
        }

        case TYPE_SQUARE: {
            struct Square *s = (struct Square *)shapePtr;
            if (propertyType == PROP_AREA) return s->side * s->side;
            if (propertyType == PROP_PERIMETER) return 4.0f * s->side;
            if (propertyType == PROP_DISTANCE) return dist(0.0f, 0.0f, s->x, s->y);
            break;
        }

        case TYPE_RECTANGLE: {
            struct Rectangle *r = (struct Rectangle *)shapePtr;
            if (propertyType == PROP_AREA) return r->width * r->height;
            if (propertyType == PROP_PERIMETER) return 2.0f * (r->width + r->height);
            if (propertyType == PROP_DISTANCE) return dist(0.0f, 0.0f, r->x, r->y);
            break;
        }

        default:
            fprintf(stderr, "Unknown shape type: %d\n", shapeType);
            return -1.0f;
    }

    return -1.0f; // Invalid propertyType
}

int main() {
    int count = 5;
    void **shapes = (void **)malloc(count * sizeof(void *));
    if (shapes == NULL) return EXIT_FAILURE;

    // 1. Dynamically allocate Dot (type 0)
    struct Dot *d = (struct Dot *)malloc(sizeof(struct Dot));
    *d = (struct Dot){TYPE_DOT, 3.0f, 4.0f};
    shapes[0] = d;

    // 2. Dynamically allocate Line (type 1)
    struct Line *l = (struct Line *)malloc(sizeof(struct Line));
    *l = (struct Line){TYPE_LINE, 0.0f, 0.0f, 6.0f, 8.0f};
    shapes[1] = l;

    // 3. Dynamically allocate Triangle (type 2)
    struct Triangle *t = (struct Triangle *)malloc(sizeof(struct Triangle));
    *t = (struct Triangle){TYPE_TRIANGLE, 0.0f, 0.0f, 4.0f, 0.0f, 0.0f, 3.0f};
    shapes[2] = t;

    // 4. Dynamically allocate Square (type 3)
    struct Square *s = (struct Square *)malloc(sizeof(struct Square));
    *s = (struct Square){TYPE_SQUARE, 1.0f, 1.0f, 5.0f};
    shapes[3] = s;

    // 5. Dynamically allocate Rectangle (type 4)
    struct Rectangle *r = (struct Rectangle *)malloc(sizeof(struct Rectangle));
    *r = (struct Rectangle){TYPE_RECTANGLE, 2.0f, 3.0f, 4.0f, 6.0f};
    shapes[4] = r;

    const char *shapeNames[] = {"Dot", "Line", "Triangle", "Square", "Rectangle"};

    // Polymorphic iteration over void* array
    printf("%-12s | %-10s | %-15s | %-18s\n",
           "Shape", "Area", "Perimeter/Len", "Dist from Origin");
    printf("-----------------------------------------------------------------\n");

    for (int i = 0; i < count; i++) {
        int typeTag = *(int *)shapes[i];
        float area = calculateProperty(shapes[i], PROP_AREA);
        float perim = calculateProperty(shapes[i], PROP_PERIMETER);
        float originDist = calculateProperty(shapes[i], PROP_DISTANCE);

        printf("%-12s | %-10.2f | %-15.2f | %-18.2f\n",
               shapeNames[typeTag], area, perim, originDist);
    }

    // Free all dynamically allocated shapes and the pointer array
    for (int i = 0; i < count; i++) {
        free(shapes[i]);
    }
    free(shapes);

    return EXIT_SUCCESS;
}
