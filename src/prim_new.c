/**
 *  @file prim_new.c
 *  @author tang yu
 *  @date July 2010
 *  $Id: prim_new.c 286 2011-03-07 21:57:43Z mfms $
 *  Note: some of the counters were changed to unsigned long with almost no
 *  impact on runtime.
 */
#include "graph.h"

#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>
#include <libgen.h>
#include <limits.h>

#define inf INT_MAX
#define BUFFER_SIZE 512

clock_t start_clock = 0;
clock_t exp_start_clock = 0;
clock_t exp_end_clock = 0;

static char * gtype;
static int seed;

static unsigned long int num_comparisons = 0;
static unsigned long int total_fringe_size = 0;
static unsigned long int number_of_val_updates = 0;

void time_stamp(char * msg)
{
    printf("[%7.3f]  %s", (clock() - start_clock) / (double) CLOCKS_PER_SEC, msg );
}

// information about the heap
size_t * pos = NULL;
vertex * heap = NULL;
size_t len = 0;

// information for Prim's algorithm
vertex * pre = NULL; 
edge_weight * val = NULL;

// heap[] stands for the binary *minimum* heap organized in an array 1..n
//        it's a map from heap # to vertex #
// pos[] stands for the a vertex's postion in the heap
//       it's a map from vertex # to heap #; since the heap starts at
//        location 1, pos[u] == 0 if u is in the tree
//        it's INT_MAX if u has not been encountered
// pre[] stands for which incidents to vertex in the selected edge
// val[] stands for the distance array in Prim's algorithm;

#ifdef DEBUG
static void print_heap( void ) {
  printf( " -- The heap:\n" );
  for ( size_t i = 1; i <= len; i++ ) {
    printf("   %zu %zu %lld\n", i, heap[i], val[i] );
  }
}
#endif

/**
 * decreases key by sifting a vertex up in the heap
 */
void dec_key(vertex x) {
  int current = pos[x];
  int parent = current >> 1;
#ifdef DEBUG
  printf("-> dec_key(%d), current = %d, parent = %d\n", x, current, parent);
  print_heap();
#endif
  // Invariant: parent == current / 2
  //            for all i on the (upward path) from pos[x] up to, but not
  //            including, current, val[heap[i]] > val[x]; the vertices in
  //            those positions were originally in positions pos[x]/2 to current
  while ( parent != 0 ) {
    num_comparisons++;
    if ( val[ heap[parent] ] <= val[ x ] ) break;
    pos[ heap[parent] ] = current;
    heap[ current ] = heap[ parent ];
    current = parent;
    parent = current >> 1;
  }
  heap[ current ] = x;
  pos[x] = current;
#ifdef DEBUG
  printf("<- dec_key(%d), current = %d\n", x, current);
  print_heap();
#endif
}

/**
 * inserts a vertex v into the heap
 */
void insert( vertex v ) {
#ifdef DEBUG
  printf("-> insert(%d)\n", v);
#endif
  heap[++len] = v;
  pos[v] = len;
  dec_key( v );
#ifdef DEBUG
  printf("<- insert(%d)\n", v);
  print_heap();
#endif
}

/**
 * @return minimum distance (val) vertex in the heap
 * and rearrange the heap as needed
 */
vertex get_min() {
#ifdef DEBUG
  printf("-> get_min\n");
  print_heap();
#endif
    if ( len < 1 ) return 0;
    vertex min_vertex = heap[1];
    size_t parent = 1;
    size_t child = 2;
    vertex last = heap[len--];
    while ( child <= len ) {
#ifdef DEBUG
        printf("- loop, heap[%zu] = %zu, heap[%zu] = %zu\n",
                 parent, heap[parent], child, heap[child]);
#endif
        if ( child < len ) {
            num_comparisons++;
            // choose smaller child
            if ( val[heap[child + 1]] < val[heap[child]] ) child++;
        }
        num_comparisons++;
        // if child is smaller than last, move child to parent
        // position, else quit - the correct position for last is parent
        if ( val[heap[child]] < val[last] ) {
            pos[heap[child]] = parent;
            heap[parent] = heap[child];
            parent = child;
            child = parent << 1;
        }
        else break;
    }
    // if quit because child > len, then position for last is a leaf
    // (current parent)
    heap[parent] = last;
    pos[last] = parent;
#ifdef DEBUG
  printf("<- get_min\n");
  print_heap();
#endif
    return min_vertex;
}

void initialize(vertex n)
{
    pos = (size_t *) malloc( (n + 1) * sizeof(vertex) );
    heap = (vertex *) malloc( (n + 1) * sizeof(vertex) );
    pre = (vertex *) malloc( (n + 1) * sizeof(vertex) );
    val = (int *) malloc( (n + 1) * sizeof(vertex) );
}

