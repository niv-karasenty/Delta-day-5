/*------------------------------------------------------
* Filename: sort.c
* Description:
* Author: Niv Karasenty
-------------------------------------------------------*/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MIN_CHAR_VALUE (0)
#define MAX_CHAR_VALUE (255)
#define MAX_INT_VALUE (2147483647)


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
            if (c == '\0' || c == '\n') {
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
        }
    }

    // When exiting the while loop we need to add the \0 sign
    // note we have allocated memory for one more character
    return_value[count] = '\0';
    return return_value;
}

/*------------------------------------------------------
* Function Name - swap
*
* Function Purpose - swapping between two pointers
*
* Parameters –  char *str - pointer to the current item in the string value
*
* Return Values - returns the pointer to the next string in line
*
* Author - Niv Karasenty
-------------------------------------------------------*/
void swap(char *ptr_1, char *ptr_2) {
    char *temp = ptr_1;
    if (ptr_1 != NULL && ptr_2 != NULL) {
        ptr_1 = ptr_2;
        ptr_2 = temp;
    }
}

/*------------------------------------------------------
* Function Name - bubble_sort
*
* Function Purpose - sorting the array ptr with length count
*
* Parameters –  int *ptr - pointer to array of numbers which we want to sort
*               int count - number of items in the array
*
* Return Values - returns the pointer to the string we have created
*
* Author - Niv Karasenty
-------------------------------------------------------*/
void bubble_sort(void *arr, int size, int (*cmpr)(void *a, void *b)) {
    int temp;
    if (arr != NULL && size > 0) {
        char **char_array = (char **)arr;
        for (int i = 0; i < size; i++) {
            for (int j = 0; j < size - i - 1; j++) {
                if (cmpr(char_array[j],char_array[i]) > 0) {
                    swap(char_array[i], char_array[j]);
                }
            }
        }
    }
}

/*------------------------------------------------------
* Function Name - compare_by_alphabet
*
* Function Purpose - comparing 2 strings by alphabetical order
*
* Parameters –  void *str_void_1 - first string to compare
*               void *str_void_2 - second string to compare
*
* Return Values - 1 if the first string is bigger alphabetically, -1 if the second is bigger, and 0 if they are equal
*
* Author - Niv Karasenty
-------------------------------------------------------*/
int compare_by_alphabet(void *str_void_1, void *str_void_2) {
    // Note that for scanning inputs we use dynamic_scanf, which gives us a few assumptions -
    // We know that the string is no longer than the INT_MAX value
    // We know that the string ends with \0 no matter what
    // A 0 value is equal, 1 value is the first one is bigger and -1 is the second one is bigger
    if (str_void_1 == NULL || str_void_2 == NULL) {
        printf("problem comparing the strings");
        exit(EXIT_FAILURE);
    }
    char *str_1 = (char *)str_void_1;
    char *str_2 = (char *)str_void_2;
    return strncmp(str_1, str_2, MAX_INT_VALUE);
}

/*------------------------------------------------------
* Function Name - compare_by_length
*
* Function Purpose - comparing 2 strings by their length
*
* Parameters –  void *str_void_1 - first string to compare
*               void *str_void_2 - second string to compare
*
* Return Values - 1 if the first string is longer, -1 if the second is longer, and 0 if they are equal
*
* Author - Niv Karasenty
-------------------------------------------------------*/
int compare_by_length(void *str_void_1, void *str_void_2) {
    if (str_void_1 == NULL || str_void_2 == NULL) {
        printf("wrong type enterd\n");
        exit(EXIT_FAILURE);
    }
    // Converting the pointers to the correct type
    char *str_1 = (char *)str_void_1;
    char *str_2 = (char *)str_void_2;
    int length1 = strnlen(str_1, MAX_INT_VALUE);
    int length2 = strnlen(str_2, MAX_INT_VALUE);
    if (length1 > length2) {
        return 1;
    }
    else if (length1 < length2) {
        return -1;
    }
    else if (length1 == length2) {
        return 0;
    }
    printf("problem comparing the strings");
    exit(EXIT_FAILURE);
}

int main() {
    int count = 0;
    char *array[5] = {"ee", "bbb", "cccc", "d", "aaaaa"};
    /*for (int i = 0; i < 5; i++) {
        printf("Enter string %d: ", i + 1);
        array[i] = dyn_scanf();
    }*/

    // first sorting by alphabetical order
    printf("\nComparing by length: \n");
    bubble_sort(array, 5, compare_by_alphabet);

    count = 0;
    for (int i = 0; i < 5; i++) {
        while (*(array[i] + count) != '\0') {
            printf("%c", *(array[i] + count));
            count++;
        }
        printf(",");
        count = 0;
    }

    // Now comparing by length
    printf("\nComparing by length: \n");
    bubble_sort(array, 5, compare_by_alphabet);

    count = 0;
    for (int i = 0; i < 5; i++) {
        while (*(array[i] + count) != '\0') {
            printf("%c", *(array[i] + count));
            count++;
        }
        printf(",");
        count = 0;
    }

    // Don't forget to free the dynamic allocated memory
    for (int i = 0; i < 5; i++) {
        free(array[i]);
    }
    exit(EXIT_SUCCESS);
}