/**
 * @file graph.h
 *
 * @brief Defines a generic edge-weighted graph data structure with
 * sufficient information to be used by all the MST algorithms.
 *
 * @author Matt Stallmann
 * @date 2010/07/09
 *
 * Note: Currently serves as a skeleton for Yu Tang's implementation of this
 * data structure and others.
 *
 * $Id: graph.h 279 2010-09-03 20:12:03Z mfms $
 */

#ifndef _GRAPH_H
#define _GRAPH_H

#include <stdio.h>
#include <stdlib.h>

/**
 * vertices and edges are array indexes
 */
typedef size_t vertex;
typedef size_t edge;
typedef int edge_weight;

/**
 * @return the first vertex of an edge given its index
 */
#define VERTEX_1(g, e_index) (g->edge_array[e_index].vertex_one)
/**
 * @return the second vertex of an edge given its index
 */
#define VERTEX_2(g, e_index) (g->edge_array[e_index].vertex_two)
/**
 * @return the weight of an edge given its index
 */
#define WEIGHT(g, e_index) (g->edge_array[e_index].weight)

/**
 * @return the other end of an edge given one of its endpoints, both
 * edge and vertex are indexed
 */
#define OTHER_END(g, v_index, e_index)                                   \
    (g->edge_array[e_index].vertex_one == v_index ? g->edge_array[e_index].vertex_two \
     : g->edge_array[e_index].vertex_one)

/**
 * @return the degree of vertex indexed by v_index
 */
#define DEGREE(g, v_index) (g->vertex_array[v_index].num_incident_edges)

/**
 * @return the (index of the) i-th incident edge of the vertex given
 * by its index;
 * CAUTION: this array has 1-based indexing
 */
#define INCIDENT_EDGE(g, v_index, i) (g->vertex_array[v_index].edge_array[i])

/**
 * an edge has two vertices and a weight; by convention, vertex_one will
 * always have a lower number than vertex_two; this may help some algorithms
 * avoid traversing edges twice
 */
typedef struct edge_struct {
  vertex vertex_one;
  vertex vertex_two;
  edge_weight weight;
} EDGE;

/**
 * a vertex has a list of incident edges; both the list (an array) and the
 * number of edges are stored
 */
typedef struct vertex_struct {
  edge num_incident_edges;
  edge * edge_array;
} VERTEX;

/**
 * a graph is stored as a list (array) of vertices; the edges can be
 * retrieved via the incidence lists for the vertices; vertices are numbered
 * from 1 to num_verts - vertex 0 is not a legal vertex (many graph input
 * files give a special meaning to a 0).
 */
typedef struct graph_struct {
  size_t num_verts;
  size_t num_edges;
  size_t capacity;              /* current capacity foe edge array */
  VERTEX * vertex_array;
  EDGE * edge_array;
} GRAPH;

/**
 * @return a pointer to a graph struct with arrays for n vertices and
 * m edges allocated 
 */
GRAPH * new_graph(size_t n, size_t m);

/**
 * deallocates all data structures associated with graph g
 */
void delete_graph(GRAPH * g);

/**
 * deallocates the adjacency list for every vertex in graph g
 */
void delete_adjacency_lists(GRAPH * g);

/**
 * Adds an edge between vertices v_one and v_two with weight wt to graph g
 */
void add_edge(GRAPH * g, vertex v_one, vertex v_two, edge_weight wt);

/**
 * reads (the edges of) a graph from file stream fp and returns the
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
GRAPH * read_graph(FILE * fp);

/**
 * writes graph g to output file stream fp in gph format - see above
 * the output graph will not be identical to the input for three reasons:
 * - comments are omitted
 * - information about nodes, if present in the input, is omitted
 * - an input line 'e x y w' will appear as 'e y x w' in the output if y < x
 */
void write_graph(FILE * fp, GRAPH * g);

#endif

/*  [Last modified: 2021 04 02 at 19:09:15 GMT] */
