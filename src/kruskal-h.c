/**
 *  @file kruskal-h.c
 *  @brief Implementation of Kruskal's algorithm using a priority queue
 *    - input: an ncsu-mst-formatted .gph file
 *	  - output:	the MST as a .gph file
 *    - report: appends a line of statistics to a report file
 * @author Stuart Robinson, with major modifications by Matt Stallmann
 * @date 22 Nov 2009
 *
 * 	Algorithm Kruskal(G):
 *	Input: A weighted graph G.
 *	Output: An MST T for G.
 *	Let P be a partition of the vertices of G, where each vertex forms a separate set.
 *	Let Q be a priority queue storing the edges of G, sorted by their weights
 *	Let T be an initially-empty tree
 *	while Q is not empty do
 *	    (u,v) = Q.removeMinElement()
 *	    if P.find(u) != P.find(v) then
 *			 Add (u,v) to T
 *			 P.union(u,v)
 *	return T
 *
 * Additional: edges are removed before being sifted down if they don't make
 * new connections.
 *
 * $Id: kruskal-h.c 263 2010-08-10 00:18:00Z mfms $
 *******************************************************************/

#include <stdio.h>
#include <stdlib.h>
#include <stddef.h>
#include <string.h>
#include <math.h>
#include <time.h>
#include <assert.h>
#include <libgen.h>             /* basename() */

#include "common.h"

typedef unsigned int vertex;

typedef struct {
	uint w;			//weight (the key for Q)
	uint id;			//name
	uint n1, n2;		//incident node names //n1 < n2  ?? useful?
} edge;

#define TICK_ITERATIONS 1000000

static uint ticker = TICK_ITERATIONS;    /* Our loadingbar ticker. */
static void tick_if_needed( void ) {
  if ( ticker-- == 0 )
    {
      printf(".");
      fflush(stdout);
      ticker = TICK_ITERATIONS;
    }
}

static edge * edge_heap;
static uint number_in_heap;
static uint number_of_mst_edges;	/*	the number of edges in the final MST */

/** parent and rank in the set union forest */
static uint * parent, * rank;
static clock_t start_clock;
static clock_t algorithm_start_clock;
static uint edge_heap_capacity;
//vertex u, v;				/*   ends of removed min edge, for Kruskal's */

/** total weight of MST */
static unsigned long long total_weight;

/********************************************************** MAIN *************/

/* Global comparison counting variable. */
unsigned long long comparisons;

static FILE * output_file;
static FILE * report_file;

static char * graph_type;
static uint number_of_vertices;
static uint desired_number_of_edges;
static uint actual_number_of_edges = 0;
static int seed;

/**
 * Gets the graph type and the seed from the first comment in the input file
 */
static void get_info_from_first_comment( FILE * file );

/**
 * @param n1, n2 The endpoints of the edge.
 * @param w The weight of the edge.
 */
void add_edge( uint n1, uint n2, uint w );

/**
 * @param n Number of vertices.
 * @param m Number of edges.
 */
void init_graph( uint n, uint m );

/**
 * @brief Start the MST graph algorithm.
 * Only use this after calling init_graph.
 */
double start_mst( void );

/**
 * Does a makeheap on the edge heap using the bottom-up, linear algorithm
 */
static void heapify( void );

/**
 * swaps edges in positions i and j of the heap
 */
static void swapEdges( uint i, uint j );

/**
 * @param root the root of a subtree of the heap; turns the subtree into a
 * proper heap
 */
static void siftDown( uint root );

/**
 * @return the heap index among a, b, and c whose edge has the smallest weight
 */
static uint minWeightIndex( uint a, uint b, uint c );

/**
 * removes the edge of minimum weight from the heap
 * @return the removed edge
 */
static edge removeMin( void );

#ifdef DEBUG
static void print_heap( void );
#endif

/**
 * @param the message to be output along with the elapsed time
 */
static void timestamp( char * message );

/**
 * creates a singleton set containing v
 */
static void MAKE_SET( vertex x );

/**
 * links the trees of the sets containing x and y; it is critical that these
 * sets be different *and* that x and y be the roots of the corresponding trees
 */
static void LINK( vertex x, vertex y );

/**
 * @return (a canonical element of) the set containing x
 */
static vertex FIND_SET( vertex x );

/**
 * merges the sets containing x and y; it is critical that x and y be in
 * different sets
 */
static void UNION(vertex , vertex );

