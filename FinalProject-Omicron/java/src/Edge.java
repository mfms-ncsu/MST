/**
 * The Edge class represents an edge in a weighted, directed
 * graph.
 */
public class Edge {
	
	/** The vertex from which the edge leaves. */
	private Vertex src;
	/** The vertex that the edge enters. */
	private Vertex dest;
	/** The weight of the edge. */
	private long weight;
	
	/**
	 * Creates a new edge with given source vertex, destination
	 * vertex, and weight.
	 * @param s - The source vertex of the edge.
	 * @param d - The destination vertex of the edge.
	 * @param w - The weight of the edge.
	 */
	public Edge( Vertex s, Vertex d, long w ) {
		this.setSrc( s );
		this.setDest( d );
		this.setWeight( w );
	}
	
	/**
	 * Sets the source vertex of this edge to the one given.
	 * @param s - The vertex to be this edge's source.
	 */
	public void setSrc( Vertex s ) {
		this.src = s;
	}
	
	/**
	 * Returns the source vertex of this edge.
	 * @return The source vertex of this edge.
	 */
	public Vertex getSrc() {
		return this.src;
	}
	
	/**
	 * Sets the destination vertex of this edge to the one given.
	 * @param d - The vertex to be this edge's destination.
	 */
	public void setDest( Vertex d ) {
		this.dest = d;
	}
	
	/**
	 * Returns the destination vertex of this edge.
	 * @return The destination vertex of this edge.
	 */
	public Vertex getDest() {
		return this.dest;
	}
	
	/**
	 * Sets the weight of this edge to the one given.
	 * @param w - The value to be this edge's weight.
	 */
	public void setWeight( long w ) {
		this.weight = w;
	}
	
	/**
	 * Returns the weight of this edge.
	 * @return The weight of this edge.
	 */
	public long getWeight() {
		return this.weight;
	}

}
