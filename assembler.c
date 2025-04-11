#include "assembler.h"
#include <stdio.h>
#include <string.h>

char* remove_comments(const char* input) {
    // TODO: Copy the input code into a new buffer.
    // Then, remove comments by replacing '#' and all characters after it with spaces (' ').
    
    return NULL;
}

char* split_next_line(const char* code, char* instruction, char* arg1, char* arg2, char* arg3) {
    // TODO: Split the first line of the given `code` string into the components of an ASM instruction: instruction, arg1, arg2, and arg3.
    // Copy the instruction and arguments into the provided buffers.
    // If an argument is not present, set it to an empty string ("\0").
    // Finally, return the pointer to the start of the next line in the code or NULL if there are no more lines.
    return NULL;
}

instruction_t assemble_single_instruction(char* instruction, char* arg1, char* arg2, char* arg3) {
    // TODO: Translate a single instruction into its binary representation.
    // Parse the required registers and immediates and return 0 if parsing fails.

    return 0;
}

size_t assemble(const char* input, instruction_t* output) {
    // TODO: Add error handling, memory allocation, and deallocation and security checks to the code.
    // Make sure to handle whitespaces (' ' and '\t') and newlines correctly.
    // Alternatively, you can implement the `assemble` function from scratch without implementing the helper functions.

    char* code = remove_comments(input);

    // TODO: Allocate memory for the instruction and arguments.
    char* instruction = NULL;
    char* arg1 = NULL;
    char* arg2 = NULL;
    char* arg3 = NULL;

    while(code = split_next_line(code, instruction, arg1, arg2, arg3)) {
        instruction_t instruction_binary = assemble_single_instruction(instruction, arg1, arg2, arg3);
        
        // TODO: If `output` is not NULL, store the instruction binary in the output array.
        // Otherwise, just count the number of instructions.
    }

    return 0;
}