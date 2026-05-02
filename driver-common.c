//////////////////////////////////////////////////////////////////////////////

#include <assert.h>
#include <stdio.h>
#include <time.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <unistd.h>

#include "decide.c"

static double randf (void)
{
  int r = rand();
  return (double)r / RAND_MAX;
}

static int randn (void)
{
  int r = rand();
  if (rand()%2 == 0) r = -r;
  return r;
}

static char rand_digit (void)
{
  int i = rand()%10;
  return i+'0';
}

static double randf6 (void)
{
  int i;
  char s[15];
  int place = 0;
  if (rand()%2 == 0) {
    s[place] = '-';
    place++;
  }
  for (i=0; i<6; i++) {
    s[place] = rand_digit();
    place++;
  }
  s[place] = '.';
  place++;
  for (i=0; i<3; i++) {
    s[place] = rand_digit();
    place++;
  }
  s[place] = 0;
  double d = strtod(s, (char **)NULL);
  return d;
}

static double randf1 (void)
{
  int i;
  char s[15];
  int place = 0;
  if (rand()%2 == 0) {
    s[place] = '-';
    place++;
  }
  for (i=0; i<1; i++) {
    s[place] = rand_digit();
    place++;
  }
  s[place] = '.';
  place++;
  for (i=0; i<3; i++) {
    s[place] = rand_digit();
    place++;
  }
  s[place] = 0;
  double d = strtod(s, (char **)NULL);
  return d;
}

static void allocate (void)
{
  X = (double *) malloc (100 * sizeof(double));
  assert (X);
  X2 = (double *) malloc (100 * sizeof(double));
  assert (X2);

  Y = (double *) malloc (100 * sizeof(double));
  assert (Y);
  Y2 = (double *) malloc (100 * sizeof(double));
  assert (Y2);

  LCM = (CONNECTORS **) malloc (15 * sizeof (CONNECTORS*));
  assert (LCM);
  LCM2 = (CONNECTORS **) malloc (15 * sizeof (CONNECTORS*));
  assert (LCM2);

  PUM = (boolean **) malloc (15 * sizeof (boolean*));
  assert (PUM);
  PUM2 = (boolean **) malloc (15 * sizeof (boolean*));
  assert (PUM2);

  int i;
  for (i=0; i<15; i++) {
    LCM[i] = (CONNECTORS *) malloc (15 * sizeof (CONNECTORS));
    assert (LCM[i]);
    PUM[i] = (boolean *) malloc (15 * sizeof (boolean));
    assert (PUM[i]);
    LCM2[i] = (CONNECTORS *) malloc (15 * sizeof (CONNECTORS));
    assert (LCM2[i]);
    PUM2[i] = (boolean *) malloc (15 * sizeof (boolean));
    assert (PUM2[i]);
  }

  CMV = (boolean *) malloc (15 * sizeof (boolean));
  assert (CMV);
  CMV2 = (boolean *) malloc (15 * sizeof (boolean));
  assert (CMV2);

  FUV = (boolean *) malloc (15 * sizeof (boolean));
  assert (FUV);
  FUV2 = (boolean *) malloc (15 * sizeof (boolean));
  assert (FUV2);
}

static void copy (void)
{
  memcpy (X2, X, 100 * sizeof(double));
  memcpy (Y2, Y, 100 * sizeof(double));
  memcpy (LCM2, LCM, 15 * sizeof (CONNECTORS*));
  memcpy (PUM2, PUM, 15 * sizeof (boolean*));
  int i;
  for (i=0; i<15; i++) {
    memcpy (LCM2, LCM, 15 * sizeof (CONNECTORS));
    memcpy (PUM2, PUM, 15 * sizeof (boolean));
  }
  memcpy (CMV2, CMV, 15 * sizeof (boolean));
  memcpy (FUV2, FUV, 15 * sizeof (boolean));
  NUMPOINTS2 = NUMPOINTS;
  PARAMETERS2 = PARAMETERS;
  LAUNCH2 = LAUNCH;
}

static void check (void)
{
  if (NUMPOINTS != NUMPOINTS2) {
    printf ("NUMPOINTS was changed??\n");
    exit (-1);
  }
  if (memcmp(&PARAMETERS, &PARAMETERS2, sizeof(PARAMETERS)) != 0) {
    printf ("PARAMETERS was changed??\n");
    exit (-1);
  }
  if (memcmp(X,X2,NUMPOINTS*sizeof(double)) != 0) {
    printf ("X was changed??\n");
    exit (-1);
  }
  if (memcmp(Y,Y2,NUMPOINTS*sizeof(double)) != 0) {
    printf ("Y was changed??\n");
    exit (-1);
  }

  if (memcmp(LCM2, LCM, 15 * sizeof (CONNECTORS*)) != 0) {
    printf ("LCM* doesn't match\n");
    exit (-1);
  }
  if (memcmp(PUM2, PUM, 15 * sizeof (boolean*)) != 0) {
    printf ("PUM* doesn't match\n");
    exit (-1);
  }
  int i;
  for (i=0; i<15; i++) {
    if (memcmp(LCM2, LCM, 15 * sizeof (CONNECTORS)) != 0) {
      printf ("LCM doesn't match\n");
      exit (-1);
    }
    if (memcmp(PUM2, PUM, 15 * sizeof (boolean)) != 0) {
      printf ("PUM doesn't match\n");
      exit (-1);
    }
  }
  if (memcmp(CMV2, CMV, 15 * sizeof (boolean)) != 0) {
    printf ("CMV doesn't match\n");
    exit (-1);
  }
  if (memcmp(FUV2, FUV, 15 * sizeof (boolean)) != 0) {
    printf ("FUV doesn't match\n");
    exit (-1);
  }

  if (LAUNCH != LAUNCH2) {
    printf ("LAUNCH doesn't match\n");
    exit (-1);
  }
}

