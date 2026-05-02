//////////////////////////////////////////////////////////////////////////////

#include "decide.h"
#include <assert.h>
#include <stdio.h>

#define STATIC static
// #define STATIC

struct point {
  double x,y;
};

STATIC struct point get_point (int i)
{
  struct point p;
  p.x = X[i];
  p.y = Y[i];
  return p;
}

STATIC double dist (struct point p1,
		    struct point p2)
{
  double xd = p1.x-p2.x;
  double yd = p1.y-p2.y;
  return sqrt((xd*xd) + (yd*yd));
}

STATIC double magnitude (struct point p)
{
  struct point p2;
  p2.x = 0.0f;
  p2.y = 0.0f;
  return dist (p, p2);
}

STATIC double dot (struct point p1,
		   struct point p2)
{
  return (p1.x * p2.x) + (p1.y * p2.y);
}

STATIC struct point subtract (struct point p1,
			      struct point p2)
{
  struct point p;
  p.x = p1.x - p2.x;
  p.y = p1.y - p2.y;
  return p;
}

STATIC struct point add (struct point p1,
			 struct point p2)
{
  struct point p;
  p.x = p1.x + p2.x;
  p.y = p1.y + p2.y;
  return p;
}

STATIC struct point scalar_mul (struct point p,
				double d)
{
  struct point p2;
  p2.x = p.x * d;
  p2.y = p.y * d;
  return p2;
}

STATIC double dmin (double a,
		    double b)
{
  if (a<b) return a;
  return b;
}

STATIC double dmax (double a,
		    double b)
{
  if (a>b) return a;
  return b;
}

// code adapted from here:
// http://en.wikipedia.org/wiki/Distance_from_a_point_to_a_line
STATIC double pt_line_dist (struct point a,
			    struct point b,
			    struct point p)
{
  double normalLen = hypot (b.x-a.x, b.y-a.y);
  return fabs ( (p.x-a.x) * (b.y-a.y) - (p.y-a.y) * (b.x - a.x) ) / normalLen;
}

STATIC void bbox3 (struct point a,
		   struct point b,
		   struct point c,
		   struct point *bb1,
		   struct point *bb2)
{
  double minx = dmin(a.x,b.x);
  minx = dmin(minx,c.x);
  double miny = dmin(a.y,b.y);
  miny = dmin(miny,c.y);
  double maxx = dmax(a.x,b.x);
  maxx = dmax(maxx,c.x);
  double maxy = dmax(a.y,b.y);
  maxy = dmax(maxy,c.y);
  bb1->x = minx;
  bb1->y = miny;
  bb2->x = maxx;
  bb2->y = maxy;
}

STATIC struct point middle (struct point a,
			    struct point b)
{
  return scalar_mul (add (a, b), 0.5f);
}

STATIC double circum_radius(struct point p1, struct point p2, struct point p3)
{
  /* Find the distances between each pair of points, each of which forms one
   * side of the inscribed triangle. */
  double a = dist(p1, p2);
  double b = dist(p1, p3);
  double c = dist(p2, p3);

  /* Make sure we aren't tryin to find the square root of a negative number. */
  double radicand = (a+b+c)*(b+c-a)*(c+a-b)*(a+b-c);
  if (DOUBLECOMPARE(radicand, 0.0) == EQ || DOUBLECOMPARE(radicand, 0.0) == LT)
    return 0.0;
  
  /* Find the denominator to make sure we aren't dividing by zero. */
  double denom = sqrt(radicand);
  if (DOUBLECOMPARE(denom, 0.0) == EQ)
    return 0.0;

  /* Calculate and returns the radius of the circumscribing circle. */
  return (a*b*c)/denom;
}

#if 1
/*
 * Returns the radius of the minimum enclosing circle for three points.
 */
