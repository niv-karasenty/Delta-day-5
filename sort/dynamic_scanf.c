/*------------------------------------------------------
* Filename: dynamic_scanf.c
* Description: built to scan strings securely, without knowing how many characters we want to read
* Author: Niv Karasenty
-------------------------------------------------------*/
#include <stdio.h>
#include <stdlib.h>
#include "dynamic_scanf.h"

#define MIN_CHAR_VALUE (0)
#define MAX_CHAR_VALUE (255)
#define MAX_INT_VALUE (2147483647)

/*------------------------------------------------------
* Function Name - dyn_scanf
*
* Function Purpose - get a string value for user in the safest way possible
*
* Parameters –  NONE
*
* Return Values - returns the pointer to the string we have created
*
* Author - Niv Karasenty
-------------------------------------------------------*/
char *dyn_scanf() {
    // I think that the safest way to read from the input is to do it letter by letter
    char *return_value = calloc(1, sizeof(char));
    int ch;
    char c;
    int count = 0;

    while (1) {
        // Checking if the input is too long
        if (count == MAX_INT_VALUE) {
            printf("Too many characters\n");
            break;
        }

        // Get input using getchar,
        // notice that getchar returns an int value so we will make the necessary checks before casting it into char
        ch = getchar();
        if (ch == EOF) {
            printf("\nReading complete, thank you\n");
            break;
        }
        // Checking if the values are within limits
        else if (ch < MIN_CHAR_VALUE || ch > MAX_CHAR_VALUE) {
            printf("Invalid character %c\n", ch);
            // now continue for another loop without reading the character
        }
        else {
            // Casting
            c = (char) ch;
            // note we add the end of string sign no matter what so we will exit the loop before adding it
            if (c == '\0') {
                break;
            }

            char *help_ptr = return_value;
            // Try allocating new memory for the new string with the char
            // Note that we leave space to end the string with '\0'
            help_ptr = (char *)realloc(return_value, (count + 1)*sizeof(char));
            if (help_ptr == NULL) {
                printf("Error allocating memory\n");
                free(return_value);
                exit(EXIT_FAILURE);
            }
            // If memory allocation was successful
            return_value = help_ptr;
            return_value[count] = c;
            count++;

            // Checking for end of type values
            if (c == '\n') {
                break;
            }
        }
    }

    // When exiting the while loop we need to add the \0 sign
    // note we have allocated memory for one more character
    return_value[count] = '\0';
    return return_value;
}

int main() {
    printf("Dynamic Scanf\n");
    char *return_value = dyn_scanf();
    printf("\n%s\n", return_value);

    // Don't forget to free the memory we allocated
    free(return_value);

    exit(EXIT_SUCCESS);
}