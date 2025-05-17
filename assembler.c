#include "assembler.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdbool.h>
uint32_t parse_register(char * r){
    if(r[0]!='x' || r[1]=='\0' ||(r[1]=='0' && r[2]!='\0')){
        exit(1);
    }
    char* endpt;
    long value=strtol(r+1,&endpt,10);
    if(*endpt!='\0' ||value<0 || value >31){
        exit(1);
    }
    return (uint32_t)value;
}
uint32_t parse_immediate(const char* imm,bool isUinstruction) {
    char* endptr;
    int base = 10;
    if (strncmp(imm, "0x", 2) == 0) {
        base = 16;
        imm += 2;
    } else if (strncmp(imm, "0b", 2) == 0) {
        base = 2;
        imm += 2;
    }
    long value = strtol(imm, &endptr, base);
    if (*endptr != '\0' || value < 0 ) {
        exit(1);
    }
    if(isUinstruction){
        if(value>0xFFFFF){
            exit(1);
        }
    }else{
        if(value >0xFFF){
            exit(1);
        }
    }
    return (uint32_t)value;
}
char* remove_comments(const char* input) {
    // TODO: Copy the input code into a new buffer.
    // Then, remove comments by replacing '#' and all characters after it with spaces (' ').
    size_t inputSize=strlen(input);
    char* buf=malloc(inputSize+1);
    int incomment=0;
    if(buf==NULL){
        exit(1);
    }
    for( size_t i=0 ; i<inputSize;i++){
        if(input[i]=='#'){
            incomment=1;
        }else if(input[i]=='\n'){
            incomment=0;
        }
        if(incomment){
            buf[i]=' ';
        }else{
            buf[i]=input[i];
        }
    }
    buf[inputSize]='\0';
    
    return buf;
}


    // TODO: Split the first line of the given `code` string into the components of an ASM instruction: instruction, arg1, arg2, and arg3.
    // Copy the instruction and arguments into the provided buffers.
    // If an argument is not present, set it to an empty string ("\0").
    // Finally, return the pointer to the start of the next line in the code or NULL if there are no more lines.
    char* split_next_line(const char* code, char* instruction, char* arg1, char* arg2, char* arg3) {
        char* arr[] = {instruction, arg1, arg2, arg3};
        static char buffer[256];
        strncpy(buffer, code, sizeof(buffer));
        buffer[sizeof(buffer) - 1] = '\0'; 
    
       
        char* newline = strchr(buffer, '\n');
        if (newline != NULL) {
            *newline = '\0';
        }
        int j=0;
        for(j=0;buffer[j]==' ' && buffer[j]!='\0';j++){
        }
        if(buffer[j]=='\0'){
            instruction[0]='\0';
            arg1[0]='\0';
            arg2[0]='\0';
            arg3[0]='\0';
        }else{
            // Tokenize the line
            char* token = strtok(buffer, " ,\t");
            int i = 0;
    
            while (token != NULL && i < 4) {
                strcpy(arr[i], token); 
                i++;
                token = strtok(NULL, " ,\t");
            }
            if(token!=NULL){
                exit(1);
            }
            
            while (i < 4) {
                arr[i][0] = '\0';
                i++;
            }
        }
        
    
        if (newline != NULL && *(newline + 1) != '\0') {
            return (char*)(code + (newline - buffer) + 1);
        } else {
            return NULL;
        }
    }