STATIC double minimum_bounding_radius(struct point p1, struct point p2, struct point p3)
{
  /* Find the lengths of the three sides. */
  double d1 = dist(p1, p2);
  double d2 = dist(p1, p3);
  double d3 = dist(p2, p3);

  /* Arbitrarily pick the first side to be the proposed hypotenuse. */
  double dmax = d1;
  double da = d2;
  double db = d3;

  /* Determine the lengths of the hypotenuse and the two shorter sides. */
  if((DOUBLECOMPARE(d3, dmax) == GT))
  {
    dmax = d3;
    da = d1;
    db = d2;
  }

  if((DOUBLECOMPARE(d2, dmax) == GT))
  {
    dmax = d2;
    da = d1;
    db = d3;
  }

  /* Calculate the square of the hypotenuse. */
  double h2 = (dmax * dmax);

  /* Special co-linear case. */
  if((DOUBLECOMPARE((da*da)+(db*db), h2) == EQ))
    return (dmax * 0.5);

  /* If (a^2 + b^2) is less than c^2, then the triangle is obtuse and the
   * hypotenuse is equal to the diameter of the enclosing circle. */
  if((DOUBLECOMPARE((da*da)+(db*db), h2) == LT))
    return (dmax * 0.5);

  /* If the triangle is not obtuse, then all three points lie on the circum-
   * ference of the enclosing circle, so we return the circumsribing radius. */
  else
    return circum_radius(p1, p2, p3);
}
#endif

#if 1
// code adapted from: http://realtimecollisiondetection.net/blog/?p=20
STATIC double minimum_bounding_radius_2 (struct point a,
				       struct point b,
				       struct point c,
				       struct point *_center)
{
  printf ("a.x = %lf, a.y = %lf\n", a.x, a.y);
  printf ("b.x = %lf, b.y = %lf\n", b.x, b.y);
  printf ("c.x = %lf, c.y = %lf\n", c.x, c.y);
  double dotABAB = dot(subtract(b,a), subtract(b,a));
  double dotABAC = dot(subtract(b,a), subtract(c,a));
  double dotACAC = dot(subtract(c,a), subtract(c,a));
  printf("%lf %lf %lf %lf\n", subtract(b,a).x, subtract(b,a).y,
         subtract(c,a).x, subtract(c,a).y);
  double d = 2 * ((dotABAB*dotACAC) - (dotABAC*dotABAC));
  struct point referencePt = a;
  struct point center;
  printf("%lf %lf %lf d = %lf\n", dotABAB, dotABAC, dotACAC, d);
  if (DOUBLECOMPARE(fabs(d),0) == EQ) {
    printf("colinear\n");
    // a, b, and c lie on a line. Circle center is center of AABB of the
    // points, and radius is distance from circle center to AABB corner
    struct point bb1, bb2;
    bbox3 (a, b, c, &bb1, &bb2);
    center = middle (bb1, bb2);
    referencePt = bb1;
  } else {
    double s = (dotABAB*dotACAC - dotACAC*dotABAC) / d;
    double t = (dotACAC*dotABAB - dotABAB*dotABAC) / d;
    printf("not colinear; s = %lf t = %lf\n", s, t);
    // s controls height over AC, t over AB, (1-s-t) over BC
    if (s <= 0.0f) {
      center = middle (a,c);
    } else if (t <= 0.0f) {
      center = middle (a,b);
    } else if (s + t >= 1.0f) {
      center = middle (b,c);
      referencePt = b;
    } else {
      center = add(a,add(scalar_mul(subtract(b,a),s),scalar_mul(subtract(c,a),t)));
    }
  }
  *_center = center;
  double r = sqrt(dot(subtract(center,referencePt),subtract(center,referencePt)));
  printf ("rad = %lf (center = %lf, %lf)\n", r, center.x, center.y);
  return r;
}
#endif

#if 0
STATIC double angle_points (struct point a,
			    struct point b,
			    struct point c)
{
  struct point vec1 = subtract(a,b);
  struct point vec2 = subtract(b,c);
  double d = dot(vec1,vec2);
  return acos (d / (magnitude(vec1)*magnitude(vec2)));
}
#endif

