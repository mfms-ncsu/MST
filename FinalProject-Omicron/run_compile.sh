#! /bin/bash

##############################
## Compile Java Files
##############################
# Compiles all java files in "./java/src" and places in target directory "./java/bin"

# set path variable
source_path="./java/src/*.java"
if [[ "$OSTYPE" == "msys" ]]; then
  class_path="."
else
  class_path="."
fi
bin_path="./java/bin"

# compile files
javac $source_path -cp $class_path -d $bin_path  

# print message and class path when finished
echo
echo "Java File Compilation Complete"
echo "Bin Path: ${bin_path}"

#  [Last modified: 2021 05 25 at 19:43:08 GMT]
