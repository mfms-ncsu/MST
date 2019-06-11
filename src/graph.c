#include "graph.h"

#include <stdio.h>
#include <string.h>
#include <stdbool.h>
#include <stdlib.h>

#define ISIZE 16
#define STRING_LENGTH 511

/**
 * Graph data structure:
 *
 *   - an array of edges (each edge actually appears twice, once in each
 * direction)
 *
 * @todo fix this so that each edge appears only once
 *
 *   - an array of vertices
 *
 *   - an edge knows its two endpoints and its weight
 *
 *   - a vertex knows a list of its incident edges (each edge is represented
       as an index into the edge array)
 */

GRAPH * new_graph(vertex n, edge m)
{
    GRAPH * g = (GRAPH *)malloc(sizeof(GRAPH));
    g->num_verts = n;
    g->num_edges = 0;
    g->capacity = m;
    g->vertex_array = (VERTEX *)malloc( (n + 1) * sizeof(VERTEX) );
    g->edge_array = (EDGE *) malloc( (m + 1) * sizeof(EDGE) );
    for (vertex i = 1; i <= n; i++)
    {
        g->vertex_array[i].num_incident_edges = 0;
        g->vertex_array[i].edge_array = (edge *) malloc((ISIZE + 1) * sizeof(edge));
    }
    /*
      allocate g->edge_array (an array of edge structs)
     */
    return g;
}

// free all data structures
void delete( GRAPH * g )
{
  if ( g->vertex_array != NULL ) delete_adjacency_lists( g );
    free(g->edge_array);
    free(g);
}

void delete_adjacency_lists( GRAPH * g ) {
  for (vertex i = 1; i <= g->num_verts; i++)
    {
      free(g->vertex_array[i].edge_array);
    }
  free(g->vertex_array);
  g->vertex_array = NULL;
}

/**
 * Here's where we fix the code to store each edge once.
 */

void add_edge(GRAPH * g, vertex v_one, vertex v_two, edge_weight wt )
{
    vertex u = v_one < v_two ? v_one : v_two, v = v_one > v_two ? v_one : v_two;
    edge new_edge = ++ g->num_edges;
    // size of edge array may have to increase
    if ( new_edge >= g->capacity )
    {
        g->edge_array = realloc(g->edge_array, (g->capacity + ISIZE + 1) * sizeof (EDGE));
        g->capacity += ISIZE;
    }
    g->edge_array[new_edge].vertex_one = u; g->edge_array[new_edge].vertex_two = v; g->edge_array[new_edge].weight = wt;
    vertex j = ++ g->vertex_array[u].num_incident_edges;
    if (j % ISIZE == 0)
        g->vertex_array[u].edge_array = realloc(g->vertex_array[u].edge_array, (j + ISIZE + 1) * sizeof(edge));
    g->vertex_array[u].edge_array[j] = new_edge;
    j = ++ g->vertex_array[v].num_incident_edges;
    if (j % ISIZE == 0)
        g->vertex_array[v].edge_array = realloc(g->vertex_array[v].edge_array, (j + ISIZE + 1) * sizeof(edge));
    g->vertex_array[v].edge_array[j] = new_edge;
}

  // a macro INCIDENT_EDGE( v, i ) to retrieve the i-th incident edge of v

   // read a graph from a .gph file
GRAPH * read_graph( FILE * fp )
{
    vertex n, v_one, v_two;
    edge m;
    edge_weight wt;
    char * line = NULL;
    size_t len = 0;
    ssize_t read;
    int line_number = 0;
    // read comments
    while ( (read = getline(&line, &len, fp)) != EOF) {
        line_number++;
        printf("%d %zu %s", line_number, len, line);
        if ( line[0] != 'c' ) break;
    }
    if ( line[0] != 'g' ) {
        printf("Error, line %d: expected line starting with 'g', got '%s'\n",
               line_number, line);
        exit(0);
    }
    if ( sscanf(line, "g %d %d", &n, &m) != 2 ) {
        printf("Error, line %d: missing or malformed number of vertices or edges, line = '%s'\n",
               line_number, line);
        exit(0);
    }
    GRAPH * g = new_graph(n, m);
    while ((read = getline(&line, &len, fp)) != EOF) {
        line_number++;
        // process an edge; for now, lines not beginning with 'e' are ignored 
        printf("%d %zu %s", line_number, len, line);
        if ( line[0] == 'e' ) {
            if ( sscanf(line, "e %d %d %d", &v_one, &v_two, &wt) != 3 ) {
                printf("Error, line %d: edge information missing or malformed, line = '%s'\n",
               line_number, line);
                exit(0);
            }
            add_edge(g, v_one, v_two , wt);
        }
    }
    free(line);
    return g;
}

   // write a graph to a file in .gph format
void write_graph( FILE * fp, GRAPH * g)
{
    fprintf(fp, "g %d %d\n",g->num_verts, g->num_edges);
    for (edge i = 1; i <= g->num_edges; i++)
    {
        fprintf(fp, "e %d %d %d\n", g->edge_array[i].vertex_one, g->edge_array[i].vertex_two, g->edge_array[i].weight);
    }
}


   // the FILE * arguments to the last to functions make it possible to use
   // stdin or stdout in place of files for initial testing

/*

int main ()
{
    FILE * fp1 = fopen("input.gph", "r");
    FILE * fp2 = fopen("output.gph", "w");
    struct GRAPH * G = read_graph(fp1);
    write_graph(fp2, G);
    delete(G);
    fclose(fp2);
    fclose(fp1);
    return 0;
}
*/



/*  [Last modified: 2019 06 11 at 14:01:11 GMT] */
