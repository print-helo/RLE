#include <stdio.h>
#include <string.h>
#include <stdlib.h>

void delete(char string[], int pos)
{
    int len = strlen(string);
    for (int i = pos; i < len; i++)
    {
        string[i] = string[i + 1];
    }
}

int main()
{

    FILE *ptr2 = NULL;
    ptr2 = fopen("outputfile.txt", "a+");

    FILE *ptr1 = NULL;
    ptr1 = fopen("inputfile.txt", "r");
    if (ptr1 == NULL)
    {
        perror("error opening file");
        return 1;
    }

    fseek(ptr1, 0, SEEK_END);
    long file_size = ftell(ptr1);
    if (file_size < 0)
    {
        perror("ftell error");
        fclose(ptr1);
        return 1;
    }

    char *input_var = (char *)malloc(file_size + 1);
    if (input_var == NULL)
    {
        perror("memory allocation failed");
        fclose(ptr1);
        return 1;
    }

    fseek(ptr1, 0, SEEK_SET);

    fread(input_var, 1, file_size, ptr1);
    fclose(ptr1);

    input_var[file_size] = '\0';

    char *output_var = (char *)malloc(file_size + 1);
    if (output_var == NULL)
    {
        perror("final output failed");
        return 1;
    }
    output_var[0] = '\0';

    int len = strlen(input_var);

    for (int i = 0; i < len; i++)
    {
        char temp[2]; // stores the initial value, this will be used as a
                      // reference to check to the next element whether that
                      // is equal to temp or not.
        int count = 1;

        temp[0] = input_var[i];
        temp[1] = '\0';
        if (input_var[i] == input_var[i + 1] && input_var[i] != '\0')
        {

            char tempos[30]; // this will be used to temporaarily store the elements.

            for (int j = i; j < len; j++)
            {
                if (i == j)
                {
                    continue;
                }

                else if (input_var[i] == input_var[j])
                {
                    while (input_var[i] == input_var[j])
                    {

                        delete(input_var, j);
                        count += 1;

                        sprintf(tempos, "%d", count);
                        strcat(tempos, temp);
                    }
                    if (input_var[i] != input_var[j])
                    {
                        break;
                    }
                }
                else if (input_var[i] != input_var[j])
                {

                    break;
                }
            }
            strcat(output_var, tempos);
        }
        else
        {
            strcat(output_var, temp);
        }
    }

    fprintf(ptr2, "%s", output_var);
    fclose(ptr2);
}