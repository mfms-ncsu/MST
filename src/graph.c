#include "graph.h"

#include <stdio.h>
#include <string.h>
#include <stdbool.h>
#include <stdlib.h>

/**
 * incremental size for array allocation; space for this many array
 * elements is added when capacity is reached
 */
#define ISIZE 16
/**
 * maximum length of an input line
 */
#define STRING_LENGTH 511

/**
 * Graph data structure:
 *
 *   - an array of edges
 *
 *   - an array of vertices
 *
 * CAUTION: Both arrays are indexed starting at 1 !!!
 *
 *   - an edge knows its two endpoints and its weight
 *
 *   - a vertex knows a list of its incident edges (each edge is represented
 *       as an index into the edge array)
 *
 * @assume the graph is undirected: an edge will appear in the list of
 * edges only as directed from its lower numbered endpoint to its
 * higher numbered endpoint; this ensures that no edge appears twice
 *
 * @note the assumption may be unnecessary for most graph generators
 */

/**
 * @return a pointer to a graph struct with arrays for n vertices and
 * m edges allocated 
 */
GRAPH * new_graph(size_t n, size_t m) {
    GRAPH * g = (GRAPH *)malloc(sizeof(GRAPH));
    g->num_verts = n;
    g->num_edges = 0;
    g->capacity = m;
    g->vertex_array = (VERTEX *) malloc( (n + 1) * sizeof(VERTEX) );
    g->edge_array = (EDGE *) malloc( (m + 1) * sizeof(EDGE) );
    for (vertex i = 1; i <= n; i++) {
        g->vertex_array[i].num_incident_edges = 0;
        g->vertex_array[i].edge_array = (edge *) malloc((ISIZE + 1) * sizeof(edge));
    }
    return g;
}


/**
 * deallocates all data structures associated with graph g
 */
void delete_graph(GRAPH * g) {
    if ( g->vertex_array != NULL ) delete_adjacency_lists(g);
    free(g->edge_array);
    free(g);
}

/**
 * deallocates the adjacency list for every vertex in graph g
 */
void delete_adjacency_lists(GRAPH * g) {
    for ( vertex i = 1; i <= g->num_verts; i++ ) {
        free(g->vertex_array[i].edge_array);
    }
    free(g->vertex_array);
    g->vertex_array = NULL;
}

/**
 * Adds an edge between vertices v_one and v_two with weight wt to graph g
 */
void add_edge(GRAPH * g, vertex v_one, vertex v_two, edge_weight wt ) {
    vertex u = v_one < v_two ? v_one : v_two, v = v_one > v_two ? v_one : v_two;
    edge new_edge = ++g->num_edges;
    // size of edge array may have to increase
    if ( new_edge >= g->capacity ) {
        g->edge_array = realloc(g->edge_array, (g->capacity + ISIZE + 1) * sizeof (EDGE));
        g->capacity += ISIZE;
    }
    g->edge_array[new_edge].vertex_one = u;
    g->edge_array[new_edge].vertex_two = v;
    g->edge_array[new_edge].weight = wt;
    vertex j = ++g->vertex_array[u].num_incident_edges;
    if ( j % ISIZE == 0 ) {
        g->vertex_array[u].edge_array
            = realloc(g->vertex_array[u].edge_array, (j + ISIZE + 1) * sizeof(edge));
    }
    g->vertex_array[u].edge_array[j] = new_edge;
    j = ++ g->vertex_array[v].num_incident_edges;
    if ( j % ISIZE == 0 ) {
        g->vertex_array[v].edge_array
            = realloc(g->vertex_array[v].edge_array, (j + ISIZE + 1) * sizeof(edge));
    }
    g->vertex_array[v].edge_array[j] = new_edge;
}

/**
 * reads (the edges of) a graph from file stream fp
 * @return the resulting graph or NULL if there is an error in the input
 * the file is in gph format, as follows
    gph format is as follows:
        c comment line 1
        ...
        c comment line k

        g number_of_nodes number_of_edges
        ---- the following lines are ignored since we care about edges only
        n v_1 x_1 y_1
        ...
        n v_n x_n y_n
        ---- end of ignored node position information
        e source_1 target_1 weight_1
        ...
        e source_m target_m weight_m

    v_1 through v_n are node numbers, typically 1 through n
    x_i, y_i are x and y coordinates of v_i
 */

#define MAX_LINE_LENGTH 512

GRAPH * read_graph(FILE * fp) {
#ifdef DEBUG
    printf("-> read_graph");
#endif
    vertex n, v_one, v_two;
    edge m;
    edge_weight wt;
    char line[MAX_LINE_LENGTH];
    char * read;                /* not used, but captures the fgets return value */
    int line_number = 0;
    // read comments
    while ( (read = fgets(line, MAX_LINE_LENGTH, fp)) != NULL ) {
        line_number++;
        if ( line[0] != 'c' ) break;
    }
    if ( line[0] != 'g' ) {
        fprintf(stderr,
                "*** ERROR, line %d: expected line starting with 'g', got '%s'\n",
               line_number, line);
        return NULL;
    }
    if ( sscanf(line, "g %zu %zu", &n, &m) != 2 ) {
        fprintf(stderr,
                "*** ERROR, line %d: missing or malformed number of vertices or edges, line = '%s'\n",
               line_number, line);
        return NULL;
    }
    GRAPH * g = new_graph(n, m);
    while ( (read = fgets(line, MAX_LINE_LENGTH, fp)) != NULL ) {
        line_number++;
        // process an edge; for now, lines not beginning with 'e' are ignored 
        if ( line[0] == 'e' ) {
            if ( sscanf(line, "e %zu %zu %d", &v_one, &v_two, &wt) != 3 ) {
                fprintf(stderr,
                        "*** ERROR, line %d: edge information missing or malformed, line = '%s'\n",
                       line_number, line);
                return NULL;
            }
            add_edge(g, v_one, v_two , wt);
        }
    }
#ifdef DEBUG
    write_graph(stdout, g);
#endif
    return g;
}

/**
 * writes graph g to output file stream fp in gph format - see above
 * the output graph will not be identical to the input for three reasons:
 * - comments are omitted
 * - information about nodes, if present in the input, is omitted
 * - an input line 'e x y w' will appear as 'e y x w' in the output if y < x
 */
void write_graph( FILE * fp, GRAPH * g) {
    fprintf(fp, "g %zu %zu\n", g->num_verts, g->num_edges);
    for (edge i = 1; i <= g->num_edges; i++) {
        fprintf(fp, "e %zu %zu %d\n",
                g->edge_array[i].vertex_one,
                g->edge_array[i].vertex_two,
                g->edge_array[i].weight);
    }
}

#ifdef TEST
int main () {
    GRAPH * G = read_graph(stdin);
    write_graph(stdout, G);
    delete_graph(G);
    return 0;
}
#endif
