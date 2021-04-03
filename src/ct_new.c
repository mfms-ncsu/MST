#include "graph.h"

#include <assert.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>
#include <libgen.h>
#include <limits.h>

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
    printf("[%7.3f]  %s", (clock() - start_clock) / (double) CLOCKS_PER_SEC, msg );
}


/******************************************
* Union-Find Set Part
* make_set(), find_set(), union_set()
******************************************/

typedef struct uf_set {
    vertex p;       //father
    vertex rank;
    vertex count;   // # elements in the set
} UNION_FIND_SET;

UNION_FIND_SET * ufset;

void make_set(vertex n)  // to initially make n sets index from 1 ~ n
{
    ufset = (UNION_FIND_SET * ) malloc( (n + 1) * sizeof(UNION_FIND_SET) );
    for (vertex i = 1; i <= n; i++)
    {
        ufset[i].rank = 0;
        ufset[i].p = i;
        ufset[i].count = 1;
    }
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
        ufset[a].count += ufset[b].count;
    }
    else
    {
        ufset[a].p = b;
        ufset[b].count += ufset[a].count;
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
typedef struct Lheap_node {
    int key;
    int l, r;
    int dist;
} node;


/******************************************
* marcos for convience in the leftist tree
******************************************/
#define left(a) tree[a].l
#define right(a) tree[a].r
#define dist(a) tree[a].dist
#define key(a) g->edge_array[tree[a].key].weight


node * tree = NULL;
int * PQ = NULL;

/***********************************************************************************
* this function returns the root of certain leftist tree x
***********************************************************************************/

/***********************************************************************************
* this funcion merges two leftist tree (a and b) and returns the new root
***********************************************************************************/
int merge(int a, int b, GRAPH * g)
{
    if (a == 0) return b;
    if (b == 0) return a;

    //it will make sure that -- a has smaller key and will be the new root
    num_comparisons++;
    if ( key(b) < key(a) ) {
        int t = a; a = b; b = t;

    }

    int r = merge(right(a), b, g);
    right(a) = r;

    if ( dist(right(a)) > dist(left(a)) ) //maintain the property of leftist tree
    {
        int t = left(a); left(a) = right(a); right(a) = t;
    }
    if ( right(a) == 0 ) dist(a) = 0;   //update the distance
    else dist(a) = dist(right(a)) + 1;
    return a;
}



/***********************************************************************************
* This function deletes the first element in the priority queue(leftist tree),
* and returns the new root of the tree
***********************************************************************************/
int pop(int root, GRAPH * g)
{
    int lson = left(root), rson = right(root);
    left(root) = right(root) = 0;
    root = merge(lson, rson, g);
    return root;
}

/***********************************************************************************
* this is the linked-list part
* linked-list is used in choosing the component each time
* we have an array, k-th element of whose goes to a linked-list of
* all the components that has size k, we call it -- linked-list(k)
***********************************************************************************/
int iter;
int * head = NULL;  //head[k] means the head of linked-list(k)
int * next = NULL;  //next node
int * pre = NULL;   //previous node


/***********************************************************************************
* this function will pick the component who has the smallest size
* returns its index
* n is the initial # of vertices
***********************************************************************************/
int pick(int n)
{
    for (; iter <= n; iter++)
    {
        if (head[iter] == n + iter) continue; // linked-list(k) is empty
        return find_set(head[iter]);
    }
    return 0;
}

/***********************************************************************************
* this function will add componet x
* to the linked-list(k)
***********************************************************************************/
void insert(int x, int k) // insert component x to linked-list(k)
{
    next[x] = head[k];
    pre[x] = pre[head[k]];
    next[pre[x]] = x;
    pre[next[x]] = x;
    head[k] = x;
}

/***********************************************************************************
* this function will delete certain component x from the linked-list
* n is the initial # of vertices
***********************************************************************************/
void kick(int x, int n)
{
    // component x(to be deleted) might be the head of some linked-list
    // so modifications should be made
    if (n < pre[x])
    {
        head[pre[x] - n] = next[x];
    }
    next[pre[x]] = next[x];
    pre[next[x]] = pre[x];
}





/***********************************************************************************
* this function does the initializing job:
*   1. allocation of arrays of linked-list, union-find set and leftist-tree
*   2. initializing for the linked-list, union-find set and leftist-tree
***********************************************************************************/
void initialize(GRAPH * g, int n, int m)
{
    head = (int *) malloc((2 * n + 1) * sizeof(int));
    assert( head != NULL );
    next = (int *) malloc((2 * n + 1) * sizeof(int));
    assert( next != NULL );
    pre = (int *) malloc((2 * n + 1) * sizeof(int));
    assert( pre != NULL );
    PQ = (int *) malloc((n + 1) * sizeof(int));
    assert( PQ != NULL );

    //initializing the linked-list
    for (int i = 1; i <= n; i++)
    {
        head[i] = n + i;
        next[n + i] = n + i;
        pre[n + i] = n + i;
    }
    //initially insert every component to linked-list(1)
    for (int i = 1; i <= n; i ++)
    {
        insert(i, 1);
    }

    //this is an iterator that goes through the array of linked-lists to pick a component
    iter = 1;

    //union-find set initializing
    make_set(n);

    //leftist tree initializing
    tree = (node *) malloc( (2 * m + 1) * sizeof(node));
    assert( tree != NULL );
    for (int i = 1; i <= (m << 1) ; i ++)
    {
        left(i) = right(i) = 0;
        dist(i) = 0;
        tree[i].key = (i - 1) % m + 1;
    }
    //initial PQ(u) equals all the edges that incidents to u
    /***********************************************************************************
    * initially add stuffs to the leftist heaps(priority queues):
    * for each edge (u -> v)
    * add the edge index to priority queue PQ(u)
    * comment: each edge will appear twice in both PQ(u) and PQ(v)
    ***********************************************************************************/
    int temp_tree, index;
    for (int i = 1; i <= n; i++)
    {
        temp_tree = 0;      //0 for NULL

        for (int j = 1; j <= g->vertex_array[i].num_incident_edges; j++)  // go through all edges incidents to vertex i
        {
            int edge_num = INCIDENT_EDGE(g, i , j);

            if (g->edge_array[edge_num].vertex_one == i)
                index = edge_num;
            else
                index = edge_num + m;

            if (j == 1)
                temp_tree = index;
            else
                temp_tree = merge(temp_tree, index, g); //add the new node to the tree
        }
        PQ[i] = temp_tree; //PQ[i] means the leftist tree that vertex i belongs to
    }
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
            kick(u, g->num_verts);
            return 0;
        }
        int tmp = PQ[u];                           // pick an edge (x -> y) in PQ(u)
        current_edge = tree[tmp].key;
        int x = g->edge_array[current_edge].vertex_one;
        int y = g->edge_array[current_edge].vertex_two;
        PQ[u] = pop(PQ[u], g);
        int set_x = find_set(x);                        // test whether connecting different components
        int set_y = find_set(y);
        if (set_x != set_y)
            return current_edge;
        //free(&g->edge_array[current_edge]);
    }
    return current_edge;
}


