/**
 * The Vertex class represents a vertex in a graph. It has an
 * index that corresponds to its index in the adjacency list
 * of the graph in which it is contained, as well a reference to
 * the node of a Fibonacci Heap that corresponds to the vertex.
 */
public class Vertex {
	
	/** The index of the graph's adjacency list that corresponds
	    to this vertex. */
	private int index;
	/** The minimum-known-weight path to this vertex. */
	private long dist;
	/** The node in which this vertex is stored in a Fibonacci Heap. */
	private Node node;
	
	/**
	 * Constructs a new vertex with the given index.
	 * @param i - The index of the graph's adjacency list that
	 *            corresponds to this vertex.
	 */
	public Vertex( int i ) {
		this.setIndex( i );
		this.setDist( 0 );
		this.node = null;
	}
	
	/**
	 * Sets this vertex's index to the given value.
	 * @param i - The index of the graph's adjacency list that
	 *            corresponds to this vertex.
	 */
	public void setIndex( int i ) {
		this.index = i;
	}
	
	/**
	 * Returns this index of the graph's adjacency list that
	 * corresponds to this vertex.
	 * @return The index of the graph's adjacency list that
	 * corresponds to this vertex.
	 */
	public int getIndex() {
		return this.index;
	}
	
	/**
	 * Sets the minimum known distance from the source vertex
	 * to this vertex to the given value.
	 * @param d - The minimum known distance to this vertex.
	 */
	public void setDist( long d ) {
		this.dist = d;
	}
	
	/**
	 * Returns the minimum known distance from the source vertex
	 * to this vertex.
	 * @return The minimum known distance to this vertex.
	 */
	public long getDist() {
		return this.dist;
	}
	
	/**
	 * Sets the node of a Fibonacci Heap that refers to this vertex.
	 * @param n - The node of a Fibonacci Heap that referes to this
	 * vertex.
	 */
	public void setNode( Node n ) {
		this.node = n;
	}
	
	/**
	 * Returns the node of a Fibonacci Heap that refers to this vertex.
	 * @return The node of a Fibonacci Heap that refers to this vertex.
	 */
	public Node getNode() {
		return this.node;
	}

}