#if 0
STATIC double angle_points (struct point p0,
			    struct point p1,
			    struct point p2)
{
  long double a = powl((long double)p1.x-p0.x,2) + powl((long double)p1.y-p0.y, 2);
  long double b = powl((long double)p1.x-p2.x,2) + powl((long double)p1.y-p2.y, 2);
  long double c = powl((long double)p2.x-p0.x,2) + powl((long double)p2.y-p0.y, 2);
  if (sqrtl(4*a*b)==0) return PI;
  return acosl((a+b-c)/sqrtl(4*a*b));
}

#endif

// grabbed this one from team 9
double angle_points(struct point z1, struct point z2, struct point z3){
  struct point a = subtract(z1,z2);
  struct point b = subtract(z3,z2);
  double angle, denom = sqrt(a.x*a.x + a.y*a.y)*sqrt(b.x*b.x + b.y*b.y);
  if(denom == 0)
    {
      return PI;
    }
  double dividend = (a.x * b.x + a.y * b.y) / denom;
  if (dividend > 1.0){
    dividend = 1.0;
  }
  else if(dividend < -1.0){
    dividend = -1.0;
  }
  angle = acos(dividend);
  return angle;
}

STATIC boolean same_point (struct point a,
			   struct point b)
{
  return ((DOUBLECOMPARE(a.x,b.x) == EQ) &&
	  (DOUBLECOMPARE(a.y,b.y) == EQ));
}

#if 0
// unstable for nearly-degenerate triangles?
STATIC double triangle_area (struct point a,
			     struct point b,
			     struct point c)
{
  // Heron's formula
  double d1 = dist (a,b);
  double d2 = dist (b,c);
  double d3 = dist (c,a);
  double s = (d1 + d2 + d3) / 2.0;
  double area = sqrt (s * (s-d1) * (s-d2) * (s-d3));
  return area;
}
#endif

// grabbed from team 5 fall 2014
STATIC double triangle_area(struct point a, struct point b, struct point c)
{
  /* Create two 2D vectors, with b & c as the ends and a as the shared vertex.
   * They can also be thought of as 3D vectors with no z component. */
  struct point ab = { b.x-a.x, b.y-a.y };
  struct point ac = { c.x-a.x, c.y-a.y };

  /* Compute the z component of the cross product -- it's twice the area of the
   * triangle defined by the three points. */
  double cross = ab.x*ac.y - ab.y*ac.x;

  /* The cross product can be negative, but the area can't... */
  return fabs(cross*0.5);
}

STATIC int get_quad (struct point p)
{
  if (DOUBLECOMPARE(p.x,0) != LT &&
      DOUBLECOMPARE(p.y,0) != LT) return 1;

  if (DOUBLECOMPARE(p.x,0) != GT &&
      DOUBLECOMPARE(p.y,0) != LT) return 2;

  if (DOUBLECOMPARE(p.x,0) != GT &&
      DOUBLECOMPARE(p.y,0) != GT) return 3;

  return 4;
}

STATIC int compare_angle (struct point a,
			  struct point b,
			  struct point c)
{
  if (!same_point(a,b) && !same_point(b,c)) {
    double angle = angle_points (a,b,c);
    if ((DOUBLECOMPARE(angle,PI-PARAMETERS.EPSILON) == LT) ||
	(DOUBLECOMPARE(angle,PI+PARAMETERS.EPSILON) == GT)) {
      return 1;
    }
  }
  return 0;
}

STATIC boolean lic0 (void)
{
  int i;
  assert (PARAMETERS.LENGTH1>=0);
  for (i=0; i<NUMPOINTS-1; i++) {
    struct point a = get_point(i);
    struct point b = get_point(i+1);
    double d = dist (a,b);
    if (DOUBLECOMPARE(d,PARAMETERS.LENGTH1) == GT) return 1;
  }
  return 0;
}

