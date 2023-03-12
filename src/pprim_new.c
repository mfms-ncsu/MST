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

vertex * pre = NULL;
bool * done = NULL;
char * gtype;

int seed;

int num_comparisons = 0;

void print_usage(char * prog_name) {
    printf("Usage: %s INPUT_FILE OUTPUT_FILE REPORT_FILE\n", prog_name);
    printf("       INPUT_FILE is a graph in gph format\n");
    printf("       OUTPUT_FILE is a minimum spanning tree of the graph in gph format\n");
    printf("       REPORT_FILE is opened in append mode - a csv line is added with\n");
    printf("        graph_name, type, num_vertices, num_edges, runtime, num_comparisons"
           ", current_time (GMT), seed, MST weight\n");
}

void time_stamp(char * msg)
{
    printf("[%7.3f]  %s", (clock() - start_clock) / (double) CLOCKS_PER_SEC, msg );
}

typedef struct Pairing_Heap_Node {
    int prev, next, child;
    int key;
} node;

node * tree = NULL;
int root;
int * tmp = NULL;

#define prev(x) tree[x].prev
#define next(x) tree[x].next
#define child(x) tree[x].child
#define index(x) tree[x].index
#define key(x) tree[x].key

/*********************************
 * x is assumed NOT NULL
 * x->next MUST be NULL
 * links x and y, maintain the heap
 * return the new root
*********************************/
int merge(int x, int y)
{
    if (y == 0) return x;
    num_comparisons++;
    if (key(x) <= key(y))
    {
        prev(y) = x;
        next(x) = next(y);
        if (next(x) != 0)
            prev(next(x)) = x;
        next(y) = child(x);
        if (next(y) != 0)
            prev(next(y)) = y;
        child(x) = y;
        return x;
    }
    else
    {
        prev(y) = prev(x);
        prev(x) = y;
        next(x) = child(y);
        if (next(x) != 0)
            prev(next(x)) = x;
        child(y) = x;
        return y;
    }
}

void insert(int index, int key)
{
    key(index) = key;
    child(index) = prev(index) = next(index) = 0;
    if (root == 0)
        root = index;
    else
        root = merge(root, index);
}

int Combine_Siblings(int p)
{
    if (next(p) == 0)
        return p;
    int num, i, j;
    for (num = 0; p != 0; num++)
    {
        tmp[num] = p;
        next(prev(p)) = 0;
        p = next(p);
    }
    tmp[num] = 0;
    for (i = 0; i + 1 < num; i += 2 )
    {
        tmp[i] = merge(tmp[i], tmp[i + 1]);
    }
    j = i - 2;
    if (j == num - 3)
        tmp[j] = merge(tmp[j], tmp[j + 2]);
    for ( ; j >= 2; j -= 2)
    {
        tmp[j - 2] = merge(tmp[j - 2], tmp[j]);
    }
    return tmp[0];
}

int Delete_Min()
{
    if (root == 0) return 0;
    int new_root = 0;
    if (child(root) != 0)
    {
        new_root = Combine_Siblings(child(root));
    }
    root = new_root;
    return new_root;
}

int Get_Min()
{
    return root;
}

void Decrease_Key(int x, int new_key)
{
    if (x == 0) return;
    //if (key(x) < new_key) return;
    key(x) = new_key;
    if (x == root) return;
    if (next(x) != 0)
        prev(next(x)) = prev(x);
    if (child(prev(x)) == x) // if tmp is the first child
        child(prev(x)) = next(x);
    else
        next(prev(x)) = next(x);
    next(x) = 0;
    root = merge(root, x);
}

void initialize(vertex n)
{
    pre = (vertex *) malloc( (n + 1) * sizeof(vertex) );
    done = (bool *) malloc( (n + 1) * sizeof(bool));
    tmp = (int *) malloc( (n + 1) * sizeof(int));
    tree = (node *) malloc( (n + 1) * sizeof(node));
    root = 0;
}

long long pprim(GRAPH * g, GRAPH * MST)
{
    vertex n = g->num_verts;
    initialize(n);
    vertex src = 1;
    insert(src, 0);
    for (vertex i = 1; i <= n; i++)
    {
        done[i] = false;
        if (i != src) insert(i, inf);
    }
    long long res = 0;
    for (vertex i = 1; i <= n; i++)
    {
        vertex u = Get_Min();
        Delete_Min();
        if (u == 0 || key(u) == inf) {
            printf("[Warning]  ** Not a connected graph! **\n");
            return res;
        }
        done[u] = true;
        res += key(u);
        if (u != src) add_edge(MST, pre[u], u , key(u));
        for (edge j = 1; j <= g->vertex_array[u].num_incident_edges; j++)
        {
            edge cur_edge = INCIDENT_EDGE(g, u, j);
            vertex v = OTHER_END(g, u, cur_edge);
            edge_weight weight = g->edge_array[cur_edge].weight;
            if (!done[v])
            {
                num_comparisons++;
                if (weight < key(v))
                {
                    pre[v] = u;
                    Decrease_Key(v, weight);
                }
            }
        }
    }
    return res;
}

/**
 * @deprecated - see graph.c
 */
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
}

int main ( int argc, char * argv[] )
{
    if ( argc < 4 ) {
        print_usage(argv[0]);
        return EXIT_FAILURE;
    }
    const char * input_file_name = argv[1];
    const char * output_file_name = argv[2];

    start_clock = clock();

    time_stamp("Reading input file.\n");
    FILE * input_file = fopen( input_file_name, "r");
    GRAPH * G = read_graph(input_file);
    GRAPH * MST = new_graph(G->num_verts, G->num_verts - 1);

    time_stamp("Starting MST.\n");
    exp_start_clock = clock();
    long long res = pprim(G, MST);
    exp_end_clock = clock();

    time_stamp("Writing output file.\n");
    FILE * output_file = fopen( output_file_name, "w");
    fprintf(output_file, "c MST generated by Prim's Algorithm using Pairing Heaps\n");
    write_graph(output_file, MST);

    time_stamp("Done. Cleaning up.\n");

    double running_time = (exp_end_clock - exp_start_clock) / (double) CLOCKS_PER_SEC;
    printf("total elapsed time: %7.3lf\n",  running_time);
    printf("total number of comparisons: %d\n", num_comparisons);
    printf("total weight: %lld\n", res);

    FILE * report_file = fopen(argv[3], "a");
    const char * base_name = basename( argv[0] );
    char time_buffer[BUFFER_SIZE];
    time_t t = time(NULL);
    struct tm * tmp = gmtime(&t);
    strftime(time_buffer, sizeof(time_buffer), "%F %T", tmp);

    /**
     * @todo need to harvest gtype somehow; no longer done for two reasons:
     *         - deal_comment is deprecated
     *         - nextgen and delaunay-triangulation don't have this
     *           information in a comment
     */
    fprintf( report_file, "%s,%s,%d,%d,%lf,%d,%s,%d,%lld\n",
             base_name, gtype,
             G->num_verts, G->num_edges,
             running_time, num_comparisons, time_buffer, seed, res);
    fclose( report_file );

    fclose(output_file);
    fclose(input_file);
    delete_graph( G );
    delete_graph( MST );

    return EXIT_SUCCESS;
}

/*  [Last modified: 2021 04 03 at 13:53:30 GMT] */
