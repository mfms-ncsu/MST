import java.io.File;
import java.io.FileNotFoundException;
import java.util.Scanner;

/**
 * This class defines a contractable adjacency list graph that is
 * also more space-efficient than GraphAdjList. However, input with
 * this sort of graph takes significantly longer. Everything is
 * implemented as arrays instead of lists. Moreover, edges are
 * implemented as 3-element arrays instead of objects.
 * <p>
 * To contract the graph, simply indicate which new vertex each old
 * vertex should be contracted into by using the setComponent method.
 * Upon calling the contract method, all of the vertices in each
 * component will be grouped together into a single vertex, and
 * any edges between vertices in the same component will be removed.
 */
public class GraphAdjListContractable {

    /**
     * An array of arrays for the adjacency lists.
     */
    private int[][] adj;
    /**
     * An array of the vertices in the graph.
     */
    private Vertex[] vertices;
    /**
     * An array of the edges in the graph. Each edge is undirected,
     * and represented by a tuple that gives the indices of the two
     * vertices in the vertex list, then the weight.
     */
    private long[][] edges;
    /**
     * The number of vertices in the graph.
     */
    private int numVertices;
    /**
     * The number of edges in the graph.
     */
    private int numEdges;
    /**
     * The number of edges added so far to the graph.
     */
    private int edgeCount;
    /**
     * The number of edges added to each vertex list so far.
     */
    private int[] adjCounts;
    /**
     * An array to keep track of which component each vertex
     * belongs to.
     */
    private int[] components;

    /**
     * Initializes an empty adjacency list graph.
     */
    public GraphAdjListContractable() {
        this.numVertices = 0;
        this.numEdges = 0;
        this.edgeCount = 0;
    }

    /**
     * Allocates the memory for the list of vertices, list
     * of edges, and adjacency list.
     *
     * @param n            - The number of vertices in the graph.
     * @param m            - The number of edges in the graph.
     * @param adjListSizes - The number of entries in each adjacency
     *                     list.
     */
    private void allocateMemory(int n, int m, int[] adjListSizes) {
        this.numVertices = n;
        this.numEdges = m;

        // Allocate the array of vertices.
        this.vertices = new Vertex[n];
        // Allocate the array of edges.
        this.edges = new long[m][3];
        // Allocate an array for the adjacency list.
        this.adj = new int[n][];
        // Allocate the adjacency list count array.
        this.adjCounts = new int[n];
        // Allocate the components array.
        this.components = new int[n];

        // Allocate the array for each vertex's adjacency list,
        // initialize the list of vertices, and initialize the
        // list of components.
        for (int i = 0; i < n; i++) {
            this.vertices[i] = new Vertex(i);
            this.adj[i] = new int[adjListSizes[i]];
            this.components[i] = -1;
        }
    }

    /**
     * Returns the vertex that the given edge connects the given
     * vertex to.
     *
     * @param e - The edge whose endpoints are being examined.
     * @param u - One of the endpoints of the edge.
     * @return The other endpoint of the edge.
     */
    public Vertex opposite(long[] e, Vertex u) {
        // If the given vertex is the first endpoint, return the second.
        if (e[0] == u.getIndex()) {
            return this.vertices[(int) e[1]];
        }
        // Otherwise, return the first endpoint.
        return this.vertices[(int) e[0]];
    }

    /**
     * Adds the given undirected, weighted edge to the graph.
     *
     * @param u - The number of the vertex that is one of the endpoints.
     * @param v - The number of the vertex that is the other endpoint.
     * @param w - The weight of the edge.
     */
    public void insertEdge(int u, int v, long w) {
        // Add the edge to the adjacency lists for both u-1 and v-1.
        this.adj[u - 1][this.adjCounts[u - 1]++] = this.edgeCount;
        this.adj[v - 1][this.adjCounts[v - 1]++] = this.edgeCount;

        // Add the edge to the list of edges and increment the edge count.
        this.edges[this.edgeCount][0] = u - 1;
        this.edges[this.edgeCount][1] = v - 1;
        this.edges[this.edgeCount++][2] = w;
    }

