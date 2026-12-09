#include "bruteforce.h"
#include "util.h"
#include <stdlib.h>
#include <assert.h>

int* knn(int k, int d, int n, const double *points, const double* query) {
  // initialize array
  int* k_nn_array = malloc(sizeof(int) * k);
  for (int i = 0; i < k; i++)
    k_nn_array[i] = -1;

  // loop over all elements and check
  for (int p = 0; p < n; p++)
    insert_if_closer(k, d, points, k_nn_array, query, p);

  return k_nn_array;
}