int main(int argc, char **argv) {

	uint m;
	char line[ BUFFER_SIZE ];   /* buffer for reading each line of the input */
	FILE * input_file;

	if ( argc != 4 ) {
      printf("usage: %s <input file> <output file> <report file>\n", basename(argv[0]) );
      return EXIT_FAILURE;
	}
    input_file = fopen( argv[1], "r");
    if ( input_file == NULL ) {
      printf( "Unable to open file %s for reading\n", argv[1] );
      return EXIT_FAILURE;
    }
    output_file = fopen( argv[2], "w" );
    if ( output_file == NULL ) {
      printf( "Unable to open file %s for writing\n", argv[2] );
      return EXIT_FAILURE;
    }
    report_file = fopen( argv[3], "a" );
    if ( report_file == NULL ) {
      printf( "Unable to open file %s for appending\n", argv[3] );
      return EXIT_FAILURE;
    }

	timestamp("Reading input file.\n");

    get_info_from_first_comment( input_file );

	/* Scan through comments to get to the "g n m" line */
	while (	line[0] != 'g' && fgets(line, sizeof(line), input_file) ) {};
    // m is an estimate of the number of edges
	sscanf( line, "g %u %u", & number_of_vertices, &m );

	init_graph( number_of_vertices, m );

	uint n1, n2, w;

	// first, fill up the entire heap array.
	for (int i = 1; fgets(line, sizeof(line), input_file); i++) {
		if (line[0] == 'e') {
			sscanf(line, "e %u %u %u", &n1, &n2, &w);
			add_edge( n1, n2, w );
		}
	}
	fclose(input_file);

    double runningtime = start_mst();
    const char * base_name = basename( argv[0] );
    time_t current_time = time( NULL );
    struct tm * time_pointer = gmtime( & current_time );
    char time_string[ BUFFER_SIZE ];
    strftime( time_string, sizeof( time_string ), "%T", time_pointer );
    fprintf( report_file, "%s,%s,%u,%u,%lf,%llu,%s,%u,%llu\n",
             base_name, graph_type,
             number_of_vertices, actual_number_of_edges,
             runningtime, COMPARISONS, time_string, seed, total_weight );
    fclose( report_file );

	printf("total weight: %llu.\n", total_weight);
	return EXIT_SUCCESS;
}

void add_edge( uint n1, uint n2, uint w )
{
  actual_number_of_edges++;

  // make more room if needed
  if ( actual_number_of_edges >= edge_heap_capacity )
    {
      edge_heap
        = realloc( edge_heap,
                   ( edge_heap_capacity + ALLOCATION_INCREMENT )
                   * sizeof(edge) );
      assert( edge_heap != NULL );
      edge_heap_capacity += ALLOCATION_INCREMENT;
    }
  edge e = { w, actual_number_of_edges, n1, n2 };
  edge_heap[ actual_number_of_edges ] = e;
}

void init_graph( uint n, uint m ) {
  number_of_vertices = n;
  desired_number_of_edges = m;

  start_clock = clock();
  INIT_COMPARISONS;

  edge_heap = calloc( desired_number_of_edges + 1, sizeof(edge) );
  edge_heap_capacity = desired_number_of_edges + 1;

  number_of_mst_edges = 0;
}


double start_mst( void ) {

  double runtime;
  total_weight = 0;

  timestamp("Sorting heap, bottom-up...\n");

  algorithm_start_clock = clock();

  number_in_heap = actual_number_of_edges;

  heapify();

  timestamp("Starting Kruskal's...\n");

  fprintf( output_file, "c MST for a graph generated by Kruskal's algorithm\n" );
  fprintf( output_file, "g %u %u\n", number_of_vertices,
             number_of_vertices - 1 );

  // set up disjoint set union structure
  parent = (vertex *) calloc( number_of_vertices + 1, sizeof( vertex ) );
  rank = (vertex *) calloc( number_of_vertices + 1, sizeof( vertex ) );
  for ( vertex v = 1; v <= number_of_vertices; v++ )
    MAKE_SET(v);
  while ( number_of_mst_edges < number_of_vertices - 1
          && number_in_heap > 0 ) {
    edge e = removeMin();
    vertex u = e.n1;
    vertex v = e.n2;
#ifdef DEBUG
    printf( " heap: removing edge {%u, %u}\n", u, v );
#endif
    if ( FIND_SET(u) != FIND_SET(v) ) {
      UNION(u, v);
      fprintf(output_file, "e %d %d %d\n",
              u, v, e.w);

      number_of_mst_edges++;
      total_weight += e.w;
    }
    tick_if_needed();
  }

  if ( number_of_mst_edges != number_of_vertices - 1 ) {
    printf( "Warning: graph is not connected.\n" );
  }

  runtime = (clock() - algorithm_start_clock) / (double) CLOCKS_PER_SEC;

  timestamp("Done.\n");
  fclose(output_file);
  printf("There were %llu comparisons.\n", COMPARISONS);

  free( edge_heap );
  free( parent );
  free( rank );

  return runtime;
}

static void heapify( void ) {
  //bottom up heap sort of filled array
  for ( uint i = number_in_heap / 2; i > 0; i-- ) {
    siftDown(i);
  }
}

static void swapEdges( uint i, uint j ) {
  edge temp = edge_heap[i];
  edge_heap[i] = edge_heap[j];
  edge_heap[j] = temp;
}

static void siftDown( uint root ) {
  assert( root <= number_in_heap / 2 );
#ifdef DEBUG
  printf( " -> minWeightIndex( %u, %u, %u )\n", root, (root << 1),
          (root << 1) + 1 );
#endif
  uint i = minWeightIndex( root, (root << 1), (root << 1) + 1 );
#ifdef DEBUG
  printf( " %u <- minWeightIndex\n", i );
#endif
  if ( i != root ) {
    swapEdges( root, i );
    if ( i <= number_in_heap / 2 )
      siftDown( i );
  }
}

