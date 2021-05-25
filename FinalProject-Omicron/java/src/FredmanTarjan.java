public class FredmanTarjan {

    /**
     * This method implements the Fredman-Tarjan algorithm for finding the
     * minimum spanning tree of a graph. This is accomplished by running multiple
     * passes in the algorithm where we create a spanning forest over the graph
     * and constract the graph to one vertex per tree in the forest. Each tree
     * in the forest is constructed using the Prim-Jarkin procedure where we
     * limit the maximum size of the heap used. If we ever exceed this heap limit
     * or connect to a previously constructed tree, we terminate the process and
     * move on to the next tree. This is continued until we span the graph and
     * then we constract the trees. This process is then repeated until we
     * collapse the tree to a single vertex. The result is an algorithm that
     * runs in O(m*\beta(m,n)) time.
     *
     * @param graph    - The graph whose minimum spanning tree is to be found.
     * @param heapType - The type of heap represents in String.
     * @return The total weight of the minimum spanning tree, the number
     * of comparisons made, and the total runtime.
     */
    private static MSTResults fredmanTarjan(GraphAdjListContractable graph, String heapType) {

        // Initialize the tree weight, comparison count, and runtime
        long treeWeight = 0;
        long comparisons = 0;
        long startTime = System.nanoTime();

        // grab how many edges and vertices are in the initial graph
        int m = graph.getNumEdges();
        int n = graph.getNumVertices();

        // init a VertexSet that will be used to keep track of vertices not yet
        // added to one of our components in each iteration
        VertexSet unconnectedVertices = new VertexSet(graph.getNumVertices());
        
        // initialize heap for keeping track of vertices neighboring the tree
        HeapQueue heap;
        if (heapType.equals("bin"))
            heap = new BinaryHeap(n);
        else if (heapType.equals("fib"))
            heap = new FibonacciHeap(n);
        else if (heapType.equals("pair"))
            heap = new PairingHeap(n);
        else
            heap = new FibonacciHeap(n);

        // iteratively build and contract trees over the graph using Prim's alg.
        // until the graph is collapsed into a single point
        while (graph.getNumVertices() > 1) {

            // define new limit for trees we build (set to n if K is too large)
            n = graph.getNumVertices();
            double K = Math.pow(2, 2 * m / graph.getNumVertices());
            int k = (K >= n ? n : (int) Math.ceil(K));

            // reset VertexSet and add all the vertices in the graph
            unconnectedVertices
                .reset();
            unconnectedVertices.insert(graph.getVertices());
            
            // initialize array for keeping track of vertices in the heap
            int[] inHeap = new int[n];

            // initialize component labels we will be assigning
            int component = 0;

            // build components until all vertices are in a component
            while (!unconnectedVertices.isEmpty()) {

                // grab random vertex off heap to use as the root of tree, add to heap
                Vertex root = unconnectedVertices.getRand();
                root.setDist(0);
                comparisons += heap.insert(root);
                inHeap[root.getIndex()] = component+1;

                // run Prim's algorithm for this choice of root
                // stop if the heap gets too large or connects to another component
                while (!heap.isEmpty() && heap.getSize() < k) {

                    // remove closest neighbor to the tree from the heap
                    ExtractResults res = heap.extractMin();
                    Vertex currentVertex = res.vertex;
                    comparisons += res.comparisons;
                    inHeap[currentVertex.getIndex()] = 0;

                    // if this vertex is already in another component then stop
                    if (!unconnectedVertices.contains(currentVertex)) {
                        break;
                    }
                    // else label component, remove from unconnected, add to tree weight
                    graph.setComponent(currentVertex, component);
                    unconnectedVertices.remove(currentVertex);
                    treeWeight += currentVertex.getDist();

                    // now check each edge in the current vertex's adjacency list
                    for (int edgeIndex : graph.getAdjList(currentVertex)) {
                        long[] edge = graph.getEdge(edgeIndex);
                        Vertex destination = graph.opposite(edge, currentVertex);
                        // only bother with edge if destination is not in component
                        if (graph.getComponent(destination) < component) {
                            // if edge is in heap then check if key should be decreased
                            if (inHeap[destination.getIndex()] > component) {
                                if (edge[2] < destination.getDist()) {
                                    comparisons += heap.decreaseKey(destination, edge[2]);
                                }
                                comparisons++;
                            }
                            // else insert into heap with edge weight as key
                            else {
                                destination.setDist(edge[2]);
                                comparisons += heap.insert(destination);
                                inHeap[destination.getIndex()] = component+1;
                            }
                        }
                    }

                }
                
                heap.reset();

                // update component label
                component++;

            }

            // if the graph contains more than 1 component, than contract
            if (component > 1) {
                graph.contract(component);
            }
            // else everything is in one tree and we are done, so break loop
            else {
                break;
            }

        }

        // End the timer.
        long endTime = System.nanoTime();
        double runtime = ((double) (endTime - startTime)) / 1_000_000_000;

        // Return the minimum weight, number of comparisons, and runtime.
        MSTResults results = new MSTResults(treeWeight, comparisons, runtime);
        return results;

    }

    public static void main(String[] args) {

        // Read the graph from a given .gph file.
        GraphAdjListContractable graph = new GraphAdjListContractable();
        graph.readFromInput(args[1]);

        // Find the results for the minimum spanning tree problem.
        String heapType = args[0];
        MSTResults r = fredmanTarjan(graph, heapType);

        // Print the results.
        r.printStats();

    }

}
