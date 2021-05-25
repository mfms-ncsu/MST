import java.util.Scanner;

/**
 * The GraphFactory class defines methods for creating an
 * instance of GraphAdjList or GraphAdjMatrix from
 * gph-formatted input from the console, which could be
 * redirected to a file when run from the command line.
 */
public class GraphFactory {
	
	/**
	 * This method parses the input to identify the number of nodes
	 * in the graph, and creates a GraphAdjList object with that
	 * many nodes. Then, the edges in the graph are read and
	 * inserted into the graph.
	 * @return An adjacency list-based graph created from the
	 * gph-formatted input given on the console.
	 */
	public static GraphAdjList readGraphAdjList() {
		GraphAdjList g = null;
		
		Scanner scanner = new Scanner( System.in );
		String line[] = null;
		
		// Skip all of the lines that start with a 'c', which are comments
		while ( scanner.hasNext() && ( line = scanner.nextLine().split( " " ) )[ 0 ].equals( "c" ) );
		
		// Assuming the next line begins with a 'g', process it to initialize the graph.
		if ( line[ 0 ].equals( "g" ) ) {
			// The line is "g num_vertices num_edges".
			g = new GraphAdjList( Integer.parseInt( line[ 1 ] ) );
		}
		
		// Skip all of the lines that start with an 'n', which indicate nodes.
		while ( scanner.hasNext() && ( line = scanner.nextLine().split( " " ) )[ 0 ].equals( "n" ) );
		
		// Process all of the edges, which are lines of the form "e src_vertex dest_vertex weight".
		do {
			// Add each edge to the graph.
			int u = Integer.parseInt( line[ 1 ] );
			int v = Integer.parseInt( line[ 2 ] );
			long w = Long.parseLong( line[ 3 ] );
			g.insertEdge( u, v, w );
		} while ( scanner.hasNext() && ( line = scanner.nextLine().split( " " ) )[ 0 ].equals( "e" ) );
		
		scanner.close();
		
		return g;
	}
	
	/**
	 * This method parses the input to identify the number of nodes
	 * in the graph, and creates a GraphAdjMatrix object with that
	 * many nodes. Then, the edges in the graph are read and
	 * inserted into the graph.
	 * @return An adjacency matrix-based graph created from the
	 * gph-formatted input given on the console.
	 */
	public static GraphAdjMatrix readGraphAdjMatrix() {
		GraphAdjMatrix g = null;
		
		Scanner scanner = new Scanner( System.in );
		String line[] = null;
		
		// Skip all of the lines that start with a 'c', which are comments
		while ( scanner.hasNext() && ( line = scanner.nextLine().split( " " ) )[ 0 ].equals( "c" ) );
		
		// Assuming the next line begins with a 'g', process it to initialize the graph.
		if ( line[ 0 ].equals( "g" ) ) {
			g = new GraphAdjMatrix( Integer.parseInt( line[ 1 ] ) );
		}
		
		// Skip all of the lines that start with an 'n', which indicate nodes.
		while ( scanner.hasNext() && ( line = scanner.nextLine().split( " " ) )[ 0 ].equals( "n" ) );
		
		// Process all of the edges, which are lines of the form "e src_vertex dest_vertex weight".
		do {
			// Add each edge to the graph.
			int u = Integer.parseInt( line[ 1 ] );
			int v = Integer.parseInt( line[ 2 ] );
			long w = Long.parseLong( line[ 3 ] );
			g.insertEdge( u, v, w );
		} while ( scanner.hasNext() && ( line = scanner.nextLine().split( " " ) )[ 0 ].equals( "e" ) );
		
		scanner.close();
		
		return g;
	}

}
