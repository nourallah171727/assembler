#include <stdio.h>

#include "assembler.h"

int main(int argc, char** argv) {
    // TODO: Parse command line argument to get input file name
    // TODO: Parse command line option "-o" to get output file name

    // TODO: Read input from input file
    char* input = NULL;

    size_t output_size = assemble(input, NULL);
    if (output_size == 0) {
        fprintf(stderr, "Failed to assemble the input.\n");
        return 1;
    }

    // TODO: Allocate memory for the output buffer
    instruction_t* output = NULL;

    assemble(input, output);

    // TODO: Write the output to the output file


    return 0;
}