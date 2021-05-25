import java.util.ArrayList;
import java.util.LinkedList;

/**
 * The GraphAdjList class provides an implementation for an undirected
 * graph using an adjacency list to keep track of the edges. Each entry
 * in the adjacency list is an Edge object. The vertices are assumed
 * to be numbered 1 through n, where n is the number of vertices in
 * the graph. Each number i representing a vertex thus corresponds to
 * entry ( i - 1 ) in the list of vertices.
 */
public class GraphAdjList {

    /**
     * An array-based list of the adjacency lists for each vertex.
     */
    private ArrayList<LinkedList<Edge>> adj;
    /**
     * An array-based list of the vertices in the graph.
     */
    private ArrayList<Vertex> vertices;
    /**
     * The number of vertices in the graph.
     */
    private final int num_vertices;

    /**
     * Constructs a new graph instance with the given number of
     * vertices.
     *
     * @param n - The number of vertices in the graph.
     */
    public GraphAdjList(int n) {
        this.num_vertices = n;
        this.initializeAdjacencyList(this.num_vertices);
        this.initializeVertexList(this.num_vertices);
    }

    /**
     * Initializes the adjacency lists for each vertex.
     *
     * @param n - The number of vertices in the graph.
     */
    private void initializeAdjacencyList(int n) {
        adj = new ArrayList<LinkedList<Edge>>();
        for (int i = 0; i < n; i++) {
            adj.add(new LinkedList<Edge>());
        }
    }

    /**
     * Initializes the list of vertices for the graph.
     *
     * @param n - The number of vertices in the graph.
     */
    private void initializeVertexList(int n) {
        vertices = new ArrayList<Vertex>();
        for (int i = 0; i < n; i++) {
            vertices.add(new Vertex(i));
        }
    }

    /**
     * Adds the given undirected, weighted edge to the graph.
     *
     * @param u - The number of the vertex that is one of the endpoints.
     * @param v - The number of the vertex that is the other endpoint.
     * @param w - The weight of the edge.
     */
    public void insertEdge(int u, int v, long w) {
        // Get the vertices from the list of vertices.
        Vertex s = this.vertices.get(u - 1);
        Vertex d = this.vertices.get(v - 1);
        // Add a directed edge from u to v, and one from v to u.
        this.adj.get(u - 1).add(new Edge(s, d, w));
        this.adj.get(v - 1).add(new Edge(d, s, w));
    }

    /**
     * Returns the adjacency list for the vertex whose number
     * is given by u.
     *
     * @param u - The number of the vertex whose adjacency list
     *          is to be returned.
     * @return The adjacency list for the vertex whose number
     * is given by u.
     */
    public LinkedList<Edge> getAdjList(int u) {
        return this.adj.get(u - 1);
    }

    /**
     * Returns the list of vertices for the graph.
     *
     * @return The list of vertices for the graph.
     */
    public ArrayList<Vertex> getVertices() {
        return this.vertices;
    }

}
