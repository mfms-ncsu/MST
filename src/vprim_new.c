#include "graph.h"

#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>
#include <libgen.h>
#include <limits.h>
#include <math.h>

#define BUFFER_SIZE 512
#define C 10000000
#define inf 0x3f3f3f3f

clock_t start_clock = 0;
clock_t exp_start_clock = 0;
clock_t exp_end_clock = 0;


vertex * pre = NULL;
bool * done = NULL;
int * val;
char * gtype;

int seed;

int num_comparisons = 0;

void time_stamp(char * msg)
{
    printf("[%7.3f]  %s", (clock() - start_clock) / (double) CLOCKS_PER_SEC, msg );
}

/* The dimension of the aux tree at a node */
#define ADIM(dim) (((dim)+1) >> 1)

/* The dimension of the children of a node */
#define CDIM(dim) ((dim) >> 1)

/* The index of the child that contains i [sort of like i/sqrt(n)] */
#define hibits(i, dim)  ((i) >> (CDIM(dim)))

/* The location within the child that contains i [sort of like i % sqrt(n)] */
#define lobits(i, dim)  ((i) & ((1 << CDIM(dim)) - 1));

typedef struct tree_node {
    int val;
    int pos;
} node;

typedef struct VEB_Node {
    node min, max;
    struct VEB_Node * aux;
    struct VEB_Node  * * children;
    int dim;
} veb_node;

typedef struct {
    int dim;
    veb_node * root;
} veb;

veb * T = NULL;

veb_node * Create_VEB_Node(int dim)
{
    if (dim == 0)
        return NULL;
    veb_node * v = (veb_node *)malloc(sizeof(veb_node));
    v->max.val = v->max.pos = -1;
    v->min.val = v->min.pos = 1 << dim ;
    v->aux = NULL;
    v->children = NULL;
    if (dim == 1)
        return v;
    int adim = ADIM(dim);
    int cdim = CDIM(dim);
    int num_child =( 1 << adim ) ;
    v->children = (veb_node **)malloc((num_child) * sizeof(veb_node *));
    for (int i = 0; i < num_child; i++)
    {
        v->children[i] = NULL;//Create_Node(cdim);
    }
    v->aux = NULL;//Create_Node(adim);
    return v;
}

void Create_VEB(veb * v, int dim)
{
    v->dim = dim;
    v->root = Create_VEB_Node(dim);
}

bool Empty(veb_node * v)
{
    if (v == NULL) return true;
    return v->max.val < v->min.val;
}


void Insert_r(veb_node * v, node x, int dim)
{

  //  printf("before del : %d\n",v->min.val);
   // if (dim == 0) return;
    if (Empty(v)) // v is empty
    {
        if (v==NULL) v = Create_VEB_Node(dim);
        v->min = x;
        v->max = x;
        return;
    }

    if (v->max.val == v->min.val) {
        if (x.val < v->min.val)
            v->min = x;
        else
            v->max = x;
        return;
    }
    if (x.val < v->min.val) {
        node t = x; x = v->min; v->min = t;
    }
    else if (x.val > v->max.val) {
        node t = x; x = v->max; v->max = t;
    }
    int cdim = CDIM(dim);
    int adim = ADIM(dim);
    int j = hibits(x.val, dim);
    int k = lobits(x.val, dim);
    printf("# %d   high: %d, low: %d\n", x.val, j , k);
    node tmp = x;
    tmp.val = k;
   // if (dim == 1) {
        //puts("#");
    //    return;
    //}
    if (v->children[j] == NULL)
    {
        //printf("^");
        v->children[j] = Create_VEB_Node(cdim);
    }
    Insert_r(v->children[j], tmp, cdim);
    if (v->children[j]->min.val == v->children[j]->max.val)
    {
        tmp.pos = j; tmp.val = j;
        if (v->aux == NULL) v->aux = Create_VEB_Node(adim);
        Insert_r(v->aux, tmp ,adim);
    }
}

void Insert(veb * v, node i)
{
    if (v->root == NULL) v->root = Create_VEB_Node(v->dim);
    Insert_r(v->root, i, v->dim);
}

void Remove_r(veb_node * v, node x, int dim)
{
    //if (dim == 0)
        //return ;
    if (dim <= 1)
    {
        v->min.val = (1 << (dim)) ;
        v->max.val = -1; // indicates the tree is empty
        return;
    }

    //printf("before del : %d %d\n",v->min.val, dim);
   // if (dim == 0) return;
   //if (x.val <1) return;
     //printf("* %d\n", x.val);

    if (v->min.val == v->max.val && v->max.val == x.val)
    {
        puts("con 1");
        v->min.val = (1 << (dim)) ;
        v->max.val = -1; // indicates the tree is empty
        return;
    }
    int cdim = CDIM(dim);
    int adim = ADIM(dim);

    if (x.val == v->min.val )
    {
        puts("con 2");
        printf("c %d %d\n", v->min.val, v->max.val);
        if (Empty(v->aux))
        {
            printf("con 2.1\n");
            v->min = v->max;
            return;
        }
        else
        {
            printf("con 2.2\n");
            if (v->children[v->aux->min.val] == NULL) v->children[v->aux->min.val] = Create_VEB_Node(cdim);
            x = v->children[v->aux->min.val]->min;
            int j = v->aux->min.val;
            int k = v->children[v->aux->min.val]->min.val;
            v->min.val = (j << cdim) + k;
            v->min.pos = v->children[v->aux->min.val]->min.pos;
        }
    }
    if (x.val == v->max.val)
    {
        puts("con 3");
        if (Empty(v->aux))
        {
            v->max = v->min;
            return;
        }
        else
        {
            if (v->children[v->aux->max.val] == NULL) v->children[v->aux->max.val] = Create_VEB_Node(cdim);
            x = v->children[v->aux->max.val]->max;
            int j = v->aux->max.val;
            int k = v->children[v->aux->max.val]->max.val;
            v->max.val = (j << cdim) + k;
            v->max.pos = v->children[v->aux->max.val]->max.pos;
        }
    }
    int j = hibits(x.val, dim);
    int k = lobits(x.val, dim);
    printf("%d high: %d, low: %d dim : %d\n", x.val, j , k, dim);
    node tmp = x;
    tmp.val = k;
    //if (dim <= 0) return;
    if (v->children[j] != NULL)
        Remove_r(v->children[j], tmp, cdim);

   // else return;
    if (Empty(v->children[j]))
    {
        tmp.pos = j; tmp.val = j;
        if (v->aux != NULL) Remove_r(v->aux, tmp ,adim);
    }
    //if (T->root == v) printf("del min :  %d\n", v->min.val);
   // printf("after del : %d %d\n",v->min.val, dim);
}

