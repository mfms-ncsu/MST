/**
 * The GraphAdjMatrix class provides an implementation for an undirected
 * graph using an adjacency matrix to keep track of the edges. The weight
 * of each edge is given in its corresponding index of the adjacency
 * matrix. The vertices are assumed to be numbered 1 through n, where n
 * is the number of vertices in the graph. Each number i representing a
 * vertex thus corresponds to entry ( i - 1 ) in the list of vertices.
 */
public class GraphAdjMatrix {
	
	/** The adjacency matrix holding the weight of each edge. */
	private long[][] adj;
	
	/**
	 * Constructs a new GraphAdjMatrix with the given number of vertices.
	 * All edge weights are initially set to the maximum value to represent
	 * no edge between the two corresponding vertices.
	 * @param n - The number of vertices in the graph.
	 */
	public GraphAdjMatrix( int n ) {
		adj = new long[ n ][ n ];
		// Indicate that there are initially no edges in the graph.
		for ( int i = 0; i < n; i++ ) {
			for ( int j = 0; j < n; j++ ) {
				if ( i == j ) {
					adj[ i ][ j ] = 0;
				}
				else {
					adj[ i ][ j ] = Long.MAX_VALUE;
				}
			}
		}
	}
	
	/**
	 * Adds the given undirected, weighted edge to the graph.
	 * @param u - The number of the vertex that is one of the endpoints.
	 * @param v - The number of the vertex that is the other endpoint.
	 * @param w - The weight of the edge.
	 */
	public void insertEdge( int u, int v, long w ) {
		// Add an edge from u to v, and one from v to u.
		adj[ u - 1 ][ v - 1 ] = w;
		adj[ v - 1 ][ u - 1 ] = w;
	}
	
	/**
	 * Returns the adjacency matrix.
	 * @return The adjacency matrix.
	 */
	public long[][] getWeights() {
		return adj;
	}

}