// see: minimum bounding circle / smallest enclosing circle
STATIC boolean lic1 (void)
{
  assert (PARAMETERS.RADIUS1>=0);
  if (NUMPOINTS < 3) return 0;
  int i;
  for (i=0; i<NUMPOINTS-2; i++) {
    struct point a = get_point(i);
    struct point b = get_point(i+1);
    struct point c = get_point(i+2);
    // struct point center;
    double r = minimum_bounding_radius (a,b,c);
//     printf ("i = %d, r = %lf, PARAMETERS.RADIUS1 = %lf, compare = %d\n",
//             i, r, PARAMETERS.RADIUS1,
//             DOUBLECOMPARE(r,PARAMETERS.RADIUS1));
    if (DOUBLECOMPARE(r,PARAMETERS.RADIUS1) == GT) return 1;
  }
  return 0;
}

STATIC boolean lic2 (void)
{
  assert (PARAMETERS.EPSILON >= 0);
  assert (PARAMETERS.EPSILON < PI);
  if (NUMPOINTS < 3) return 0;
  int i;
  for (i=0; i<NUMPOINTS-2; i++) {
    struct point a = get_point(i);
    struct point b = get_point(i+1);
    struct point c = get_point(i+2);
    if (compare_angle(a,b,c)) return 1;
  }
  return 0;
}

STATIC boolean lic3 (void)
{
  assert (PARAMETERS.AREA1>=0);
  if (NUMPOINTS < 3) return 0;
  int i;
  for (i=0; i<NUMPOINTS-2; i++) {
    struct point a = get_point(i);
    struct point b = get_point(i+1);
    struct point c = get_point(i+2);
    double area = triangle_area(a,b,c);
    // printf ("area = %lf\n", area);
    if (DOUBLECOMPARE(area,PARAMETERS.AREA1) == GT) return 1;
  }
  return 0;
}

STATIC boolean lic4 (void)
{
  int q_pts = PARAMETERS.Q_PTS;
  int QUADS = PARAMETERS.QUADS;
  assert (q_pts >= 2);
  assert (q_pts <= NUMPOINTS);
  assert (QUADS >= 1);
  assert (QUADS <= 3);
  int i;
  for (i=0; i<NUMPOINTS-q_pts+1; i++) {
    int j;
    boolean quads[5] = {0, 0, 0, 0, 0};
    for (j=0; j<q_pts; j++) {
      quads[get_quad(get_point(i+j))] = 1;
    }
    int nquads = quads[1] + quads[2] + quads[3] + quads[4];
    if (nquads > QUADS) return 1;
  }
  return 0;
}

STATIC boolean lic5 (void)
{
  int i;
  for (i=0; i<NUMPOINTS-1; i++) {
    struct point a = get_point(i);
    struct point b = get_point(i+1);
    if (DOUBLECOMPARE(b.x - a.x, 0) == LT) {
      return 1;
    }
  }
  return 0;
}

STATIC boolean lic6 (void)
{
  if (NUMPOINTS < 3) return 0;

  int n_pts = PARAMETERS.N_PTS;
  assert (3 <= n_pts);
  assert (n_pts <= NUMPOINTS);
  double DIST = PARAMETERS.DIST;
  assert (DIST >= 0);

  int i;
  for (i=0; i<NUMPOINTS-n_pts+1; i++) {
    struct point p1 = get_point(i);
    struct point p2 = get_point(i+n_pts-1);
    int j;
    for (j=1; j<n_pts-1; j++) {
      if (same_point(p1,p2)) {
	if (DOUBLECOMPARE(dist(p1,get_point(i+j)),DIST)==GT) {
	  return 1;
	}
      } else {
	if (DOUBLECOMPARE(pt_line_dist(p1,p2,get_point(i+j)),DIST)==GT) {
	  return 1;
	}
      }
    }
  }
  return 0;
}