    /**
     * Returns the adjacency list for the given vertex.
     *
     * @param v - The vertex whose adjacency list is to be returned.
     * @return The adjacency list for the given vertex.
     */
    public int[] getAdjList(Vertex v) {
        return this.adj[v.getIndex()];
    }

    /**
     * Returns the list of vertices for the graph.
     *
     * @return The list of vertices for the graph.
     */
    public Vertex[] getVertices() {
        return this.vertices;
    }

    /**
     * Returns the number of vertices in the graph.
     *
     * @return - int representing number of vertices
     */
    public int getNumVertices() {
        return this.numVertices;
    }

    /**
     * Returns the number of edges in the graph.
     *
     * @return - int representing number of edges
     */
    public int getNumEdges() {
        return this.numEdges;
    }

    /**
     * Returns the edge at the given index in the graph.
     *
     * @param e - The index of the desired edge in the edge list.
     * @return The edge at the given index in the graph.
     */
    public long[] getEdge(int e) {
        return this.edges[e];
    }

    /**
     * Sets the component of the given vertex to the given value.
     *
     * @param v - The vertex whose component is to be changed.
     * @param c - The new component value for the vertex.
     */
    public void setComponent(Vertex v, int c) {
        this.components[v.getIndex()] = c;
    }

    /**
     * Returns the component of the given vertex.
     *
     * @param v - The vertex whose component is to be returned.
     * @return The component of the given vertex.
     */
    public int getComponent(Vertex v) {
        return this.components[v.getIndex()];
    }

    /**
     * Contracts the graph according to the components indicated by
     * the values in the components array. Each component is reduced
     * to a single vertex, and an edge connects two vertices if and
     * only if an edge connected to vertices within those components
     * before the contraction.
     *
     * @param numComponents - The number of components in the graph.
     */
    public void contract(int numComponents) {

        // Initialize a bunch of temporary values, or wipe existing
        // ones, to facilitate updating the graph.
        Vertex[] vs = new Vertex[numComponents];
        int[][] a = new int[numComponents][];
        int[] adjLengths = new int[numComponents];
        this.numEdges = 0;
        this.adjCounts = new int[numComponents];
        this.edgeCount = 0;

        // Traverse the current graph to understand its structure,
        // which is needed to allocate the new arrays.
        for (int i = 0; i < this.numVertices; i++) {

            // Count how many edges will be in the adjacency list of each
            // of the vertices in the new graph.
            int component = this.components[i];
            for (int j = 0; j < adj[i].length; j++) {
                // Increment the adjacency list length for both endpoints of
                // any edge that crosses between components. If v < i, then
                // this edge has already been checked, so don't count it.
                int v = this.opposite(this.edges[this.adj[i][j]], this.vertices[i]).getIndex();
                int otherComponent = this.components[v];
                if (component != otherComponent && i < v) {
                    this.numEdges++;
                    adjLengths[component]++;
                    adjLengths[otherComponent]++;
                }
            }
        }

        // Allocate the memory for the new list of edges and each
        // of the new adjacency lists.
        long[][] es = new long[this.numEdges][3];
        for (int i = 0; i < numComponents; i++) {
            a[i] = new int[adjLengths[i]];
        }

        // Traverse the graph again to populate the arrays just allocated.
        for (int i = 0; i < numVertices; i++) {
            int component = this.components[i];
            for (int j = 0; j < adj[i].length; j++) {
                // Again, if v < i, we do not want to do anything because all
                // of the needed operations were performed when this edge was
                // discovered along i's adjacency list.
                int v = this.opposite(this.edges[this.adj[i][j]], this.vertices[i]).getIndex();
                int otherComponent = this.components[v];
                if (component != otherComponent && i < v) {
                    // Add the edge to each endpoint's adjacency list, then
                    // add the edge to the list of edges.
                    a[component][adjCounts[component]++] = edgeCount;
                    a[otherComponent][adjCounts[otherComponent]++] = edgeCount;
                    es[this.edgeCount][0] = component;
                    es[this.edgeCount][1] = otherComponent;
                    es[this.edgeCount++][2] = this.edges[adj[i][j]][2];
                }
            }
        }

        // Reset the components array and fill the new list of vertices.
        this.components = new int[numComponents];
        for (int i = 0; i < numComponents; i++) {
            vs[i] = new Vertex(i);
            this.components[i] = -1;
        }

        // Set the graphs values to the temporary variables, effectively
        // finalizing the contraction process.
        this.numVertices = numComponents;
        this.vertices = vs;
        this.edges = es;
        this.adj = a;
    }

