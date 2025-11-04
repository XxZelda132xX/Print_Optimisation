/* Mock Exam 1 */

/* Q1 macros */

/* check mod of number is not 0 for odd */
#define IS_ODD(a) ((a)%2 != 0)
/* check year is divisible by 4 */
#define IS_LEAP_YEAR(y) ((y)%4 == 0)
/* check char is between ascii decimal 65(A) and 90 (Z)*/
#define IS_UPPERCASE(c) ((c)>64 && (c)<91)

/* Q2 makefiles (think i messed this up)*/

CC = gcc
CFLAGS = -Wall -ansi -pedantic
HDRS = calc.h util.h macros.h #forgot how to include these
SRCS = main.c calc.c util.c
OBJ = (SRCS: .c = .o)
EXEC = myProgram

#compile rule (make obj files)
%.o : %.c
    $(CC) $(CFLAGS) -c $< -o $@ 

#make executable
$(EXEC) : $(OBJ)
    $(CC) $(CFLAGS) $(OBJ) -o $(EXEC)

# run executable
run: $(EXEC)
    ./$(EXEC)

clean:
    rm -f $(OBJS) $(EXEC)

/* Q3 Pointer Diagrams */

int x = 100;
int y = 200;
int* a = &x;
int* b = a;

*a = *b + y;

/* explanation */
/* a is a pointer, holds the address of x
therefore *a = x = 100
b is a pointer, holds the value of a which is the address of x
therefore, *b = x = 100
the equation *a = *b + y breaks down to:
x = x + y
x = 100 + 200
x = 300
*/

int x[2] = {100, 200};
int y[2] = {500, 600};
int* a[2] = {x, y};
int* b = a[1];

a[1][0] = 0;
a[0][0] = b[0];

/* explanation (think i messed this one up)*/
/* a is an array of integer pointers
b is a regular int pointer, with the value of a's second element

a[0] holds the address of x[0] (array decays to pointer)
similarly, a[1] holds address of y[0]

a[1][0] asks for address of y[0] and sets to 0
a[0][0] asks for address of x[0] and sets to b which is y[0] = 500*/


/* Q4 File IO and Struct */

/* example txt
3
123456: Michael Jordan
654321: Adam Smith
135791: John Wick*/

#ifndef STRUCT_H
#define STRUCT_H

typedef struct {
    int staffID[6];
    char name[40];
} Employee;

#endif

#include <stdio.h>

#define FILEPATH "employee.txt"

int main(void) {
    FILE* f;
    char line[100];
    char id[6];
    char name_buffer[40];
    int i = 0, l = 0;
    int numEmp, colonFlag = 0;
    Employee* array;

    f = fopen(FILEPATH, 'r');
    if (!f) {
        perror("file open error");
        fclose(f);
        return 1;
    }

    fgets(line, sizeof(line), f);
    numEmp = line[0];

    array = malloc(sizeof(Employee) * numEmp);
    if (!array) {
        perror("Malloc of employee array failed");
        fclose(f);
        return 1;
    }

    while (line != EOF) {
        if (line[i] == '/n') {
            /* get new line, reset char counter, add line counter */
            fgets(line, sizeof(line), f);
            i = 0;
            l += 1;
            /* make emplyee and add to array */
            Employee emp;
            emp.staffID = (int)id; /* cast to integer */
            emp.name = name_buffer; /* add name */
            array[l] = emp; /* add to array */

        }
        if (line[i] == ':') {
            /* hit colon seperator, change buffer */
            colonFlag = 1;
            i += 1; /* to skip the space */
        }
        if (!colonFlag) {
            /* add to id buffer */
            id[i] = line[i];
        }
        else {
            /* add to name buffer */
            name_buffer[i-8] = line[i];
        }
    }

    for (i=0; i<numEmp; i++) {
        printf("Name: %c Reversed Number: ", array[i].name);
        for (l=5; l=0; l--) {
            printf("%d", array[i].staffID[l])
        }
    }






}