void Remove(veb * v, node i)
{
    Remove_r(v->root, i, v->dim);
}


int Get_Min(veb * T)
{
    return T->root->min.pos;
}


void Delete_Min(veb * v)
{

    Remove(v, v->root->min);

}

void Decrease_Key(veb * v, int x, int newkey)
{
    node tmp;
    tmp.pos = x;
    tmp.val = val[x];
    Remove(v, tmp);
    tmp.val = newkey;
    Insert(v, tmp);
}

void initialize(GRAPH * g, vertex n)
{
    pre = (vertex *) malloc( (n + 1) * sizeof(vertex) );
    done = (bool *) malloc( (n + 1) * sizeof(bool));
    val = (int *) malloc( (n + 1) *  sizeof(int));
    T = (veb *)malloc(sizeof(veb));

    int t = g->edge_array[1].weight;

    for (int i = 2; i <= g->num_edges; i++)
    {
        if (g->edge_array[i].weight > t)
            t = g->edge_array[i].weight;
    }
    t = ceil( log((double)t) / log(2.0) ) + 1;
    Create_VEB(T, t);

}

long long vprim(GRAPH * g, GRAPH * MST)
{
    vertex n = g->num_verts;
    initialize(g, n);
    int src = 1;
    node tmp; tmp.val = 0; tmp.pos = src;
    Insert(T, tmp);
    val[src] = 0;
    for (vertex i = 1; i <= n; i++)
    {

        done[i] = false;
        if (i != src)
        {
            val[i] = inf;
        }
    }
    long long res = 0;
    for (vertex i = 1; i <= n; i++)
    {
        vertex u = Get_Min(T);
//#ifdef DEBUG
        printf("sel : %d   val : %d --> %x\n", u, val[u], T->root->min.val);
//#endif
        Delete_Min(T);
        if (u == 0 || val[u] == inf) {
            puts("Warning: Not a connected graph.");
            break;
        }
        done[u] = true;
       // inf  = 0;
        res += val[u];
        if (u != src) add_edge(MST, pre[u], u , val[u]);
        //puts("inserting...");
        for (edge j = 1; j <= g->vertex_array[u].num_incident_edges; j++)
        {
            edge cur_edge = INCIDENT_EDGE(g, u, j);
            vertex v = OTHER_END(g, cur_edge, u);
            edge_weight weight = g->edge_array[cur_edge].weight;
            if (!done[v])
            {
                num_comparisons++;
                if (weight < val[v])
                {
                    node tmp; tmp.pos = v; tmp.val = weight;
                    if (val[v] == inf) Insert(T, tmp);
                    else Decrease_Key(T, v, weight);
                    pre[v] = u;
                    val[v] = weight;
#ifdef DEBUG
                    printf("# %d %d\n", v , weight);
#endif
                }
            }
        }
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
}

int main ( int argc, char * argv[] )
{
    const char * input_file_name = argv[1];
    const char * output_file_name = argv[2];

    start_clock = clock();

    time_stamp("Reading input file.\n");
    FILE * input_file = fopen( input_file_name, "r");
    deal_comment(input_file);
    GRAPH * G = read_graph(input_file);
    GRAPH * MST = new_graph(G->num_verts, G->num_verts - 1);

    time_stamp("Starting MST.\n");
    exp_start_clock = clock();
    long long res = vprim(G, MST);
    exp_end_clock = clock();

    time_stamp("Writing output file.\n");
    FILE * output_file = fopen( output_file_name, "w");
    fprintf(output_file, "c MST generated by Prim's Algorithm using Van Emde Boas Tree\n");
    write_graph(output_file, MST);

    time_stamp("Done. Cleaning up.\n");

    double running_time = (exp_end_clock - exp_start_clock) / (double) CLOCKS_PER_SEC;
    printf("total elapsed time : %7.3lf.\n",  running_time);
    printf("total number of comparisons : %d.\n", num_comparisons);
    printf("total weight : %lld.\n", res);

    FILE * report_file = fopen(argv[3], "a");
    const char * base_name = basename( argv[0] );
    char time_buffer[BUFFER_SIZE];
    time_t t = time(NULL);
    struct tm * tmp = localtime(&t);
    strftime(time_buffer, BUFFER_SIZE, "%F %T", tmp);

    fprintf( report_file, "%s,%s,%d,%d,%lf,%d,%s,%d\n",
             base_name, gtype,
             G->num_verts, G->num_edges,
             running_time, num_comparisons, time_buffer, seed );
    fclose( report_file );

    fclose(output_file);
    fclose(input_file);
    delete_graph( G );
    delete_graph( MST );


    return EXIT_SUCCESS;
}

/*  [Last modified: 2021 04 03 at 13:53:28 GMT] */