static uint minWeightIndex( uint a, uint b, uint c ) {
  assert( a <= number_in_heap / 2 && b <= number_in_heap );

  // both children are present
  if ( b <= number_in_heap && c <= number_in_heap ) {
    INCREMENT_COMPARISONS;
    if ( edge_heap[a].w > edge_heap[b].w ) {
      INCREMENT_COMPARISONS;
      if ( edge_heap[b].w > edge_heap[c].w )
        return c;
      else
        return b;
    }
    else {
      INCREMENT_COMPARISONS;
      if ( edge_heap[a].w > edge_heap[c].w )
        return c;
      else
        return a;
    }
  }

  // only one child (index b) is present
  INCREMENT_COMPARISONS;
  if ( edge_heap[a].w > edge_heap[b].w ) {
    return b;
  }
  else {
    return a;
  }
}

static edge removeMin( void ) {
  assert( number_in_heap > 0 );
#ifdef DEBUG
  print_heap();
#endif
  edge minEdge = edge_heap[1];
  // keep throwing away edges that don't connect different components
  edge bottom_edge = edge_heap[number_in_heap];
  while ( FIND_SET( bottom_edge.n1 ) == FIND_SET( bottom_edge.n2 ) ) {
    number_in_heap--;
    bottom_edge = edge_heap[number_in_heap];
  }
  swapEdges( 1, number_in_heap );
  number_in_heap--;
  if ( number_in_heap > 1 )
    siftDown( 1 );
  return minEdge;
}

#ifdef DEBUG
static void print_heap( void ) {
  printf( "\n -- The heap:\n" );
  for ( uint i = 1; i <= number_in_heap; i++ ) {
    printf("   %u %d\n", i, edge_heap[i].w );
  }
}
#endif

static void timestamp(char * msg) {
	printf("[%7.3f]  %s",
           (clock() - start_clock) / (double) CLOCKS_PER_SEC, msg);
}

/**
 * Gets the graph type and the seed from the first comment in the input file
 */
static void get_info_from_first_comment( FILE * file )
{
  char line[BUFFER_SIZE];

  // make sure you're reading a comment
  char c = getc( file );
  ungetc( c, file );
  if ( c != 'c' ) {
    printf( "Error: first line is not a comment:\n %s\n", line );
    abort();
  }
  fgets( line, BUFFER_SIZE, file );
  // first line should be:
  //     c TYPE N vertices, M [(desired)] edges, seed = S
  // Each of the following buffers should hold the appropriate component (for
  // format checking)
  graph_type = (char *) malloc( BUFFER_SIZE * sizeof(char) );
  char c_word[BUFFER_SIZE];
  uint n, m;
  char vertices_word[BUFFER_SIZE];
  char desired_word[BUFFER_SIZE];
  char edges_word[BUFFER_SIZE];
  char seed_word[BUFFER_SIZE];
  char equals[BUFFER_SIZE];
  sscanf( line, "%s %s", c_word, graph_type );
  if ( strcmp( graph_type, "geometric" ) == 0 ) {
    sscanf( line, "%s %s %u %s %u %s %s %s %s %d",
            c_word, graph_type, & n, vertices_word, & m, desired_word, edges_word,
            seed_word, equals, & seed );
    assert(
           strcmp( vertices_word, "vertices," ) == 0
           && strcmp( desired_word, "(desired)" ) == 0
           && strcmp( edges_word, "edges," ) == 0
           && strcmp( seed_word, "seed" ) == 0
           && strcmp( equals, "=" ) == 0
           );
  }
  else if ( strcmp( graph_type, "random" ) == 0 
            || strcmp( graph_type, "triangle" ) == 0 ) {
    sscanf( line, "%s %s %u %s %u %s %s %s %d",
            c_word, graph_type, & n, vertices_word, & m, edges_word,
            seed_word, equals, & seed );
    assert(
           strcmp( vertices_word, "vertices," ) == 0
           && strcmp( edges_word, "edges," ) == 0
           && strcmp( seed_word, "seed" ) == 0
           && strcmp( equals, "=" ) == 0
           );
  }
  else {
    printf( "Unknown graph type %s\n", graph_type );
    abort();
  }
}

/***************************************************************************/
/*** utilities for disjoint set forests, from CLRS 2nd Edition, page 508 ***/
/***** from gdr's kruskal.c, Josh Blomberg @date 2005 **********************/

static void MAKE_SET( vertex x ) {
  parent[x] = x;
  rank[x] = 0;
}

static void LINK( vertex x, vertex y ) {
  if ( rank[x] > rank[y] )
    parent[y] = x;
  else {
    parent[x] = y;
    if ( rank[x] == rank[y] )
      rank[y]++;
  }
}

static vertex FIND_SET(vertex x) {
  if ( x != parent[x] )
    parent[x] = FIND_SET( parent[x] );
  return parent[x];
}

static void UNION( vertex x, vertex y ) {
  LINK( FIND_SET(x), FIND_SET(y) );
}

/*  [Last modified: 2010 08 10 at 00:01:29 GMT] */
