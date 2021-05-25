public class PrimJarnik {
	
	/**
	 * This method implements the Prim-Jarnik algorithm for finding the
	 * minimum spanning tree of a graph. It starts from the given
	 * vertex, then continually adds the next vertex that can be reached
	 * by following the cheapest edge connected to the existing tree.
	 * @param g - The graph whose minimum spanning tree is to be found.
	 * @param r - The starting vertex for the tree.
	 * @return The total weight of the minimum spanning tree.
	 */
	private static MSTResults primJarnik( GraphAdjListContractable g, Vertex r , String heapType) {

		// Initialize the comparison count.
		long comparisons = 0;
		
		// Begin the timer.
		long startTime = System.nanoTime();		
		
		// Initialize all vertices to have the maximum distance.
		Vertex[] vertices = g.getVertices();
		for ( Vertex vertex : vertices ) {
			vertex.setDist( Long.MAX_VALUE );
		}
		
		// Set the distance of the starting vertex to zero so it is the
		// first vertex removed from the heap.
		r.setDist( 0 );
		
    // initialize the type of heap we want to use - (Binary, Fibonacci, Pairing)
    HeapQueue heap; 
    if (heapType.equals("bin"))       heap = new BinaryHeap(vertices.length);
    else if (heapType.equals("fib"))  heap = new FibonacciHeap(vertices.length);
    else if (heapType.equals("pair")) heap = new PairingHeap(vertices.length);
    else                              heap = new BinaryHeap(vertices.length);

    // insert all nodes into heap and initialize array for keeping track of
    // which vertices have been removed from the queue
		boolean[] A = new boolean[ vertices.length ];
		for ( Vertex vertex : vertices ) {
			comparisons += heap.insert( vertex );
			A[ vertex.getIndex() ] = true;
		}
		
		// Implement the algorithm of adding vertices to the growing spanning
		// tree by always adding the vertex that can be reached by following
		// the edge with minimal weight connected to the graph, but would not
		// form a cycle.
		long sum = 0;
		while ( !heap.isEmpty() ) {
			
			// Process the vertex that can be reached by following the lowest-weight
			// edge.
			ExtractResults res = heap.extractMin();
			Vertex u = res.vertex;
			comparisons += res.comparisons;
			A[ u.getIndex() ] = false;
			sum += u.getDist();
			
			// For each edge from the vertex being processed, check the destination
			// vertex to see if following this edge will provide a cheaper way of
			// reaching the vertex for the minimum spanning tree. If so, update
			// the value of its key in the heap.
			int[] adjList = g.getAdjList( u );
			for ( int i = 0; i < adjList.length; i++ ) {
				long[] e = g.getEdge( adjList[ i ] );
				Vertex v = g.opposite( e, vertices[ u.getIndex() ] );
				if ( A[ v.getIndex() ] ) {
          if ( e[ 2 ] < v.getDist() ) {
					  comparisons += heap.decreaseKey( v , e[ 2 ] );
          }
          comparisons++;
				}
			}
		}
		
		// End the timer.
		long endTime = System.nanoTime();
		double runtime = ((double) (endTime - startTime)) / 1_000_000_000;
				
		MSTResults m = new MSTResults( sum, comparisons, runtime );
		return m;
	}

	public static void main(String[] args) {
		
		// Read the graph from a given .gph file.
		GraphAdjListContractable graph = new GraphAdjListContractable();
		graph.readFromInput( args[ 1 ] );
		
		// Find the results for the minimum spanning tree problem.
    String heapType = args[0];
		MSTResults r = primJarnik( graph, graph.getVertices()[ 0 ] , heapType );
		
		// Print the results.
    r.printStats();
        
	}
}