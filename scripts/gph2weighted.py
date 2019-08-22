#! /usr/bin/env python3

"""
gph2graphml.py - creates a modified version of a graph in gph format,
   described in a comment; the modified gph gives a weight
   instead of a position to each node;
   edge weights are retained as is, possibly modified if directed by a
   command-line argument.
   This program is a simple filter, translating from standard input
   to standard output unless directed by command line arguments.
"""

"""
gph format is as follows:

   c comment line 1
   ...
   c comment line k

   g number_of_nodes number_of_edges
   n v_1 x_1 y_1
   ...
   n v_n x_n y_n
   e source_1 target_1 weight_1
   ...
   e source_m target_m weight_m

v_1 through v_n are node numbers, typically 1 through n
x_i, y_i are x and y coordinates of v_i
the lines beginning with n may be missing if no geometric information is given
sources and targets are node numbers from the set {v_1,...,v_n}

There is some convoluted logic to handle the (unlikely) case where some
but not all nodes have coordinates 
"""

import sys
import argparse
import random

global args

def parse_arguments():
    parser = argparse.ArgumentParser(description="Modifies a graph from gph format"
                                     + " so that nodes have weights"
                                     + " instead of positions (if they exist);"
                                     + " uses stdin and stdout if not otherwise specified")
    parser.add_argument("-s", "--seed", type=int, help="seed for random generator;"
                        + " used to generate random weights")
    parser.add_argument("-o", "--out_file", help="output file name; stdout if not given")
    parser.add_argument("-i", "--in_file",  help="input file name; stdin if not given")
    parser.add_argument("-ew", "--max_edge_weight", type=int, help="maximum edge weight:"
                        + " edge weights will be scaled to be in range [1,max]"
                        + " (default is to keep current edge weights)")
    parser.add_argument("-nw", "--max_node_weight", type=int, help="maximum node weight:"
                        + " node weights will be scaled to be in range [1,max]"
                        + " (default = number of nodes)")
    parser.add_argument("--stdev", type=float,
                        help="use normal distribution for node weights instead of uniform;"
                        + " with stdev as variance (standard_deviation / max)")
    args = parser.parse_args()
    return args

"""
@param in_stream the input stream from which the input is to be read
@return a graph_tuple of the form:
    [node_1,...,node_n], [edge_1,..., edge_m] with node_i = an integer node number (id)
and each edge_i is a tuple of the form
    (source_i,target_i,weight_i)
"""
def read_gph(in_stream):
    # note: node_set is a set of node numbers that appear as sources or
    # sinks among the edges; for situations when no information about
    # nodes is provided in the in_stream
    node_set = set([])
    edge_list = []
    node_list = []
    line = skip_comments(in_stream)
    # for now, assume next line begins with 'g'; do error checking later
    # since the number of nodes and edges is implicit, these can be ignored
    split_line = line.split()
    number_of_nodes = int(split_line[1])
    number_of_edges = int(split_line[2])
    line = read_nonblank(in_stream)
    while ( line ):
        split_line = line.split()
        if split_line[0] == 'n':
            node_number = int(split_line[1])
            node_list.append(node_number)
        elif split_line[0] == 'e':
            source = int(split_line[1])
            target = int(split_line[2])
            node_set.add(source)
            node_set.add(target)
            weight = float(split_line[3])
            edge_tuple = (source, target, weight)
            edge_list.append(edge_tuple)
        else:
            sys.stderr.write('bad input line: %s\n' % line)
            sys.exit()
        line = read_nonblank(in_stream)
    # add any nodes that did not appear as 'n' lines in the input, but
    # did appear as endpoints of edges
    missing_nodes = node_set - set(node_list)
    node_list += missing_nodes
    return node_list, edge_list

# @return the first non-blank line in the in_stream
def read_nonblank(in_stream):
    line = in_stream.readline()
    while ( line and line.strip() == "" ):
        line = in_stream.readline()
    return line

# reads and skips lines that begin with 'c' and collects them into the global
# list of strings _comments, one element per comment line
# @return the first line that is not a comment line
def skip_comments( in_stream ):
    global _comments
    _comments = []
    line = read_nonblank( in_stream )
    while ( line.split()[0] == 'c' ):
        _comments.append( line.strip().lstrip( "c" ) )
        line = read_nonblank( in_stream )
    return line

