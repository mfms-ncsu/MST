/**
 * @file normalize-weights.c
 * @brief a simple filter that reads a graph from standard input, gives new
 * weights to the edges so that the range of edge weights is [1,max] and
 * writes the result to standard output. The value of max is a command-line
 * argument.
 * @author Matt Stallmann, 2010/08/09
 * $Id: normalize-weights.c 300 2013-11-15 15:36:32Z mfms $
 */

#include "common.h"
#include "graph.h"
#include "random.h"

#include <stdio.h>
#include <string.h>
#include <stdbool.h>
#include <stdlib.h>

/**
 * @param g a graph
 * @return the maximum edge weight in g
 */
static unsigned int max_weight( GRAPH * g ) {
  unsigned int current_max_weight = 0;
  for ( unsigned int i = 1; i <= g->num_edges; i++ ) {
    if ( g->edge_array[i].weight > current_max_weight )
      current_max_weight = g->edge_array[i].weight;
  }
  return current_max_weight;
}

static void normalize_edges( GRAPH * g,
                             unsigned int target_max_weight ) {
  unsigned int actual_max_weight = max_weight( g );
  double normalization_factor = target_max_weight / (double) actual_max_weight;
  fprintf( stderr,
           " == Normalizing weights: actual = %u, desired = %u, factor = %e\n",
          actual_max_weight, target_max_weight, normalization_factor );
  for ( unsigned int i = 1; i <= g->num_edges; i++ ) {
    double original_weight = (double) g->edge_array[i].weight;
    /* add a perturbation factor to avoid equal values if mapping to a larger
       range */
    double normalized_weight = (original_weight + genrand_real2())
      * normalization_factor;
    g->edge_array[i].weight = (int) normalized_weight;
  }
}

int main( int argc, char * argv[] ) {
  if ( argc != 3 ) {
    printf( "Usage: %s desired_max_weight seed < input > output\n", argv[0] );
    printf( " the seed is used to perturb weights to make them different, if needed\n" );
    exit( 1 );
  }

  unsigned long desired_max_weight = strtoul( argv[1], NULL, 10 );
  int seed = atoi( argv[2] );
  init_genrand( seed );

  // save first comment (info about graph used by heuristics)
  char first_line[ BUFFER_SIZE ];
  fgets( first_line, BUFFER_SIZE, stdin );

  GRAPH * g = read_graph( stdin );
  normalize_edges( g, desired_max_weight );

  fputs( first_line, stdout );
  write_graph( stdout, g );
  delete( g );
}

/*  [Last modified: 2010 08 10 at 13:23:59 GMT] */
