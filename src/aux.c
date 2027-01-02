#include "apacge_aux.h"

char* getShadersFromFile(const char* filePath)
{
    FILE* file = fopen(filePath, "r");
    if(!file){return NULL;}

    fseek(file, 0, SEEK_END);
    
    long int size = ftell(file);

    rewind(file);

    char* buffer = (char*)calloc(size + 1, sizeof(char));

    fread(buffer, (size_t)size, 1, file);

    fclose(file);

    return buffer;
}