// Name: Syed Sajid Ali
// Section: BAI-1A
// Assignment: 3
// Question: Q7 - GEOMETRIC CONVEX HULL ENGINE

#include <stdio.h>
#include <stdlib.h>
#include <math.h>

typedef struct
{
    int type;
    double x;
    double y;
} Dot;

typedef struct
{
    int type;
    double x1, y1;
    double x2, y2;
} Line;

double calculateProperty(void *shape_pointer, int property_type)
{
    if (shape_pointer == NULL)
    {
        return -1;
    }

    int type = *(int *)shape_pointer;

    if (type == 1)
    {
        Line *line = (Line *)shape_pointer;
        if (property_type == 1)
        {
            double dx = line->x2 - line->x1;
            double dy = line->y2 - line->y1;
            return sqrt(dx * dx + dy * dy);
        }
    }

    return -1;
}

int compare_points(const void *a, const void *b)
{
    const Dot *point_a = (const Dot *)a;
    const Dot *point_b = (const Dot *)b;

    if (point_a->x < point_b->x)
    {
        return -1;
    }
    if (point_a->x > point_b->x)
    {
        return 1;
    }
    if (point_a->y < point_b->y)
    {
        return -1;
    }
    if (point_a->y > point_b->y)
    {
        return 1;
    }
    return 0;
}

double cross_product(Dot a, Dot b, Dot c)
{
    return (b.x - a.x) * (c.y - a.y) - (b.y - a.y) * (c.x - a.x);
}

Line *computeConvexHull(const Dot *points, int n, int *hull_edge_count)
{
    if (n <= 1)
    {
        *hull_edge_count = 0;
        return NULL;
    }

    Dot *sorted_points = (Dot *)malloc(n * sizeof(Dot));
    for (int i = 0; i < n; i++)
    {
        sorted_points[i] = points[i];
    }

    qsort(sorted_points, n, sizeof(Dot), compare_points);

    Dot *lower_hull = (Dot *)malloc(n * sizeof(Dot));
    int lower_count = 0;

    for (int i = 0; i < n; i++)
    {
        while (lower_count >= 2 && cross_product(lower_hull[lower_count - 2], lower_hull[lower_count - 1], sorted_points[i]) <= 0)
        {
            lower_count--;
        }
        lower_hull[lower_count] = sorted_points[i];
        lower_count++;
    }

    Dot *upper_hull = (Dot *)malloc(n * sizeof(Dot));
    int upper_count = 0;

    for (int i = n - 1; i >= 0; i--)
    {
        while (upper_count >= 2 && cross_product(upper_hull[upper_count - 2], upper_hull[upper_count - 1], sorted_points[i]) <= 0)
        {
            upper_count--;
        }
        upper_hull[upper_count] = sorted_points[i];
        upper_count++;
    }

    int hull_point_count = lower_count + upper_count - 2;
    Dot *hull_points = (Dot *)malloc(hull_point_count * sizeof(Dot));

    for (int i = 0; i < lower_count - 1; i++)
    {
        hull_points[i] = lower_hull[i];
    }
    for (int i = 0; i < upper_count - 1; i++)
    {
        hull_points[lower_count - 1 + i] = upper_hull[i];
    }

    int edge_count = hull_point_count;
    Line *hull_edges = (Line *)malloc(edge_count * sizeof(Line));

    for (int i = 0; i < edge_count; i++)
    {
        hull_edges[i].type = 1;
        hull_edges[i].x1 = hull_points[i].x;
        hull_edges[i].y1 = hull_points[i].y;
        hull_edges[i].x2 = hull_points[(i + 1) % hull_point_count].x;
        hull_edges[i].y2 = hull_points[(i + 1) % hull_point_count].y;
    }

    free(sorted_points);
    free(lower_hull);
    free(upper_hull);
    free(hull_points);

    *hull_edge_count = edge_count;
    return hull_edges;
}

int main(void)
{
    FILE *file_pointer;
    int point_count;
    Dot *points;
    int hull_edge_count;
    Line *hull_edges;
    double total_perimeter;

    file_pointer = fopen("points.txt", "r");
    if (file_pointer == NULL)
    {
        printf("Could not open points.txt\n");
        return 1;
    }

    fscanf(file_pointer, "%d", &point_count);

    points = (Dot *)malloc(point_count * sizeof(Dot));

    for (int i = 0; i < point_count; i++)
    {
        fscanf(file_pointer, " %lf , %lf", &points[i].x, &points[i].y);
        points[i].type = 0;
    }

    fclose(file_pointer);

    hull_edges = computeConvexHull(points, point_count, &hull_edge_count);

    total_perimeter = 0;

    for (int i = 0; i < hull_edge_count; i++)
    {
        double edge_length = calculateProperty(&hull_edges[i], 1);
        total_perimeter += edge_length;
        printf("Edge %d: (%.2f, %.2f) to (%.2f, %.2f), length = %.2f\n",
               i + 1, hull_edges[i].x1, hull_edges[i].y1,
               hull_edges[i].x2, hull_edges[i].y2, edge_length);
    }

    printf("Total perimeter = %.2f\n", total_perimeter);

    free(points);
    free(hull_edges);

    return 0;
}
