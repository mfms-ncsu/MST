#! /bin/bash
## @file system_profile
## @brief Output information about CPU and memory based on the type of
##        operating system.
## Usage: system_profile [ OUTPUTFILE ] (not output file means use stdout)
## @author Matt Stallmann
## @date 2006/07/22
## $Id: system_profile 6 2008-07-02 15:10:21Z mfms $

if [ $# -eq 1 ]; then
    output_file=$1
elif [ $# -ne 0 ]; then
    output_file=
    exit 1
fi

# this is kind of inelegant -- creating two almost identical cases for output
# file versus no output file, but it works.
if [ -n "$output_file" ] ; then
    touch $output_file
    if [[ "$OSTYPE" == linux* ]]; then
        cat /proc/cpuinfo >> $output_file
        cat /proc/meminfo >> $output_file
    elif [[ "$OSTYPE" == darwin* ]]; then
        system_profiler -detailLevel basic >> $output_file
    elif [[ "$OSTYPE" == solaris* ]]; then
        /usr/platform/sun4u/sbin/prtdiag >> $output_file
    else
        echo "Unknown OS type $OSTYPE; no system profile done" >> $output_file
    fi
else
    if [[ "$OSTYPE" == linux* ]]; then
        cat /proc/version
        cat /proc/cpuinfo
        cat /proc/meminfo
    elif [[ "$OSTYPE" == darwin* ]]; then
        /usr/sbin/system_profiler -detailLevel -2
    elif [[ "$OSTYPE" == solaris* ]]; then
        /usr/platform/sun4u/sbin/prtdiag
    else
        echo "Unknown OS type $OSTYPE; no system profile done"
    fi
fi

#  [Last modified: 2013 09 20 at 15:58:04 GMT]
