#include <stdio.h>
#include<getopt.h>
#include<stdbool.h>
#include<stdlib.h>

#include "assembler.h"
void to_binary(instruction_t instruction,char* buf){
    for(int i=31 ; i>=0;i--){
        if(instruction%2==0){
            buf[i]='0';
            instruction=instruction/2;
        }else{
            buf[i]='1';
            instruction=(instruction-1)/2;
        }
    }
    buf[32]='\n';
    buf[33]='\0';
}
int main(int argc, char** argv) {
    //variables
    char* outputPath="a.out";
    int opt;
    int toReturn;
    FILE* inputFile=NULL;
    char* input=NULL;
    instruction_t* output=NULL;
    FILE* outputFile=NULL;
    //option structure for option variables
    static struct option longOptions[] = {
        {"output", optional_argument, 0, 'o'},
        {"help", no_argument,0, 'h'},
        {NULL, 0, NULL, 0}
    };
    // parsing the option
    //standard value
    
    while((opt=getopt_long(argc,argv,"ho::",longOptions,NULL))!=-1){
        switch(opt){
            case 'o':{
                if(optarg!=NULL){
                    outputPath=optarg;
                }
                break;
            }
            case 'h':{
                printf("pass an argument to o/output , which is the path to the output file ");
                exit(0);
            }
            default: exit(1);
        }
    }
    if (optind >= argc) {
        fprintf(stderr, "Error: No input file provided.\n");
        return 1;
    }
    //file for input
    inputFile=fopen(argv[optind],"r");
    if(inputFile==NULL){
        toReturn=1;
        goto cleanup;
    }
    //input file in a char pointer
    // first computing size of file
    fseek(inputFile, 0, SEEK_END); 
    long inputSize = ftell(inputFile); 
    fseek(inputFile, 0, SEEK_SET);
    input=malloc(inputSize+1);
    if(input==NULL){
        toReturn=1;
        goto cleanup;
    }
    //copy from file to buffer
    size_t read = fread(input, 1, inputSize, inputFile);
    if (read != inputSize) {
        toReturn=1;
        goto cleanup;
    }
    input[read]='\0';
    //compute size of output using null as a parameter for output
    size_t output_size = assemble(input, NULL);
    if (output_size == 0) {
        fprintf(stderr, "Failed to assemble the input.\n");
        toReturn=1;
        goto cleanup;
    }
    
    //allocate buffer for output
    output = malloc(output_size*4);
    if(output==NULL){
        toReturn=1;
        goto cleanup;
    }
    //call assembler again with given input and output buffers
    assemble(input, output);
    

    //writing the content of output buffer into the output file
    outputFile=fopen(outputPath,"w");
    if(outputFile==NULL){
        toReturn=1;
        goto cleanup;
    }
    //store binary respresentation into output file
    char buf[34];
    for(size_t i=0;i<output_size;i++){
        to_binary(output[i],buf);
        if(fputs(buf,outputFile)==EOF){
            toReturn=1;
            goto cleanup;
        };
    }
    
    toReturn=0;
    //closing ressources and return
    cleanup:
    if (inputFile) fclose(inputFile);
    if (outputFile) fclose(outputFile);
    free(input);
    free(output);
    return toReturn;
    }    
