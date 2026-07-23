#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <arpa/inet.h> 

int main(int argc, char* argv[])
{
    if (argc < 2) {
        fprintf(stderr, "syntax : %s <file1> [<file2>...]\n", argv[0]);
        fprintf(stderr, "sample : %s a.bin b.bin c.bin\n", argv[0]);
        return 1;
    }

    uint32_t sum = 0;
    uint32_t values[argc - 1]; 

    for (int i = 1; i < argc; i++) {
        FILE* fp = fopen(argv[i], "rb");
        if (fp == NULL) {
            fprintf(stderr, "error : cannot open file '%s'\n", argv[i]);
            return 1;
        }

        uint32_t nbo_value; 
        size_t nread = fread(&nbo_value, sizeof(nbo_value), 1, fp);
        fclose(fp);

        if (nread != 1) {
            fprintf(stderr, "error : file '%s' is smaller than 4 bytes\n", argv[i]);
            return 1;
        }

        uint32_t host_value = ntohl(nbo_value); 
        values[i - 1] = host_value;
        sum += host_value;  
    }

 
    for (int i = 0; i < argc - 1; i++) {
        printf("%u(0x%08x)", values[i], values[i]);
        if (i != argc - 2) {
            printf(" + ");
        }
    }
    printf(" = %u(0x%08x)\n", sum, sum);

    return 0;
}