    /**
     * This method builds the graph out of the contents of the given
     * .gph file.
     *
     * @param filename - The location of the .gph file that indicates the
     *                 structure of the graph.
     */
    public void readFromInput(String filename) {

        // Open the input file and the scanner for reading it.
        File input = new File(filename);
        Scanner scanner;
        try {
            scanner = new Scanner(input);
        } catch (FileNotFoundException e) {
            return;
        }

        // Initialize variables that will be used for parsing the input.
        String[] line = null;
        int n = 0;
        int m = 0;

        // Skip all of the lines that start with a 'c', which are comments
        while (scanner.hasNext() && (line = scanner.nextLine().split(" "))[0].equals("c"))
            ;

        // Assuming the next line begins with a 'g', process it find the number of edges
        // and vertices in the graph.
        if (line != null && line[0].equals("g")) {
            n = Integer.parseInt(line[1]);
            m = Integer.parseInt(line[2]);
        }

        // Skip all of the lines that start with an 'n', which indicate nodes.
        while (scanner.hasNext() && (line = scanner.nextLine().split(" "))[0].equals("n"))
            ;

        // Process all of the edges, which are lines of the form "e src_vertex dest_vertex weight",
        // in order to figure out how many entries will be in each vertex's adjacency list.
        int[] adjListLengths = new int[n];
        do {
            // check for invalid input
            if (line == null) {
                System.err.println("invalid input");
                break;
            }
            int u = Integer.parseInt(line[1]);
            int v = Integer.parseInt(line[2]);
            adjListLengths[u - 1]++;
            adjListLengths[v - 1]++;
        } while (scanner.hasNext() && (line = scanner.nextLine().split(" "))[0].equals("e"));

        scanner.close();

        // Allocate the memory for the graph using the information collected above.
        this.allocateMemory(n, m, adjListLengths);

        // Prepare to read through the file again.
        try {
            scanner = new Scanner(input);
        } catch (FileNotFoundException e) {
            return;
        }

        // Skip all of the lines that start with a 'c', which are comments
        while (scanner.hasNext() && (line = scanner.nextLine().split(" "))[0].equals("c"))
            ;

        // Assuming the next line begins with a 'g', ignore it this time around.
        if (line != null && line[0].equals("g"))
            ;

        // Skip all of the lines that start with an 'n', which indicate nodes.
        while (scanner.hasNext() && (line = scanner.nextLine().split(" "))[0].equals("n"))
            ;

        // Process all of the edges, which are lines of the form "e src_vertex dest_vertex weight",
        // in order to populate the adjacency lists and list of edges.
        do {
            // check for invalid input
            if (line == null) {
                System.err.println("invalid input");
                break;
            }
            // Add each edge to the graph.
            int u = Integer.parseInt(line[1]);
            int v = Integer.parseInt(line[2]);
            long w = Integer.parseInt(line[3]);
            this.insertEdge(u, v, w);
        } while (scanner.hasNext() && (line = scanner.nextLine().split(" "))[0].equals("e"));

        // Close the scanner.
        scanner.close();

    }

    /**
     * A method for displaying the contents of the graph for debugging.
     */
    public void print() {
        System.out.print("Vertices: ");
        for (int i = 0; i < this.numVertices; i++) {
            System.out.print(this.vertices[i].getIndex() + " ");
        }
        System.out.println();
        for (int i = 0; i < this.numVertices; i++) {
            System.out.print(this.vertices[i].getIndex() + ": ");
            for (int j = 0; j < this.adj[i].length; j++) {
                System.out.print(
                    "(" + this.opposite(this.edges[this.adj[i][j]], this.vertices[i]).getIndex()
                        + ", " + this.edges[this.adj[i][j]][2] + ") ");
            }
            System.out.println();
        }
    }

}
