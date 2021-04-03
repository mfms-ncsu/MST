
#include "graph.h"

#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>
#include <libgen.h>
#include <limits.h>
#include <assert.h>

#define inf INT_MAX     // for infinity
#define BUFFER_SIZE 512

clock_t start_clock = 0;
clock_t exp_start_clock = 0;
clock_t exp_end_clock = 0;

char * gtype;
int seed;

int num_comparisons = 0;

void time_stamp(char * msg)
{
    printf("[%7.3f]  %s\n", (clock() - start_clock) / (double) CLOCKS_PER_SEC, msg );
}


/******************************************
* Union-Find Set Part
* make_set(), find_set(), union_set()
******************************************/

typedef struct uf_set {
    vertex p;       //father
    vertex rank;
} UNION_FIND_SET;

UNION_FIND_SET * ufset;

void make_set(vertex n)  // to initially make n sets index from 1 ~ n
{
  ufset = (UNION_FIND_SET * ) calloc( (n + 1), sizeof(UNION_FIND_SET) );
  for (vertex i = 1; i <= n; i++)
    {
      ufset[i].rank = 0;
      ufset[i].p = i;
    }
}

void init_sets( GRAPH * g ) {
  make_set( g->num_verts );
}

void delete_sets() {
  free( ufset );
}

vertex find_set(vertex x)  //find the root
{
    return (ufset[x].p == x) ? x: (ufset[x].p = find_set(ufset[x].p));
}

bool union_set(vertex a, vertex b)  // union the two set
{
    a = find_set(a);
    b = find_set(b);
    if (a == b) return false;
    if (ufset[a].rank > ufset[b].rank)
    {
        ufset[b].p = a;
    }
    else
    {
        ufset[a].p = b;
        if (ufset[a].rank == ufset[b].rank) ufset[b].rank++;
    }
    return true;
}
/////////////////



/////////////////
//Leftist Heap
///////////////

/*******************************************************************************************************
* struct of Leftist Heap node:
*
*   key -- node's key
*   l -- left son, r -- right son, father -- parent
*   dist -- the minimum distance that goes to a descendent which has no left son or right son
*******************************************************************************************************/
/* typedef struct Lheap_node { */
/*     int key; */
/*     int l, r, father; */
/*     int dist; */
/* } node; */

/**
 * Do this as parallel arrays instead to avoid memory allocation problems
 */

edge * left = NULL;
edge * right = NULL;
edge * father = NULL;
edge * dist = NULL;
edge * this_edge = NULL;

/******************************************
* marcos for convience in the leftist tree
******************************************/
#define left(a) left[a]
#define right(a) right[a]
#define dist(a) dist[a]
#define key(a) g->edge_array[this_edge[a]].weight
#define father(a) father[a]


int * PQ = NULL;

/***********************************************************************************
* this function returns the root of certain leftist tree x
***********************************************************************************/
int root(int x)
{
    if (x == 0) return x;
    while (father(x) != 0) x = father(x);
    return x;
}

/***********************************************************************************
* this funcion merges two leftist tree (a and b) and returns the new root
***********************************************************************************/
int merge(int a, int b, GRAPH * g)
{
  assert( a <= 2 * g->num_edges );
  assert( b <= 2 * g->num_edges );
    if (a == 0) return b;
    if (b == 0) return a;

    //it will make sure that -- a has smaller key and will be the new root
    num_comparisons++;
    if ( key(b) < key(a) ) {
        int t = a; a = b; b = t;
    }

#ifdef DEBUG
    printf( "-> merge, a = [%d,%d,%d,%d,%d] (%d), b = [%d,%d,%d,%d,%d] (%d)\n",
            father[a], left[a], right[a], dist[a], this_edge[a], a,
            father[b], left[b], right[b], dist[b], this_edge[b], b);
    printf( " edge[%d] = (%d,%d), weight = %d; edge[%d] = (%d,%d), weight = %d\n",
            this_edge[a],
            g->edge_array[this_edge[a]].vertex_one,
            g->edge_array[this_edge[a]].vertex_two,
            g->edge_array[this_edge[a]].weight,
            this_edge[b],
            g->edge_array[this_edge[b]].vertex_one,
            g->edge_array[this_edge[b]].vertex_two,
            g->edge_array[this_edge[a]].weight
            );
#endif

    int r = merge(right(a), b, g);
    right(a) = r; father(r) = a;

    if ( dist(right(a)) > dist(left(a)) ) //maintain the property of leftist tree
    {
        int t = left(a); left(a) = right(a); right(a) = t;
    }
    if ( right(a) == 0 ) dist(a) = 1;
    else dist(a) = dist(right(a)) + 1;
#ifdef DEBUG
    printf( "<- merge, a = [%d,%d,%d,%d,%d]\n",
            father[a], left[a], right[a], dist[a], this_edge[a]);
#endif
    return a;
}

