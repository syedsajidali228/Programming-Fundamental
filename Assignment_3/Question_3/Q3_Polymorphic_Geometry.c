// Name: Syed Sajid Ali
// Section: BAI-1A
// Assignment: 3
// Question: Q3 - POLYMORPHIC GEOMETRY ENGINE

#include <stdio.h>
#include <stdlib.h>
#include <math.h>

typedef struct
{
    int type;
    float x;
    float y;
} Dot;

typedef struct
{
    int type;
    float x1, y1;
    float x2, y2;
} Line;

typedef struct
{
    int type;
    float x1, y1;
    float x2, y2;
    float x3, y3;
} Triangle;

typedef struct
{
    int type;
    float x;
    float y;
    float side;
} Square;

typedef struct
{
    int type;
    float x;
    float y;
    float width;
    float height;
} Rectangle;

float calculateProperty(void *shape_pointer, int property_type)
{
    if (shape_pointer == NULL)
    {
        return -1;
    }

    int type = *(int *)shape_pointer;

    switch (type)
    {
        case 0:
        {
            Dot *dot = (Dot *)shape_pointer;
            if (property_type == 2)
            {
                return sqrt(dot->x * dot->x + dot->y * dot->y);
            }
            return -1;
        }
        case 1:
        {
            Line *line = (Line *)shape_pointer;
            if (property_type == 1)
            {
                float dx = line->x2 - line->x1;
                float dy = line->y2 - line->y1;
                return sqrt(dx * dx + dy * dy);
            }
            return -1;
        }
        case 2:
        {
            Triangle *triangle = (Triangle *)shape_pointer;
            if (property_type == 0)
            {
                float area = 0.5f * fabs(
                    triangle->x1 * (triangle->y2 - triangle->y3) +
                    triangle->x2 * (triangle->y3 - triangle->y1) +
                    triangle->x3 * (triangle->y1 - triangle->y2)
                );
                return area;
            }
            if (property_type == 1)
            {
                float side_ab = sqrt((triangle->x2 - triangle->x1) * (triangle->x2 - triangle->x1) +
                                     (triangle->y2 - triangle->y1) * (triangle->y2 - triangle->y1));
                float side_bc = sqrt((triangle->x3 - triangle->x2) * (triangle->x3 - triangle->x2) +
                                     (triangle->y3 - triangle->y2) * (triangle->y3 - triangle->y2));
                float side_ca = sqrt((triangle->x1 - triangle->x3) * (triangle->x1 - triangle->x3) +
                                     (triangle->y1 - triangle->y3) * (triangle->y1 - triangle->y3));
                return side_ab + side_bc + side_ca;
            }
            return -1;
        }
        case 3:
        {
            Square *square = (Square *)shape_pointer;
            if (property_type == 0)
            {
                return square->side * square->side;
            }
            if (property_type == 1)
            {
                return 4 * square->side;
            }
            return -1;
        }
        case 4:
        {
            Rectangle *rectangle = (Rectangle *)shape_pointer;
            if (property_type == 0)
            {
                return rectangle->width * rectangle->height;
            }
            if (property_type == 1)
            {
                return 2 * (rectangle->width + rectangle->height);
            }
            return -1;
        }
        default:
            return -1;
    }
}

int main(void)
{
    void *shapes[5];

    Dot *dot = (Dot *)malloc(sizeof(Dot));
    dot->type = 0;
    dot->x = 3;
    dot->y = 4;

    Line *line = (Line *)malloc(sizeof(Line));
    line->type = 1;
    line->x1 = 0;
    line->y1 = 0;
    line->x2 = 3;
    line->y2 = 4;

    Triangle *triangle = (Triangle *)malloc(sizeof(Triangle));
    triangle->type = 2;
    triangle->x1 = 0;
    triangle->y1 = 0;
    triangle->x2 = 4;
    triangle->y2 = 0;
    triangle->x3 = 0;
    triangle->y3 = 3;

    Square *square = (Square *)malloc(sizeof(Square));
    square->type = 3;
    square->x = 0;
    square->y = 0;
    square->side = 5;

    Rectangle *rectangle = (Rectangle *)malloc(sizeof(Rectangle));
    rectangle->type = 4;
    rectangle->x = 0;
    rectangle->y = 0;
    rectangle->width = 4;
    rectangle->height = 6;

    shapes[0] = dot;
    shapes[1] = line;
    shapes[2] = triangle;
    shapes[3] = square;
    shapes[4] = rectangle;

    printf("Dot distance: %f\n", calculateProperty(shapes[0], 2));
    printf("Line length: %f\n", calculateProperty(shapes[1], 1));
    printf("Triangle area: %f\n", calculateProperty(shapes[2], 0));
    printf("Triangle perimeter: %f\n", calculateProperty(shapes[2], 1));
    printf("Square area: %f\n", calculateProperty(shapes[3], 0));
    printf("Square perimeter: %f\n", calculateProperty(shapes[3], 1));
    printf("Rectangle area: %f\n", calculateProperty(shapes[4], 0));
    printf("Rectangle perimeter: %f\n", calculateProperty(shapes[4], 1));

    free(dot);
    free(line);
    free(triangle);
    free(square);
    free(rectangle);

    return 0;
}
