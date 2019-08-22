#! /bin/bash

cd ../src
make
cd ../src-yu
make

revision_number=`cat ../revision | cut -f 1 -d'.' | cut -f 3 -d' '`
result_directory=../R-$revision_number
mkdir $result_directory
cd $result_directory

for graph_type in random geometric; do
    for growth in triangle linear n_lg_n n_sqrt_n; do
        ../scripts/run-experiments.py $graph_type $growth 125000 1000000 6 3
    done
done

#  [Last modified: 2010 08 10 at 14:40:57 GMT]