static const char *lcmstr (CONNECTORS c)
{
  switch (c) {
  case NOTUSED: return "NOTUSED";
  case ANDD: return "ANDD";
  case ORR: return "ORR";
  }
  assert(0);
}

static void print (void)
{
    printf ("\"NUMPOINTS\" : %d,\n", NUMPOINTS);
  int i;
  printf ("\"points\" : [\n");
  for (i=0; i<NUMPOINTS; i++) {
    printf ("[%lf, %lf]", X[i], Y[i]);
    if (i<NUMPOINTS-1) printf(", ");
  }
  printf("],\n");

  printf ("\"PUV\" : [\n");
    for (i=0; i<15; i++) {
	printf ("%s\n", PUM[i][i]? "true" : "false");
	if (i<15-1) printf(", ");
    }
    printf("],\n"); // end puv
  
  printf ("\"LCM\" : {\n");
  for (i=0; i<15; i++) {
    printf ("\"%d\" : [", i);
    int j;
    for (j=0; j<15; j++) {
      printf ("\"%s\" ", lcmstr(LCM[i][j]));
      if (j<15-1) printf(", ");
    }
    printf ("]\n");
    if (i<15-1) printf(", ");
  }
  printf("},\n");
//   for (i=0; i<15; i++) {
//     printf ("CMV[%d] = %s\n",
//             i, CMV[i] ? "true" : "false");
//   }
  
  printf("\"PARAMETERS\": { \n");
  printf ("\"LENGTH1\": %lf,\n", PARAMETERS.LENGTH1);
  printf ("\"RADIUS1\": %lf,\n", PARAMETERS.RADIUS1);
  printf ("\"EPSILON\": %lf,\n", PARAMETERS.EPSILON);
  printf ("\"AREA1\": %lf,\n", PARAMETERS.AREA1);
  printf ("\"Q_PTS\": %d,\n", PARAMETERS.Q_PTS);
  printf ("\"QUADS\": %d,\n", PARAMETERS.QUADS);
  printf ("\"DIST\": %lf,\n", PARAMETERS.DIST);
  printf ("\"N_PTS\": %d,\n", PARAMETERS.N_PTS);
  printf ("\"K_PTS\": %d,\n", PARAMETERS.K_PTS);
  printf ("\"A_PTS\": %d,\n", PARAMETERS.A_PTS);
  printf ("\"B_PTS\": %d,\n", PARAMETERS.B_PTS);
  printf ("\"C_PTS\": %d,\n", PARAMETERS.C_PTS);
  printf ("\"D_PTS\": %d,\n", PARAMETERS.D_PTS);
  printf ("\"E_PTS\": %d,\n", PARAMETERS.E_PTS);
  printf ("\"F_PTS\": %d,\n", PARAMETERS.F_PTS);
  printf ("\"G_PTS\": %d,\n", PARAMETERS.G_PTS);
  printf ("\"LENGTH2\": %lf,\n", PARAMETERS.LENGTH2);
  printf ("\"RADIUS2\": %lf,\n", PARAMETERS.RADIUS2);
  printf ("\"AREA2\": %lf\n", PARAMETERS.AREA2);
  printf("}\n");
}

static CONNECTORS rand_con (void)
{
  int i = rand()%3;
  if (i==0) return NOTUSED;
  if (i==1) return ORR;
  return ANDD;
}

