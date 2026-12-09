#include <stdio.h>
#include "io.h"
#include "util.h"
#include <stdlib.h>
#include <unistd.h>

int main(int args, char** argv) {
    if (args != 4) {
        perror("Wrong amount of input");
        return 1;
    }

    // Get points
    FILE *pointFile = fopen(argv[1],"r");
    if (!pointFile) {
        perror("Points file open error");
        return 1;
    }
    
    int n, d;
    double* points = read_points(pointFile, &n, &d);

    fclose(pointFile);

    // Read queries
    FILE *queryFile = fopen(argv[2],"r");
    if (!queryFile) {
        perror("Query file open error");
        free(points);
        return 1;
    }
    
    int q_n, q_d;
    double* queries = read_points(queryFile, &q_n, &q_d);

    fclose(queryFile);

    if (d != q_d) {
        perror("Point and query dimension mismatch");
        free(points);
        free(queries);
        return 1;
    }

    // Read Index
    FILE *indexFile = fopen(argv[3],"r");
    if (!indexFile) {
        perror("index file open error");
        free(points);
        free(queries);
        return 1;
    }

    int i_n, k;
    int* indexes = read_indexes(indexFile, &i_n, &k);

    fclose(indexFile);

    if (q_n != i_n) {
        perror("Query and index count mismatch");
        free(points);
        free(queries);
        free(indexes);
        return 1;
    }

    printf("Data read, checking results...\n");
    char* progressString = malloc(sizeof(char)*11);
    progressString[10] = '\0';
    for (int i = 0; i < 10; i++)
        progressString[i] = ' ';

    for (int query = 0; query < q_n; query++) {
        // Update progress
        int progress = query * 100 / q_n;
        int lastProgress = (query-1) * 100 / q_n;
        for (int i = lastProgress / 10; i < progress / 10 && i >= 0; i++)
            progressString[i] = '+';
        
        //print progress
        printf("Progress: [%s] - %d%%\r", progressString, progress);
        fflush(stdout);

        // Getting distance threshold
        double queryMaxIndexDistance = 0.0;
        for (int i = 0; i < k; i++) {
            double dist = distance(d, &queries[query * d], &points[indexes[query * k + i] * d]);
            if (dist > queryMaxIndexDistance)
                queryMaxIndexDistance = dist;
        }

        // assert that only index points are closer than that border
        for (int i = 0; i < n; i++) {
            double dist = distance(d, &queries[query * d], &points[i*d]);
            if (dist < queryMaxIndexDistance) {
                // check wether the points is in index
                int safe = 0;
                for (int j = 0; j < k; j++)
                    if (indexes[query * k + j] == i) {
                        safe++;
                        break;
                    }
                
                if (safe == 0) {
                    // Number isnt in index and verification has failed
                    printf("X Verifycation failed at query %d\n", query);
                    return 0;
                }
            }
        }
        
    }
    printf("Progress: [++++++++++] - %d%%\n", 100);
    printf("Verifycation succes!\n");

    return 0;
}