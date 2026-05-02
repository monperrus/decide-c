//////////////////////////////////////////////////////////////////////////////

#include <assert.h>
#include <stdio.h>
#include <time.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <unistd.h>

#include "driver-common.c"


int main (int argc, char *argv[])
{
    unsigned seed = 0;
    if (sscanf (argv[1], "%i", &seed)!=1) { printf ("error - not an integer"); exit(-1); }
    //printf ("\"random_seed\": %u,\n", seed);
    srand (seed);
    allocate();
    random_instance(100);
    JDR_DECIDE ();
    if (LAUNCH==0) {
	printf ("no");	
    } else {
	printf ("yes");	
    }
    return 0;
  
}