int top(int x)      //returns the top of certain leftist tree(priority queue)
{
    return root(x);
}

/***********************************************************************************
* This function deletes the first element in the priority queue(leftist tree),
* and returns the new root of the tree
***********************************************************************************/
int pop(int root, GRAPH * g)
{
    int lson = left(root), rson = right(root);
    left(root) = right(root) = father(root) = 0;
    father(lson) = father(rson) = 0;
    root = merge(lson, rson, g);
    return root;
}

/**
 * Allocates and initializes all data related to leftist heaps, based on the
 * given graph. 
 */
static void init_leftist_heaps( GRAPH * g )
{
  left = (edge *) calloc( (2 * g->num_edges + 1), sizeof(edge));
  assert( left != NULL );
  right = (edge *) calloc( (2 * g->num_edges + 1), sizeof(edge));
  assert( right != NULL );
  father = (edge *) calloc( (2 * g->num_edges + 1), sizeof(edge));
  assert( father != NULL );
  dist = (edge *) calloc( (2 * g->num_edges + 1), sizeof(edge));
  assert( dist != NULL );
  this_edge = (edge *) calloc( (2 * g->num_edges + 1), sizeof(edge));
  assert( this_edge != NULL );
  PQ = (int *) calloc((g->num_verts + 1), sizeof(int));
  assert( PQ != NULL );
  for (int i = 1; i <= 2 * g->num_edges; i ++)
    {
      left(i) = right(i) = father(i) = 0;
      dist(i) = 0;
      this_edge[i] = (i - 1) % g->num_edges + 1;
    }
  //initial PQ(u) equals all the edges that incidents to u
  /***********************************************************************************
   * initially add stuffs to the leftist heaps(priority queues):
   * for each edge (u -> v)
   * add the edge index to priority queue PQ(u)
   * comment: each edge will appear twice in both PQ(u) and PQ(v)
   ***********************************************************************************/
  int temp_tree, index;
  for (int i = 1; i <= g->num_verts; i++)
    {
      temp_tree = 0;      //0 for NULL

      for (int j = 1; j <= g->vertex_array[i].num_incident_edges; j++)  // go through all edges incidents to vertex i
        {
          int edge_num = INCIDENT_EDGE(g, i , j);
#ifdef DEBUG
          printf( "adding edge %d [%d,%d]; v1 = %d, v2 = %d, weight = %d\n",
                  edge_num, i, j,
                  g->edge_array[edge_num].vertex_one,
                  g->edge_array[edge_num].vertex_two,
                  g->edge_array[edge_num].weight
                  );
#endif

          assert( g->edge_array[edge_num].vertex_one
                  != g->edge_array[edge_num].vertex_two );

          if (g->edge_array[edge_num].vertex_one == i)
            index = edge_num;
          else
            index = edge_num + g->num_edges;

          if (j == 1)
            temp_tree = index;
          else
            temp_tree = merge(temp_tree, index, g); //add the new node to the tree
        }
      PQ[i] = temp_tree; //PQ[i] means the leftist tree that vertex i belongs to
    }
}