STATIC boolean lic7 (void)
{
  if (NUMPOINTS < 3) return 0;

  int k_pts = PARAMETERS.K_PTS;
  assert (k_pts >= 1);
  assert (k_pts <= NUMPOINTS-2);

  int i;
  for (i=0; i<(NUMPOINTS-(k_pts+1)); i++) {
    double d = dist (get_point(i), get_point(i+k_pts+1));
    if (DOUBLECOMPARE(d,PARAMETERS.LENGTH1)==GT) return 1;
  }
  return 0;
}

STATIC boolean lic8 (void)
{
  if (NUMPOINTS < 5) return 0;

  int a_pts = PARAMETERS.A_PTS;
  assert (a_pts>=1);
  int b_pts = PARAMETERS.B_PTS;
  assert (b_pts>=1);
  assert ((a_pts+b_pts) <= (NUMPOINTS-3));

  int i;
  for (i=0; i<(NUMPOINTS-(a_pts+b_pts+2)); i++) {
    struct point p1 = get_point (i);
    struct point p2 = get_point (i+a_pts+1);
    struct point p3 = get_point (i+a_pts+b_pts+2);
    // struct point center;
    double r = minimum_bounding_radius (p1, p2, p3);
    if (DOUBLECOMPARE(r,PARAMETERS.RADIUS1) == GT) {
      return 1;
    }
  }
  return 0;
}

STATIC boolean lic9 (void)
{
  if (NUMPOINTS < 5) return 0;

  int c_pts = PARAMETERS.C_PTS;
  assert (c_pts>=1);
  int d_pts = PARAMETERS.D_PTS;
  assert (d_pts>=1);
  assert ((c_pts+d_pts) <= (NUMPOINTS-3));

  int i;
  for (i=0; i<(NUMPOINTS-(c_pts+d_pts+2)); i++) {
    struct point a = get_point (i);
    struct point b = get_point (i+c_pts+1);
    struct point c = get_point (i+c_pts+d_pts+2);
    if (compare_angle(a,b,c)) return 1;
  }
  return 0;
}

STATIC boolean lic10 (void)
{
  if (NUMPOINTS < 5) return 0;

  int e_pts = PARAMETERS.E_PTS;
  assert (e_pts>=1);
  int f_pts = PARAMETERS.F_PTS;
  assert (f_pts>=1);
  assert ((e_pts+f_pts) <= (NUMPOINTS-3));

  int i;
  for (i=0; i<(NUMPOINTS-(e_pts+f_pts+2)); i++) {
    struct point a = get_point (i);
    struct point b = get_point (i+e_pts+1);
    struct point c = get_point (i+e_pts+f_pts+2);
    double area = triangle_area(a,b,c);
    if (DOUBLECOMPARE(area,PARAMETERS.AREA1) == GT) return 1;
  }
  return 0;
}

STATIC boolean lic11 (void)
{
  if (NUMPOINTS < 3) return 0;

  int g_pts = PARAMETERS.G_PTS;
  assert (g_pts >= 1);
  assert (g_pts <= NUMPOINTS-2);

  int i;
  for (i=0; i<(NUMPOINTS-(g_pts+1)); i++) {
    struct point a = get_point(i);
    struct point b = get_point(i+g_pts+1);
    if (DOUBLECOMPARE(b.x - a.x, 0) == LT) {
      return 1;
    }
  }
  return 0;
}

STATIC boolean lic12 (void)
{
  if (NUMPOINTS < 3) return 0;

  int k_pts = PARAMETERS.K_PTS;
  assert (k_pts >= 1);
  assert (k_pts <= NUMPOINTS-2);

  int i;
  int flag1 = 0;
  int flag2 = 0;
  for (i=0; i<(NUMPOINTS-(k_pts+1)); i++) {
    double d = dist (get_point(i), get_point(i+k_pts+1));
    if (DOUBLECOMPARE(d,PARAMETERS.LENGTH1)==GT) flag1 = 1;
    if (DOUBLECOMPARE(d,PARAMETERS.LENGTH2)==LT) flag2 = 1;
    if (flag1 && flag2) return 1;
  }
  return 0;
}

