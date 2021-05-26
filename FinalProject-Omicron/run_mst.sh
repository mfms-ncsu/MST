#! /bin/bash

##############################
## Run Minimum Spanning Tree
##############################
# Runs proper minimum spanning tree algorithm according to specified input.

# Define class path
if [[ "$OSTYPE" == "msys" ]]; then
  class_path=".;java/bin"
else
  class_path=".:java/bin"
fi

# check that input arguments are correct
if [[ ($1 != "pj" && $1 != "ft") || ($2 != "bin" && $2 != "fib" && $2 != "pair")]]; then
  >&2 echo ""
  >&2 echo "Error: Incorrect Input Parameter"
  >&2 echo "Please follow the below schema when running this shell file:"
  >&2 echo "bash run_sort.sh { pj , ft } { bin , fib , pair } { input_file }"
else
  if [[ $1 == "pj" ]]; then
    java -cp $class_path PrimJarnik $2 $3
  else
    java -cp $class_path FredmanTarjan $2 $3
  fi
fi

#  [Last modified: 2021 05 25 at 19:43:34 GMT]
