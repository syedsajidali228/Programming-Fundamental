// Name: Syed Sajid Ali
// Section: BAI-1A
// Assignment: 3
// Question: 7

// small note: this take points from file and make outer boundary.
// it start from left most point and wrap around like gift paper.

#include <stdio.h>
#include <stdlib.h>
#include <math.h>

typedef struct {
    int type;
    double x;
    double y;
} Dot;

typedef struct {
    int type;
    double x1;
    double y1;
    double x2;
    double y2;
} Line;

// now below code use for line length through shape pointer :
double calculateProperty(void *shapePtr, int propertyType) {
    Line *line;
    double dx;
    double dy;

    if (shapePtr == NULL || *(int *)shapePtr != 1 || propertyType != 1)
        return -1;

    line = (Line *)shapePtr;
    dx = line->x2 - line->x1;
    dy = line->y2 - line->y1;

    return sqrt(dx * dx + dy * dy);
}

// now below code use for check turn of three points :
double crossProduct(Dot first, Dot mid, Dot last) {
    return (mid.x - first.x) * (last.y - first.y) -
           (mid.y - first.y) * (last.x - first.x);
}

// now below code use for compare distance without sqrt :
double distSq(Dot first, Dot second) {
    double dx = second.x - first.x;
    double dy = second.y - first.y;

    return dx * dx + dy * dy;
}

// now below code use for make hull edges by gift wrapping :
Line *computeConvexHull(const Dot *points, int n, int *hullEdgeCount) {
    Line *edges;
    int start = 0;
    int cur;
    int next;
    int pos;
    int edgeTotal = 0;
    double turn;

    *hullEdgeCount = 0;
    if (n < 3)
        return NULL;

    edges = (Line *)malloc(n * sizeof(Line));
    if (edges == NULL)
        return NULL;

// now below code use for find left most starting point :
    for (pos = 1; pos < n; pos++) {
        if (points[pos].x < points[start].x ||
            (points[pos].x == points[start].x && points[pos].y < points[start].y))
            start = pos;
    }

    cur = start;

// now below code use for choose next outer point again and again :
    do {
        next = -1;

        for (pos = 0; pos < n; pos++) {
            if (pos == cur)
                continue;

            if (next == -1) {
                next = pos;
                continue;
            }

            turn = crossProduct(points[cur], points[next], points[pos]);

// now below code use for pick more clockwise or far point :
            if (turn < 0) {
                next = pos;
            } else if (turn == 0 &&
                       distSq(points[cur], points[pos]) > distSq(points[cur], points[next])) {
                next = pos;
            }
        }

        if (next == -1)
            break;

// now below code use for save one hull edge as Line :
        edges[edgeTotal].type = 1;
        edges[edgeTotal].x1 = points[cur].x;
        edges[edgeTotal].y1 = points[cur].y;
        edges[edgeTotal].x2 = points[next].x;
        edges[edgeTotal].y2 = points[next].y;
        edgeTotal++;

        cur = next;

        if (edgeTotal > n)
            break;

    } while (cur != start);

    *hullEdgeCount = edgeTotal;
    return edges;
}

// now below code use for start main work of convex hull :
int main(int argc, char **argv) {
    FILE *file;
    char *file_name = "points.txt";
    int n;
    int pos;
    int edgeNo;
    int edgeCount;
    Dot *points;
    Line *edges;
    double len;
    double total = 0;

// now below code use for take file name if user give it :
    if (argc > 1)
        file_name = argv[1];

    file = fopen(file_name, "r");
    if (file == NULL) {
        printf("Could not open %s\n", file_name);
        return 1;
    }

// now below code use for read point count from file :
    if (fscanf(file, "%d", &n) != 1 || n < 3) {
        printf("Bad point count\n");
        fclose(file);
        return 1;
    }

// now below code use for give memory to point array :
    points = (Dot *)malloc(n * sizeof(Dot));
    if (points == NULL) {
        printf("Memory allocation failed\n");
        fclose(file);
        return 1;
    }

// now below code use for read all x y points from file :
    for (pos = 0; pos < n; pos++) {
        if (fscanf(file, " %lf , %lf", &points[pos].x, &points[pos].y) != 2) {
            printf("Bad point data\n");
            free(points);
            fclose(file);
            return 1;
        }
        points[pos].type = 0;
    }
    fclose(file);

// now below code use for build hull edges array :
    edges = computeConvexHull(points, n, &edgeCount);
    if (edges == NULL || edgeCount < 3) {
        printf("Could not build a hull\n");
        free(points);
        free(edges);
        return 1;
    }

// now below code use for print every edge and total perimeter :
    for (edgeNo = 0; edgeNo < edgeCount; edgeNo++) {
        len = calculateProperty(&edges[edgeNo], 1);
        total = total + len;

        printf("Edge %d: (%.2f, %.2f) -> (%.2f, %.2f)  length = %.2f\n",
               edgeNo + 1,
               edges[edgeNo].x1,
               edges[edgeNo].y1,
               edges[edgeNo].x2,
               edges[edgeNo].y2,
               len);
    }

    printf("Total perimeter = %.2f\n", total);

// now below code use for free all memory before finish :
    free(points);
    free(edges);
    return 0;
}