long long prim(GRAPH * g, GRAPH * MST)
{
  // val[u] == inf if u has not been encountered and -1 if it's in the tree
  // this saves having an extra array of length n + 1
    vertex n = g->num_verts;
    initialize(n);
    for (vertex i = 1; i <= n; i++)
    {
        val[i] = inf;
        pos[i] = inf;
    }

    // res = cost of tree
    long long res = 0;

    // out source vertex in the tree
    vertex src = 1;
    val[src] = 0;
    len = 1; heap[len] = src; pos[src] = 1;

    // process n vertices (unless graph is not connected)
    for (vertex i = 1; i <= n; i++)
    {
        vertex u = get_min();
#ifdef DEBUG
        printf("get_min: vertex = %d, val = %d\n", u, val[u]);
#endif
        if (u == 0 || val[u] == inf) {
            printf("[Warning]  ** Not a connected graph! **\n");
            break;
        }
        res += val[u];
        if (u != src) add_edge(MST, pre[u], u , val[u]);
        for (edge j = 1; j <= DEGREE(g, u); j++) {
            edge cur_edge = INCIDENT_EDGE(g, u, j);
            vertex v = OTHER_END(g, u, cur_edge);
            edge_weight weight = g->edge_array[cur_edge].weight;
#ifdef DEBUG
            printf(" edge: [%d, %d, %d], pos = %d, val = %d\n",
                   u, v, weight, pos[v], val[v] );
#endif
            if ( pos[v] != 0  ) {
              // not already in tree
                if ( pos[v] == inf ) {
                  // not in heap
                  val[v] = weight;
                  pre[v] = u;
                  insert( v );
                }
                else {
                  num_comparisons++;
                  if ( weight < val[v] ) {
                    val[v] = weight;
                    pre[v] = u;
                    dec_key( v );
                    number_of_val_updates++;
                  }
                }
            }
        }
#ifdef DEBUG
        printf( "Done processing vertex %d\n", u );
        print_heap();
#endif
        total_fringe_size += len;
        pos[u] = 0;             /* u is now in the tree */
    }
    return res;
}

void deal_comment(FILE * file)
{
    char dummy[BUFFER_SIZE];
    char c = getc(file);
    ungetc(c, file);
    if (c != 'c') return;
    gtype = (char *)malloc(BUFFER_SIZE * sizeof(char));
    fscanf(file, "%s%s", dummy, gtype);
    for (int i = 0; i < 6; i++)
    {
        fscanf(file, "%s", dummy);
        if (strcmp(dummy,"(desired)") == 0) i--;
    }
    fscanf(file, "%d", &seed);
#ifdef DEBUG
    printf( "Info from comment: gtype = %s, seed = %d\n", gtype, seed );
#endif
}

int main ( int argc, char * argv[] )
{
	if ( argc != 4 ) {
      printf("usage: %s <input file> <output file> <report file>\n", basename(argv[0]) );
      return EXIT_FAILURE;
	}
    FILE * input_file = fopen( argv[1], "r");
    if ( input_file == NULL ) {
      printf( "Unable to open file %s for reading\n", argv[1] );
      return EXIT_FAILURE;
    }
    FILE * output_file = fopen( argv[2], "w" );
    if ( output_file == NULL ) {
      printf( "Unable to open file %s for writing\n", argv[2] );
      return EXIT_FAILURE;
    }
    FILE * report_file = fopen( argv[3], "a" );
    if ( report_file == NULL ) {
      printf( "Unable to open file %s for appending\n", argv[3] );
      return EXIT_FAILURE;
    }

    start_clock = clock();

    time_stamp("Reading input file.\n");
    GRAPH * G = read_graph(input_file);
    GRAPH * MST = new_graph(G->num_verts, G->num_verts - 1);

    time_stamp("Starting MST.\n");
    exp_start_clock = clock();
    long long res = prim(G, MST);
    exp_end_clock = clock();

    time_stamp("Writing output file.\n");
    fprintf(output_file, "c MST generated by Prim's Algorithm using Binary Heaps\n");
    write_graph(output_file, MST);

    time_stamp("Done. Cleaning up.\n");

    double running_time = (exp_end_clock - exp_start_clock) / (double) CLOCKS_PER_SEC;
    double avg_fringe_size = (double) total_fringe_size / G->num_verts;
    double avg_updates = (double) number_of_val_updates / G->num_verts;
    printf("Runtime\t%7.3lf\n",  running_time);
    printf("Comps\t%lu\n", num_comparisons);
    printf("Weight\t%lld\n", res);
    printf("Fringe\t%f\n", avg_fringe_size );
    printf("Updates\t%f\n", avg_updates );

    const char * base_name = basename( argv[0] );
    char time_buffer[BUFFER_SIZE];
    time_t t = time(NULL);
    struct tm * tmp = gmtime(&t);
    strftime(time_buffer, sizeof(time_buffer), "%T", tmp);

    fprintf( report_file, "%s,%s,%zu,%zu,%lf,%lu,%s,%d,%lld,%f,%f\n",
             base_name, gtype,
             G->num_verts, G->num_edges,
             running_time, num_comparisons, time_buffer, seed, res,
             avg_fringe_size,
             avg_updates );
    fclose( report_file );
    fclose(output_file);
    fclose(input_file);
    delete_graph(G);
    delete_graph(MST);

    return EXIT_SUCCESS;
}
