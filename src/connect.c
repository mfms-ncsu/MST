#include "graph.h"

#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>

#define inf 0x3f3f3f3f

bool * vis;
GRAPH * G;

void dfs(int u)
{
    vis[u] = 1;
    printf("dfs :# %d\n", u);
    for (int i = 1; i <= G->vertex_array[u].num_incident_edges; i++)
    {
        int index = INCIDENT_EDGE(G, u , i);
        int v = OTHER_END(G, index, u);
        if (!vis[v]) dfs(v);
    }
}

int main (int argc, char * argv[])
{
    const char * input_file_name = argv[1];
    FILE * input_file = fopen( input_file_name, "r");
    G = read_graph(input_file);
    vis = (bool *)malloc( (G->num_verts + 1) * sizeof(bool) );
    int num_components = 0;
    memset(vis, 0 , sizeof(vis));
    for (int i = 1; i <= G->num_verts; i++)
    {
        if (!vis[i])
        {
            dfs(i);
            num_components++;
            printf("new comp # %d\n",i);
        }
    }
    printf("# of components: %d.\n", num_components);
    return 0;
}

/*  [Last modified: 2021 04 03 at 13:53:31 GMT] */
