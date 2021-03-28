#! /bin/bash

# a "wrapper script" for the nextgen program that accomplishes two things
# - fixes the number of edges in the header for geometric graphs
# - creates an output file with a standardized name
#   of the form tt_nnnnn_mmmmm_ss_wwww.gph
#   where tt is the type (rn, gm, or gw)
#         nnnnn is the number of nodes (with leading 0's if less than 10000)
#         mmmmm is the number of edges
#         ss is the seed
#         wwww is the maximum edge weight (or 0000 if not specified)
# If really large graphs are in use, the script can be edited to modify the number of digits
# in relevant parts of the name.
# ASSUME that the nextgen program is in the same directory as this script
#                 and normalize_weights as well if MAX_WEIGHT argument is used

usage() {
    echo "$1 TYPE NODES EDGES SEED [ MAX_WEIGHT ]"
    echo " creates a random graph with the given number of nodes and edges"
    echo " TYPE is one of rn (random), gm (geometric), or gw (geometric with wraparound)"
    echo " MAX_WEIGHT (optional) is the desired maximum edge weight"
    echo "*** Graph generation will fail if, for example, a geometric graph is not connected;"
    echo "    in that case, there is an appropriate error message."
    echo 'Use $? after a run to test for success (= 0 if okay) when part of a larger script.' 
}

if [ $# -lt 4 ] || [ $# -gt 5 ]; then
    usage $0
    exit 1
fi

graph_type=$1
shift
nodes=$1
shift
edges=$1
shift
seed=$1
shift
if [ $# -ne 0 ]; then
    max_weight=$1
else
    max_weight=0
fi

temp_file=$$.gph
node_string=`echo $nodes | awk '{printf "%05d",$1}'`
edge_string=`echo $edges | awk '{printf "%05d",$1}'`
seed_string=`echo $seed | awk '{printf "%0d",$1}'`
weight_string=`echo $max_weight | awk '{printf "%04d",$1}'`

out_file=${graph_type}_${node_string}_${edge_string}_${seed_string}_${weight_string}.gph

# make sure the nextgen is gotten from the script directory,
# in case the script is called from elsewhere
script_directory=${0%/*}
executable=$script_directory/nextgen

# convert abbreviation for graph type into one that nextgen understands
if [ $graph_type = "rn" ]; then
    graph_type=random
elif [ $graph_type = "gm" ]; then
    graph_type=geometric
elif [ $graph_type = "gw" ]; then
    graph_type=geo_wrap
else
    echo "unknown graph type $graph_type"
    exit 1
fi

if [ $max_weight -gt 0 ]; then
    normalize=$script_directory/normalize-weights
    $executable $graph_type $nodes $edges $seed | $normalize $max_weight > $temp_file
    if [ $? -ne 0 ]; then
        echo "*** Graph generation failed *** - intermediate file is $temp_file"
        exit 1
    fi
else
    $executable $graph_type $nodes $edges $seed > $temp_file
    if [ $? -ne 0 ]; then
        echo "*** Graph generation failed *** - intermediate file is $temp_file"
        exit 1
    fi
fi

if [ $graph_type = "random" ]; then
    mv $temp_file $out_file
else
    # geometric: need to fix number of edges
    # count lines that begin with e followed by a space
    num_edges=`grep '^e[[:space:]]' $temp_file | wc | awk '{print $1}'`
    num_nodes=`grep '^g[[:space:]]' $temp_file | awk '{print $2}'`
    sed "s/^g[[:space:]][0-9]*[[:space:]][0-9]*/g $num_nodes $num_edges/" $temp_file > $out_file
    rm $temp_file
fi

#  [Last modified: 2021 03 28 at 13:38:27 GMT]
