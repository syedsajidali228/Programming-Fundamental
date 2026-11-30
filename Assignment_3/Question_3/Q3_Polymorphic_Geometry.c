// Name: Syed Sajid Ali
// Section: BAI-1A
// Assignment: 3
// Question: 3

#include <stdio.h>
#include <stdlib.h>
#include <math.h>

typedef struct {
    int type;
    float x;
    float y;
} Dot;

typedef struct {
    int type;
    float x1;
    float y1;
    float x2;
    float y2;
} Line;

typedef struct {
    int type;
    float x1;
    float y1;
    float x2;
    float y2;
    float x3;
    float y3;
} Triangle;

typedef struct {
    int type;
    float x;
    float y;
    float side;
} Square;

typedef struct {
    int type;
    float x;
    float y;
    float width;
    float height;
} Rectangle;

// now below code use for find length between two points :
float findLen(float x1, float y1, float x2, float y2) {
    float dx = x2 - x1;
    float dy = y2 - y1;

    return sqrt(dx * dx + dy * dy);
}

// now below code use for find property of any shape :
float calculateProperty(void *shapePtr, int propertyType) {
    int shape_type;

    if (shapePtr == NULL)
        return -1;

    shape_type = *(int *)shapePtr;

    switch (shape_type) {

// now below code use for dot distance from zero :
    case 0: {
        Dot *dot = (Dot *)shapePtr;
        if (propertyType == 2)
            return sqrt(dot->x * dot->x + dot->y * dot->y);
        break;
    }

// now below code use for line length :
    case 1: {
        Line *line = (Line *)shapePtr;
        if (propertyType == 1)
            return findLen(line->x1, line->y1, line->x2, line->y2);
        break;
    }

// now below code use for triangle area and perimeter :
    case 2: {
        Triangle *tri = (Triangle *)shapePtr;
        if (propertyType == 0) {
            return (float)fabs(tri->x1 * (tri->y2 - tri->y3) +
                               tri->x2 * (tri->y3 - tri->y1) +
                               tri->x3 * (tri->y1 - tri->y2)) / 2.0f;
        }
        if (propertyType == 1) {
            return findLen(tri->x1, tri->y1, tri->x2, tri->y2) +
                   findLen(tri->x2, tri->y2, tri->x3, tri->y3) +
                   findLen(tri->x3, tri->y3, tri->x1, tri->y1);
        }
        break;
    }

// now below code use for square area and perimeter :
    case 3: {
        Square *sq = (Square *)shapePtr;
        if (propertyType == 0)
            return sq->side * sq->side;
        if (propertyType == 1)
            return 4 * sq->side;
        if (propertyType == 2)
            return sqrt(sq->x * sq->x + sq->y * sq->y);
        break;
    }

// now below code use for rectangle area and perimeter :
    case 4: {
        Rectangle *rect = (Rectangle *)shapePtr;
        if (propertyType == 0)
            return rect->width * rect->height;
        if (propertyType == 1)
            return 2 * (rect->width + rect->height);
        if (propertyType == 2)
            return sqrt(rect->x * rect->x + rect->y * rect->y);
        break;
    }
    }

    return -1;
}

// now below code use for start main work of shapes :
int main(int argc, char **argv) {
    void *shapes[5];
    Dot *dot;
    Line *line;
    Triangle *tri;
    Square *sq;
    Rectangle *rect;
    int test = 1;

// now below code use for choose test one or test two :
    if (argc > 1)
        test = atoi(argv[1]);

    if (test != 1 && test != 2) {
        printf("Use test 1 or 2\n");
        return 1;
    }

// now below code use for give memory to every shape :
    dot = (Dot *)malloc(sizeof(Dot));
    line = (Line *)malloc(sizeof(Line));
    tri = (Triangle *)malloc(sizeof(Triangle));
    sq = (Square *)malloc(sizeof(Square));
    rect = (Rectangle *)malloc(sizeof(Rectangle));

    if (dot == NULL || line == NULL || tri == NULL || sq == NULL || rect == NULL) {
        printf("Memory allocation failed\n");
        free(dot);
        free(line);
        free(tri);
        free(sq);
        free(rect);
        return 1;
    }

// now below code use for put values for first test :
    if (test == 1) {
        dot->type = 0;
        dot->x = 3;
        dot->y = 4;

        line->type = 1;
        line->x1 = 0;
        line->y1 = 0;
        line->x2 = 3;
        line->y2 = 4;

        tri->type = 2;
        tri->x1 = 0;
        tri->y1 = 0;
        tri->x2 = 4;
        tri->y2 = 0;
        tri->x3 = 0;
        tri->y3 = 3;

        sq->type = 3;
        sq->x = 0;
        sq->y = 0;
        sq->side = 5;

        rect->type = 4;
        rect->x = 0;
        rect->y = 0;
        rect->width = 4;
        rect->height = 6;
    } else {

// now below code use for put values for second test :
        dot->type = 0;
        dot->x = -6;
        dot->y = 8;

        line->type = 1;
        line->x1 = 2;
        line->y1 = 3;
        line->x2 = 8;
        line->y2 = 11;

        tri->type = 2;
        tri->x1 = 1;
        tri->y1 = 1;
        tri->x2 = 5;
        tri->y2 = 1;
        tri->x3 = 1;
        tri->y3 = 4;

        sq->type = 3;
        sq->x = 2;
        sq->y = 3;
        sq->side = 7.5f;

        rect->type = 4;
        rect->x = -2;
        rect->y = 5;
        rect->width = 10;
        rect->height = 2.5f;
    }

// now below code use for store shapes in void pointer list :
    shapes[0] = dot;
    shapes[1] = line;
    shapes[2] = tri;
    shapes[3] = sq;
    shapes[4] = rect;

// now below code use for print all shape properties :
    printf("Dot distance from origin: %.2f\n", calculateProperty(shapes[0], 2));
    printf("Line length: %.2f\n", calculateProperty(shapes[1], 1));
    printf("Triangle area: %.2f\n", calculateProperty(shapes[2], 0));
    printf("Triangle perimeter: %.2f\n", calculateProperty(shapes[2], 1));
    printf("Square area: %.2f\n", calculateProperty(shapes[3], 0));
    printf("Square perimeter: %.2f\n", calculateProperty(shapes[3], 1));
    printf("Square distance from origin: %.2f\n", calculateProperty(shapes[3], 2));
    printf("Rectangle area: %.2f\n", calculateProperty(shapes[4], 0));
    printf("Rectangle perimeter: %.2f\n", calculateProperty(shapes[4], 1));
    printf("Rectangle distance from origin: %.2f\n", calculateProperty(shapes[4], 2));

// now below code use for free all shapes before finish :
    free(dot);
    free(line);
    free(tri);
    free(sq);
    free(rect);
    return 0;
}
