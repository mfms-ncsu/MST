#! /bin/bash

## verify-outputs: Checks whether the outputs of two algorithms are the same
## for two random graphs generated using the given arguments
## @author Matt Stallmann, 2010/07/29
## $Id: verify-outputs 234 2010-08-02 20:43:05Z mfms $

function usage {
    echo "Usage: verify-outputs algorithm1 algorithm2 type n m s"
    echo " where algorithm1 and algorithm2 are paths to two executable programs"
    echo " type, n, m, s are graph type, number of vertices, edges, and seed, respectively"
}

if [ $# -ne 6 ]; then
    usage
    exit 1
fi

algorithm1=$1
algorithm2=$2
graph_type=$3
vertices=$4
edges=$5
seed=$6

input_file=/tmp/input_$$.gph
../src/nextgen $graph_type $vertices $edges $seed $input_file

output1=/tmp/output1_$$.gph
output2=/tmp/output2_$$.gph
record=/tmp/x_$$.csv

$algorithm1 $input_file $output1 $record
$algorithm2 $input_file $output2 $record

# remove comments and keep the 4th column (weights) only; then sort them
tmp1=/tmp/tmp1_$$
tmp2=/tmp/tmp2_$$
sed '/^[c]/d' $output1 | awk '{print $4}' | sort -n > $tmp1
sed '/^[c]/d' $output2 | awk '{print $4}' | sort -n > $tmp2

if diff $tmp1 $tmp2 > /dev/null; then
    echo "The weights in the graphs are the same"
    exit 0
else
    echo "The weights in the graphs are different"
    exit 1
fi

#  [Last modified: 2010 08 02 at 17:08:06 GMT]