STATIC boolean lic13 (void)
{
  if (NUMPOINTS < 5) return 0;

  int a_pts = PARAMETERS.A_PTS;
  assert (a_pts>=1);
  int b_pts = PARAMETERS.B_PTS;
  assert (b_pts>=1);
  assert ((a_pts+b_pts) <= (NUMPOINTS-3));

  int i;
  int flag1 = 0;
  int flag2 = 0;
  for (i=0; i<(NUMPOINTS-(a_pts+b_pts+2)); i++) {
    struct point p1 = get_point (i);
    struct point p2 = get_point (i+a_pts+1);
    struct point p3 = get_point (i+a_pts+b_pts+2);
    // struct point center;
    double r = minimum_bounding_radius (p1, p2, p3);
    if (DOUBLECOMPARE(r, PARAMETERS.RADIUS1) != LT) flag1 = 1;
    if (DOUBLECOMPARE(r, PARAMETERS.RADIUS2) != GT) flag2 = 1;
    if (flag1 && flag2) return 1;
  }
  return 0;
}

STATIC boolean lic14 (void)
{
  if (NUMPOINTS < 5) return 0;

  int e_pts = PARAMETERS.E_PTS;
  assert (e_pts>=1);
  int f_pts = PARAMETERS.F_PTS;
  assert (f_pts>=1);
  assert ((e_pts+f_pts) <= (NUMPOINTS-3));

  int i;
  int flag1 = 0;
  int flag2 = 0;
  for (i=0; i<(NUMPOINTS-(e_pts+f_pts+2)); i++) {
    struct point a = get_point (i);
    struct point b = get_point (i+e_pts+1);
    struct point c = get_point (i+e_pts+f_pts+2);
    double area = triangle_area(a,b,c);
    if (DOUBLECOMPARE(area,PARAMETERS.AREA1) == GT) flag1 = 1;
    if (DOUBLECOMPARE(area,PARAMETERS.AREA2) == LT) flag2 = 1;
    if (flag1 && flag2) return 1;
  }
  return 0;
}

void JDR_DECIDE (void)
{
  assert (NUMPOINTS>=2);
  assert (NUMPOINTS<=100);

  {
    int i;
    for (i=0; i<15; i++) {
      int j;
      for (j=0; j<15; j++) {
	assert (LCM[i][j] == LCM[j][i]);
      }
    }
  }

  CMV[0] = lic0();
  CMV[1] = lic1();
  CMV[2] = lic2();
  CMV[3] = lic3();
  CMV[4] = lic4();
  CMV[5] = lic5();
  CMV[6] = lic6();
  CMV[7] = lic7();
  CMV[8] = lic8();
  CMV[9] = lic9();
  CMV[10] = lic10();
  CMV[11] = lic11();
  CMV[12] = lic12();
  CMV[13] = lic13();
  CMV[14] = lic14();

  int i;
  for (i=0; i<15; i++) {
    int j;
    for (j=0; j<15; j++) {
      if (i != j) {
	boolean b;
	switch (LCM[i][j]) {
	case NOTUSED:
	  b = 1;
	  break;
	case ORR:
	  b = CMV[i] || CMV[j];
	  break;
	case ANDD:
	  b = CMV[i] && CMV[j];
	  break;
	default:
	  assert (0);
	  b = 0; // make GCC happy when assertions are disabled...
	}
	PUM[i][j] = b;
      }
    }
  }

  for (i=0; i<15; i++) {
    if (PUM[i][i]) {
      boolean b = 1;
      int j;
      for (j=0; j<15; j++) {
	b &= PUM[i][j];
      }
      FUV[i] = b;
    } else {
      FUV[i] = 1;
    }
  }

  for (i=0; i<15; i++) {
    if (FUV[i] == 0) {
      LAUNCH = 0;
      return;
    }
  }

  LAUNCH = 1;
}

//////////////////////////////////////////////////////////////////////////////