instruction_t assemble_single_instruction(char* instruction, char* arg1, char* arg2, char* arg3) {
    // TODO: Translate a single instruction into its binary representation.
    // Parse the required registers and immediates and return 0 if parsing fails.
    
    if(strcmp(instruction,"li")==0){
        if(*arg1=='\0'||*arg2=='\0'){
            exit(1);
        }
        uint32_t reg=parse_register(arg1);
        uint32_t imm=parse_immediate(arg2,true);
        return 0b0100010|(reg <<7)|(imm<<12);
    }else if(strcmp(instruction,"beq")==0 || strcmp(instruction,"bne")==0 || strcmp(instruction,"blt")==0 || strcmp(instruction,"bgt")==0){
        if(*arg1=='\0'||*arg2=='\0'||*arg3=='\0'){
            exit(1);
        }
        uint32_t reg1=parse_register(arg1);
        uint32_t reg2=parse_register(arg2);
        uint32_t imm=parse_immediate(arg3,false);
        uint32_t lower4bits=imm & 0b11111; 
        uint32_t upperBits=(imm >> 5) & 0b1111111;
        uint32_t func;
        if(strcmp(instruction,"beq")==0){
            func=1;
        }else if(strcmp(instruction,"bne")==0){
            func=2;
        }else if(strcmp(instruction,"blt")==0){
            func=3;
        }else{
            func=4;
        }
        return 0b1100011 | ((lower4bits)<<7)|(func<<12)|(reg1<<15)|(reg2<<20)|(upperBits<<25);
    }else{
        if(strcmp(instruction,"add")==0||strcmp(instruction,"sub")==0||strcmp(instruction,"or")==0||strcmp(instruction,"and")==0){
            if(*arg1=='\0'||*arg2=='\0'||*arg3=='\0'){
                exit(1);
            }
            uint32_t reg1=parse_register(arg1);
            uint32_t reg2=parse_register(arg2);
            uint32_t reg3=parse_register(arg3);
            uint32_t funct;
            if(strcmp(instruction,"add")==0){
                funct=4;
            }else if(strcmp(instruction,"sub")==0){
                funct=5;
            }else if(strcmp(instruction,"or")==0){
                funct=2;
            }else{
                funct=1;
            }
            return 0b0110011|(reg1<<7)|(funct<<12)|(reg2<<15)|(reg3<<20);
        }else if(strcmp(instruction,"ld")==0|| strcmp(instruction,"not")==0||strcmp(instruction,"inc")==0){
            if(*arg1=='\0'||*arg2=='\0'){
                exit(1);
            }
            uint32_t rd=parse_register(arg1);
            uint32_t rs1=parse_register(arg2);
            
            uint32_t funct=0;
            uint32_t opcode;
            if(strcmp(instruction,"inc")==0){
                funct=6;
            }
            if(strcmp(instruction,"ld")==0){
                opcode=0b0100011;
            }else{
                opcode=0b0110011;
            }
            return opcode |(rd<<7)|(funct<<12)|(rs1<<15);
        }else if(strcmp(instruction,"j")==0){
            if(*arg1=='\0'){
                exit(1);
            }
            uint32_t rd=parse_register(arg1);
            return 0b1100011|(rd<<7);
        }else if(strcmp(instruction,"sd")==0){
            if(*arg1=='\0'||*arg2=='\0'){
                exit(1);
            }
            uint32_t rs1=parse_register(arg1);
            uint32_t rs2=parse_register(arg2);
            return 0b0100011 | (1U<<12) |(rs2<<15) |(rs1<<20);
        }else{
            fprintf(stderr, "Unknown instruction: %s\n", instruction);
            exit(1);
        }
        
    }

    
}

size_t assemble(const char* input, instruction_t* output) {
    // TODO: Add error handling, memory allocation, and deallocation and security checks to the code.
    // Make sure to handle whitespaces (' ' and '\t') and newlines correctly.
    // Alternatively, you can implement the `assemble` function from scratch without implementing the helper functions.

    char* code = remove_comments(input);
    size_t size=0;
    // TODO: Allocate memory for the instruction and arguments.
    char* instruction = malloc(20);
    char* arg1 = malloc(20);
    char* arg2 = malloc(20);
    char* arg3 = malloc(20);
    if(instruction==NULL || arg1 == NULL || arg2 == NULL || arg3 == NULL){
        exit(1);
    }
    do{
        
        code = split_next_line(code, instruction, arg1, arg2, arg3);
        if(*instruction=='\0'){
            continue;
        }
        instruction_t instruction_binary = assemble_single_instruction(instruction, arg1, arg2, arg3);

        // TODO: If `output` is not NULL, store the instruction binary in the output array.
        if(output!=NULL){
            output[size]=instruction_binary;
        }
        // Otherwise, just count the number of instructions.
        size++;
    }while(code!=NULL);
    
    
    free(instruction);
    free(arg1);
    free(arg2);
    free(arg3);

    return size;
}