def modified_graph(graph_tuple, max_node_weight, max_edge_weight):
    """
    @param graph_tuple a tuple of the form:
               [node_1,...,node_n], [edge_1,..., edge_m]
            with node_i = a node number (id)
            and edge_i = (source_i,target_i,weight_i)
    @param max_node_weight node weights will be in range [1,max_node_weight]
    @param max_edge_weight edge weights will be in range [1,max_edge_weight]
           or None if edge weights should remain the same
    @return a tuple in the same format, with
            node_i = (id,weight_i)
            edge_i = (source_i,target_i,weight_i)
                     possibly modified based on command-line arguments
    """
    node_list = graph_tuple[0]
    node_tuple_list = assign_random_weights(node_list, max_node_weight)
    edge_tuple_list = graph_tuple[1]
    if max_edge_weight:
        min_weight, max_weight = get_min_max_edge_weights(edge_tuple_list)
        offset = min_weight
        if min_weight == max_weight:
            weight_range = 1
        else:
            weight_range = max_weight - min_weight 
        edge_scale_factor = args.max_edge_weight / weight_range
        edge_tuple_list = scale_edges(edge_tuple_list, edge_scale_factor, offset, args.max_edge_weight)
    return (node_tuple_list, edge_tuple_list)
        
def assign_random_weights(node_list, max_node_weight):
    """
    @param node_list a list of node numbers (ids)
    @return a node_tuple_list where each tuple is of the form (id,weight)
            and weight is chosen randomly in the range [1,max_node_weight]
    """
    node_tuple_list = []
    for node in node_list:
        if args.stdev:
            weight = random.gauss(max_node_weight / 2, max_node_weight * args.stdev)
            weight = max(1, min(weight, max_node_weight))
        else:
            weight = random.randint(1, max_node_weight)
        node_tuple_list.append((node, weight))
    return node_tuple_list
                
def get_min_max_edge_weights(edge_list):
    """
    @param edge_list a list with entries of the form (s, t, w),
           where s and t are the two endpoints of an edge and w is the weight
    @return the minimum and maximum weight in the list
    """
    return min([edge_tuple[2] for edge_tuple in edge_list]), \
        max([edge_tuple[2] for edge_tuple in edge_list])
    
def assign_positions(node_tuple_list, x_scale_factor, y_scale_factor, padding):
    """
    @param node_tuple_list a list with entries of the form (i, x, y),
           where i is a node number and x,y are coordinates if present
           Note: at this point, random coordinates have been assigned
                 where there were none
    @return a modified list in which node coordinates are
            multiplied by the appropriate scale factors and padding is added
    """
    return [(v[0], padding + scale(v[1], x_scale_factor),
             padding + scale(v[2], y_scale_factor))
            for v in node_tuple_list]

def scale_edges(edge_list, scale_factor, offset, max_edge_weight):
    """
    @param edge_list a list with entries of the form (s, t, w),
           where s and t are the two endpoints of an edge and w is the weight
    @return a modified list with weights scaled by the given scale factor;
            add 1 to make sure no edges have weight 0;
            offset is used if the min weight is to be mapped to 1
    """
    return [(e[0], e[1],
             min(max_edge_weight, 1 + scale(e[2] - offset, scale_factor)))
            for e in edge_list]
    
def scale(original_value, scale_factor):
    scaled_value = original_value * scale_factor
    return int(scaled_value)

def print_header(out_stream, graph_tuple):
    out_stream.write("g {} {}\n".format(len(graph_tuple[0]), len(graph_tuple[1])))

def print_graph_body(out_stream, graph_tuple ):
    print_node_tuples(out_stream, graph_tuple[0])
    print_edges(out_stream, graph_tuple[1])

def print_node_tuples(out_stream, node_tuple_list):
    for node_tuple in node_tuple_list:
        node_id = node_tuple[0]
        weight = node_tuple[1]
        out_stream.write("n {} {}\n".format(node_id, int(weight)))

def print_edges(out_stream, edge_list):
    for edge in edge_list:
        u = edge[0]
        v = edge[1]
        weight = edge[2]
        out_stream.write("e {} {} {}\n".format(u, v, int(weight)))
        
def print_comments(out_stream):
    """
    print original comments with additional information
    """
    for comment in _comments:
        out_stream.write("c %s\n" % comment)
    out_stream.write("c weights added/modified by gph2weighted.py\n")
    out_stream.write("c  seed = {}, max_node_weight = {}, max_edge_weight = {}\n"
                     .format(args.seed, args.max_node_weight, args.max_edge_weight))

def print_modified(out_stream, graph_tuple):
    print_comments(out_stream)
    print_header(out_stream, graph_tuple)
    print_graph_body(out_stream, graph_tuple)
    
if __name__ == '__main__':
    global args
    args = parse_arguments()
    random.seed(args.seed)
    if args.in_file:
        input_stream = open(args.in_file, 'r')
    else:
        input_stream = sys.stdin
    graph_tuple = read_gph(input_stream)
    if args.max_node_weight:
        max_node_weight = args.max_node_weight
    else:
        # use number of nodes if max node weight is not specified
        max_node_weight = len(graph_tuple[0])
    graph_tuple = modified_graph(graph_tuple, max_node_weight, args.max_edge_weight)
    if args.out_file:
        output_stream = open(args.out_file, 'w')
    else:
        output_stream = sys.stdout
    print_modified(output_stream, graph_tuple)

#  [Last modified: 2019 08 22 at 15:53:10 GMT]
