import math;
import sys;

target = int( sys.argv[1] );
lb = int( sys.argv[2] );
ub = int( sys.argv[3] );

while ub - lb > 1:
     mid = (ub + lb) / 2;
     n_lg_n = mid * math.log(mid) / math.log(2);
     print 'lb = %d, ub = %d, mid = %d, n_lg_n = %f\n' % (lb,ub,mid,n_lg_n)
     if n_lg_n > target:
             ub = mid;
     else:
             lb = mid;
print 'lb = %d, ub = %d, mid = %d, n_lg_n = %f\n' % (lb,ub,mid,n_lg_n)
