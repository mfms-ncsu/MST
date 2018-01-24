#! /usr/bin/env python

## Testing a python implementation of my system_profile bash script
## $Id: sys_prof.py 268 2010-08-10 14:46:31Z mfms $
import os
import sys
import re

def mach_type():
    machine = os.popen( "echo $MACHTYPE" )
    return machine.readline().rstrip()

def complete_host_name():
   return os.environ.get( 'HOSTNAME', 'unknown_host' ) 

def system_profile():
    machine = mach_type()
    darwin_pattern = re.compile( '.*-darwin.*' )
    linux_pattern = re.compile( '.*-linux.*' )
    if darwin_pattern.match( machine ):
        profile = os.popen( '/usr/sbin/system_profiler -detailLevel -2' )
        return_value = ""
        for line in profile.readlines():
            return_value += line
        return return_value

profile = system_profile()
output = open( "prof", "w" )
output.write( profile )
output.close()
