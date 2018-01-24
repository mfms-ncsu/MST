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

   // read a graph from a .gph file (code for this is already in kruskal.c or
   // any of the other algorithm implementations
GRAPH * read_graph( FILE * fp )
{
  /*
    Fix this so it reads comments before the g part and gives error messages
    by line number (not so important)
   */
    vertex n, v_one, v_two;
    edge m;
    edge_weight wt;
    char str[STRING_LENGTH];
    fscanf(fp, "%s", str);
    if (strcmp(str, "c") == 0)
    {
        while (strcmp(str, "g") != 0) fscanf(fp, "%s", str);
    }
    else if (strcmp(str, "g") != 0)
    {
        puts("Error!");
        exit(0);
    }
    fscanf(fp, "%d%d", &n, &m);
    GRAPH * g = new_graph(n, m);
    //for (edge i = 1; i <= m; i++)
    while (true)
    {
        if (fscanf(fp, "%s", str) == EOF) break;
        if (strcmp(str, "e") != 0)
        {
            puts("Error!");
            exit(0);
        }
        fscanf(fp, "%d%d%d",&v_one, &v_two, &wt);
        add_edge(g, v_one, v_two , wt);
    }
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



/*  [Last modified: 2010 08 11 at 20:35:26 GMT] */