static void delete_leftist_heaps( void ) {
  free( left );
  left = NULL;
  free( right );
  right = NULL;
  free( father );
  father = NULL;
  free( dist );
  dist = NULL;
  free( this_edge );
  this_edge = NULL;
  free( PQ );
  PQ = NULL;
}

/***********************************************************************************
* queue part
* the queue is stored in an array in the usual way:
* items are in locations head, ..., rear-1 or head, ..., n-1, 0, rear-1
* if head == rear the queue is either empty or full; a full queue does not
* cause problems in this application because there are never more than n
* components
***********************************************************************************/

bool * deleted ;
int * q, * pos;
int head, rear;
int queue_size;
bool queue_is_empty;

int remove_front( void )
{
  assert( ! queue_is_empty );
  int tmp = q[head];
  ++head; head %= queue_size;
  if ( head == rear ) queue_is_empty = true;
  return tmp;
}

void insert( int x )
{
  q[rear] = x;
  pos[x] = rear;
  deleted[rear] = false;
  ++rear; rear %= queue_size;
  queue_is_empty = false;
}

void init_queue( GRAPH * g ) {
  int n = g->num_verts;
  queue_size = n;
  deleted = (bool *) calloc((n + 1), sizeof(bool));
  assert( deleted != NULL );
  q = (int *) calloc((n + 1), sizeof(int));
  assert( q != NULL );
  pos = (int *) calloc((n + 1), sizeof(int));
  assert( pos != NULL);
  head = 0; rear = 0;
  queue_is_empty = true;
  for (int i = 1; i <= n; i++)
    {
      insert( i );
    }
}

void delete_queue( void ) {
  free( deleted );
  deleted = NULL;
  free( q );
  q = NULL;
  free( pos );
  pos = NULL;
}

/***********************************************************************************
* this function does the initializing job:
*   1. allocation of arrays of linked-list, union-find set and leftist-tree
*   2. initializing for the linked-list, union-find set and leftist-tree
***********************************************************************************/
void initialize( GRAPH * g )
{
  init_leftist_heaps( g );
  delete_adjacency_lists( g );
  init_sets( g );
  init_queue( g );
}

/*************************************************************
* Get the mininum edge that goes to a different
* component of u from PQ(u);
*************************************************************/
int Get_Min_Outgoing_Edge(GRAPH * g, int u)
{
    int current_edge;
    while (true)
    {
        if (PQ[u] == 0)
        {
            // PQ(u) is empty now, no more edges from uand still haven't found edge connecting different component
            deleted[pos[u]] = true;
            return 0;
        }
        int tmp = top(PQ[u]);                           // pick an edge (x -> y) in PQ(u)
        current_edge = this_edge[tmp];
        int x = g->edge_array[current_edge].vertex_one;
        int y = g->edge_array[current_edge].vertex_two;
        PQ[u] = pop(PQ[u], g);
        int set_x = find_set(x);                        // test whether connecting different components
        int set_y = find_set(y);
        if (set_x != set_y)
            return current_edge;
    }
    return current_edge;
}


/**********************************************
* merge Tree Tx and Ty
* merge PQ(x) and PQ(y)
**********************************************/
void Merge_Trees_and_Queues(GRAPH * g, int set_x, int set_y)
{
    union_set(set_x, set_y);
    int new_set = find_set(set_x);
    insert(new_set);
    int queue_u = root(PQ[set_x]);      //merge two priority queues
    int queue_v = root(PQ[set_y]);
    PQ[set_x] = PQ[set_y] = merge(queue_u, queue_v, g);
}

void delete_data_structures( void ) {
  delete_leftist_heaps();
  delete_sets();
  delete_queue();
}