/**********************************************
* merge Tree Tx and Ty
* merge PQ(x) and PQ(y)
**********************************************/
void Merge_Trees_and_Queues(GRAPH * g, int set_x, int set_y)
{
    kick(set_x, g->num_verts);     //delete two old sets, insert the new set
    kick(set_y, g->num_verts);
    union_set(set_x, set_y);
    int new_set = find_set(set_x);
    int new_size = ufset[new_set].count;
    insert(new_set, new_size);

    int queue_u = PQ[set_x];      //merge two priority queues
    int queue_v = PQ[set_y];
    PQ[set_x] = PQ[set_y] = merge(queue_u, queue_v, g);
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
    int n = g->num_verts;   // n = # vertices
    int m = g->num_edges;   // m = # edges
    initialize(g, n, m);    // for union-find set initializing, allocation of arrays, for both union-find sets and priority queues

    long long res = 0;
    int num_components = n;

    while (num_components > 1)
    {
        int u = pick(n);    // pick some tree u

        int edge_index = Get_Min_Outgoing_Edge(g, u);   //select the minimum edge that goes to a different component

        if (edge_index == 0) {
            printf("[Warning]  ** Not a connected graph! **\n");
            return res;
        }

        int x = EDGE_AT(g, edge_index).vertex_one;
        int y = EDGE_AT(g, edge_index).vertex_two;
        int weight = EDGE_AT(g, edge_index).weight;
        int set_x = find_set(x);
        int set_y = find_set(y);

        Merge_Trees_and_Queues(g, set_x, set_y);

        add_edge(MST, x, y, weight); //add to the MST
        res += weight;
        num_components--;
        //free(&g->edge_array[edge_index]);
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
    long long res = Cheriton_Tarjan(G, MST);
    exp_end_clock = clock();

    time_stamp("Writing output file.\n");
    FILE * output_file = fopen( output_file_name, "w");
    fprintf(output_file, "c MST generated by Cheriton & Trajan's Algorithm using Lefist Heaps & Union-Find Set\n");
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
    struct tm * tmp = gmtime(&t);
    strftime(time_buffer, sizeof(time_buffer), "%T", tmp);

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

/*  [Last modified: 2021 04 03 at 13:29:18 GMT] */