static void random_instance (int n)
{

  NUMPOINTS = 2 + (rand()%(n-1));

  {
  here1:
    PARAMETERS.LENGTH1 = randf6();
    if (PARAMETERS.LENGTH1 < 0) goto here1;
  }

  {
  here2:
    PARAMETERS.RADIUS1 = randf6();
    if (PARAMETERS.RADIUS1 < 0) goto here2;
  }

  {
  here3:
    PARAMETERS.EPSILON = randf1();
    if (PARAMETERS.EPSILON < 0 ||
	PARAMETERS.EPSILON >= PI) goto here3;
  }

  {
  here4:
    PARAMETERS.AREA1 = randf6();
    if (PARAMETERS.AREA1 < 0) goto here4;
  }

  PARAMETERS.Q_PTS = 2 + (rand()%(NUMPOINTS-1));

  PARAMETERS.QUADS = 1 + rand()%3;

  {
  here5:
    PARAMETERS.DIST = randf6();
    if (PARAMETERS.DIST < 0) goto here5;
  }

  if (NUMPOINTS<3) {
    PARAMETERS.N_PTS = randn();
  } else {
    PARAMETERS.N_PTS = 3 + (rand()%(NUMPOINTS-2));
  }

  if (NUMPOINTS<3) {
    PARAMETERS.K_PTS = randn();
  } else {
    PARAMETERS.K_PTS = 1 + (rand()%(NUMPOINTS-2));
  }

  if (NUMPOINTS<5) {
    PARAMETERS.A_PTS = randn();
    PARAMETERS.B_PTS = randn();
  } else {
  here6:
    PARAMETERS.A_PTS = rand()%NUMPOINTS;
    PARAMETERS.B_PTS = rand()%NUMPOINTS;
    if (PARAMETERS.A_PTS < 1) goto here6;
    if (PARAMETERS.B_PTS < 1) goto here6;
    if ((PARAMETERS.A_PTS + PARAMETERS.B_PTS) > (NUMPOINTS-3)) goto here6;
  }

  if (NUMPOINTS<5) {
    PARAMETERS.C_PTS = randn();
    PARAMETERS.D_PTS = randn();
  } else {
  here7:
    PARAMETERS.C_PTS = rand()%NUMPOINTS;
    PARAMETERS.D_PTS = rand()%NUMPOINTS;
    if (PARAMETERS.C_PTS < 1) goto here7;
    if (PARAMETERS.D_PTS < 1) goto here7;
    if ((PARAMETERS.C_PTS + PARAMETERS.D_PTS) > (NUMPOINTS-3)) goto here7;
  }

  if (NUMPOINTS<5) {
    PARAMETERS.E_PTS = randn();
    PARAMETERS.F_PTS = randn();
  } else {
  here8:
    PARAMETERS.E_PTS = rand()%NUMPOINTS;
    PARAMETERS.F_PTS = rand()%NUMPOINTS;
    if (PARAMETERS.E_PTS < 1) goto here8;
    if (PARAMETERS.F_PTS < 1) goto here8;
    if ((PARAMETERS.E_PTS + PARAMETERS.F_PTS) > (NUMPOINTS-3)) goto here8;
  }

  if (NUMPOINTS<3) {
    PARAMETERS.G_PTS = randn();
  } else {
  here9:
    PARAMETERS.G_PTS = rand()%NUMPOINTS;
    if (PARAMETERS.G_PTS < 1) goto here9;
    if (PARAMETERS.G_PTS > (NUMPOINTS-2)) goto here9;
  }

  {
  here10:
    PARAMETERS.LENGTH2 = randf6();
    if (PARAMETERS.LENGTH2 < 0) goto here10;
  }

  {
  here11:
    PARAMETERS.RADIUS2 = randf6();
    if (PARAMETERS.RADIUS2 < 0) goto here11;
  }


  {
  here12:
    PARAMETERS.AREA2 = randf6();
    if (PARAMETERS.AREA2 < 0) goto here12;
  }

  // TODO separate out probabilities for different options
  double PROB;
 here99:
  PROB = -1.0;
  if (PROB>0.50) goto here99;

  int i;
  for (i=0; i<NUMPOINTS; i++) {

    X[i] = randf6();
    Y[i] = randf6();

    if (1) {

      // snap to X axis
      if (randf()<PROB) {
	X[i] = 0.0f;
      }

      // snap to Y axis
      if (randf()<PROB) {
	Y[i] = 0.0f;
      }

      // same X as previous point
      if (i>0 && randf()<PROB) {
	X[i] = X[rand()%i];
      }

      // same Y as previous point
      if (i>0 && randf()<PROB) {
	Y[i] = Y[rand()%i];
      }

      // same as previous point
      if (i>0 && randf()<PROB) {
	int xx = rand()%i;
	X[i] = X[xx];
	Y[i] = Y[xx];
      }

      // perturb X
      if (randf()<PROB) {
	X[i] += 0.001f * ((rand()%11)-5);
	if (X[i] > 1000000.0f) X[i] = 1000000.0f;
	if (X[i] < -1000000.0f) X[i] = -1000000.0f;
      }

      // perturb Y
      if (randf()<PROB) {
	Y[i] += 0.001f * ((rand()%11)-5);
	if (Y[i] > 1000000.0f) Y[i] = 1000000.0f;
	if (Y[i] < -1000000.0f) Y[i] = -1000000.0f;
      }

      // TODO make colinear with 2 other points
      // easy would be midpoint
      // then need to snap to grid point
#if 0
      if (0) {
	int xx = rand()%(i-1);
      }
#endif
    }
  }

  for (i=0; i<15; i++) {
    PUM[i][i] = rand()%2;
    int j;
    for (j=0; j<15; j++) {
      LCM[i][j] = LCM[j][i] = rand_con();
    }
  }
}

#define REPS (10000)