/***********************************************************************************
*   Cheriton and Tarjan's Algorithm
*
*   MAIN ALGORITHM PART:
*
*   INITIALIZE();
*   while (more than one tree) {
*       pick some tree T;
*       select the mininum edge (x -> y) that connects T and some ohter tree T';
*       merge T and T';         // using Union-Find Set
*       merge PQ(x) and PQ(y);  // using Leftist Heap
*       add edge(x -> y) to the MST;
*   }
*
***********************************************************************************/
long long Cheriton_Tarjan(GRAPH * g, GRAPH * MST)
{
    initialize( g );    // for union-find set initializing, allocation of arrays, for both union-find sets and priority queues

    time_stamp( "Done initializing" );
    long long total_weight = 0;
    int num_components = g->num_verts;

    while (num_components > 1)
    {
      //      if ( queue_is_empty() ) break;
        int u = remove_front();    // pick some tree u
        if ( deleted[u] ) continue; // picked a deleted one

        int edge_index = Get_Min_Outgoing_Edge(g, u);   //select the minimum edge that goes to a different component

        if (edge_index == 0) {
          break;
        }

        int x = EDGE_AT(g, edge_index).vertex_one;
        int y = EDGE_AT(g, edge_index).vertex_two;
        int weight = EDGE_AT(g, edge_index).weight;
        int set_x = find_set(x);
        int set_y = find_set(y);

        int v = set_x ^ set_y ^ u;
        deleted[pos[v]] = true;

        Merge_Trees_and_Queues(g, set_x, set_y);

        add_edge(MST, x, y, weight); //add to the MST
        total_weight += weight;
        num_components--;
    }
    if ( num_components > 1 ) {
            printf("[Warning]  ** Not a connected graph! **\n");
            printf(" number of components = %d\n", num_components );
    }
    delete_data_structures();
    return total_weight;
}

void deal_comment(FILE * file)
{
    char dummy[BUFFER_SIZE];
    char c = getc(file);
    ungetc(c, file);
    if (c != 'c') return;
    gtype = (char *) calloc(BUFFER_SIZE, sizeof(char));
    fscanf(file, "%s%s", dummy, gtype);
    for (int i = 0; i < 6; i++)
    {
        fscanf(file, "%s", dummy);
        if (strcmp(dummy,"(desired)") == 0) i--;
    }
    fscanf(file, "%d", &seed);
}

int main ( int argc, char * argv[] )
{
    const char * input_file_name = argv[1];
    const char * output_file_name = argv[2];
    start_clock = clock();

    time_stamp("Reading input file.");
    FILE * input_file = fopen( input_file_name, "r");
    deal_comment(input_file);
    GRAPH * G = read_graph(input_file);
    GRAPH * MST = new_graph(G->num_verts, G->num_verts - 1);

    time_stamp("Starting MST.");
    exp_start_clock = clock();
    long long total_weight = Cheriton_Tarjan(G, MST);
    exp_end_clock = clock();

    time_stamp("Writing output file.");
    FILE * output_file = fopen( output_file_name, "w");
    fprintf(output_file, "c MST generated by Cheriton & Trajan's Algorithm using Lefist Heaps & Union-Find Set\n");
    write_graph(output_file, MST);

    time_stamp("Done. Cleaning up.");

    double running_time = (exp_end_clock - exp_start_clock) / (double) CLOCKS_PER_SEC;
    printf("total elapsed time : %7.3lf.\n",  running_time);
    printf("total number of comparisons : %d.\n", num_comparisons);
    printf("total weight : %lld.\n", total_weight);

    FILE * report_file = fopen(argv[3], "a");
    const char * base_name = basename( argv[0] );
    char time_buffer[BUFFER_SIZE];
    time_t t = time(NULL);
    struct tm * tmp = gmtime(&t);
    strftime(time_buffer, sizeof(time_buffer), "%T", tmp);

    fprintf( report_file, "%s,%s,%d,%d,%lf,%d,%s,%d,%lld\n",
             base_name, gtype,
             G->num_verts, G->num_edges,
             running_time, num_comparisons, time_buffer, seed, total_weight);
    fclose( report_file );
    fclose(output_file);
    fclose(input_file);
    delete_graph( G );
    delete_graph( MST );
    return EXIT_SUCCESS;
}

/*  [Last modified: 2021 04 03 at 13:29:17 GMT] */
