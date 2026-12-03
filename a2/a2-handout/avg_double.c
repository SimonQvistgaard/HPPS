#include "numlib.h"
#include <stdio.h>

int main() {
    unsigned n = 0;
    double sum = 0.0;
    while(1) {
        double out = 0.0;
        int status = read_double_bin(stdin, &out);
        printf("%f - %d\n", out, status);
        switch (status)
        {
        case 1:
            printf("Error");
            return 1;

        case EOF:
            if (n > 0)
                write_double_ascii(stdout, sum / n);
            else
                printf("No input");
            // end of file
            return 0;
        
        }
        sum += out;
        n++;
    }
}