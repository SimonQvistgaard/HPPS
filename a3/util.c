#include "util.h"
#include <math.h>
#include <stdio.h>
#include <assert.h>

double distance(int d, const double *x, const double *y) {
  double sum = 0;
  for (int i = 0; i < d; i++)
    sum += pow(x[i] - y[i], 2.0);
  
  return sqrt(sum);
}

int insert_if_closer(int k, int d,
  const double *points, int *closest, const double *query,
  int candidate) {
  
  // check wether to insert item
  double candidateDistance = distance(d, &points[candidate*d], query);  
  if (closest[k-1] != -1 && distance(d, &points[closest[k-1]*d], query) < candidateDistance)
    return 0;

  // maintain ascending order in array
  for (unsigned int i = k-2; i >= 0; --i) {
    if (closest[i] == -1)
      continue;

    if (distance(d, &points[closest[i]*d], query) < candidateDistance) {
      closest[i+1] = candidate;
      return 1;
    }

    closest[i+1] = closest[i];
  }

  closest[0] = candidate;
  return 1;
}
