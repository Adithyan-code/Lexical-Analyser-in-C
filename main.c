#include <stdio.h>
#include "lexical.h"

int main(int argc, char *argv[])
{

    if (command_validation(argc, argv) == FAILURE)
    {
        fprintf(stderr, "Usage: %s <input-file>\n", argv[0]);
        return FAILURE;
    }

    FILE *input_fptr = fopen(argv[1], "r");
    if( input_fptr == NULL)
    {
        perror("Could not open the file");
        return FAILURE;
    }

    printf("Input valid\n");
    printf("Analysis started.\n");

    int result = lexical_analysis(input_fptr);
    fclose(input_fptr);

    if ( result == FAILURE)
    {
        fprintf(stderr, "Analysis failed.\n");
        return FAILURE;
    }

    printf("Analysis completed successfully.\n");
    return SUCCESS;
}
