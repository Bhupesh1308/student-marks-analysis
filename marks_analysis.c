/* Student Marks Analysis System
 * Concepts used: 1D arrays, loops, decision making
 */
#include <stdio.h>
#include <stdlib.h>

#define MAX 100
#define PASS_MARK 50

/* Reads a whole number between min and max, asking again if invalid */
int readNumber(int min, int max)
{
    int value, result, ch;

    while (1) {
        result = scanf("%d", &value);
        if (result == EOF)
            exit(1);

        /* throw away the rest of the line */
        while ((ch = getchar()) != '\n' && ch != EOF)
            ;

        if (result == 1 && value >= min && value <= max)
            return value;

        printf("Invalid input! Enter a number from %d to %d: ", min, max);
    }
}

int main(void)
{
    int marks[MAX];
    int n, i, choice, roll;
    int total = 0, highest, lowest, passed = 0, above = 0;
    float average;
    const char *grade;

    printf("===== STUDENT MARKS ANALYSIS SYSTEM =====\n");
    printf("Enter number of students (1-%d): ", MAX);
    n = readNumber(1, MAX);

    /* Input marks into the array */
    for (i = 0; i < n; i++) {
        printf("Enter marks of student %d (0-100): ", i + 1);
        marks[i] = readNumber(0, 100);
    }

    /* Find total, highest, lowest and pass count */
    highest = lowest = marks[0];
    for (i = 0; i < n; i++) {
        total += marks[i];
        if (marks[i] > highest)
            highest = marks[i];
        if (marks[i] < lowest)
            lowest = marks[i];
        if (marks[i] >= PASS_MARK)
            passed++;
    }
    average = (float)total / n;

    /* Count students above the class average */
    for (i = 0; i < n; i++) {
        if (marks[i] > average)
            above++;
    }

    do {
        printf("\n----------- MENU -----------\n");
        printf("1. Display marks and grades\n");
        printf("2. Class statistics\n");
        printf("3. Pass / Fail analysis\n");
        printf("4. Search by roll number\n");
        printf("5. Exit\n");
        printf("Enter your choice: ");
        choice = readNumber(1, 5);

        switch (choice) {
        case 1:
            printf("\nRoll No   Marks   Grade   Result\n");
            for (i = 0; i < n; i++) {
                if (marks[i] >= 91)      grade = "O";
                else if (marks[i] >= 81) grade = "A+";
                else if (marks[i] >= 71) grade = "A";
                else if (marks[i] >= 61) grade = "B+";
                else if (marks[i] >= 50) grade = "B";
                else                     grade = "U";

                printf("%-10d%-8d%-8s%s\n", i + 1, marks[i], grade,
                       marks[i] >= PASS_MARK ? "PASS" : "FAIL");
            }
            break;

        case 2:
            printf("\nTotal marks            : %d\n", total);
            printf("Class average          : %.2f\n", average);
            printf("Highest mark           : %d (Roll No:", highest);
            for (i = 0; i < n; i++)
                if (marks[i] == highest)
                    printf(" %d", i + 1);
            printf(")\n");
            printf("Lowest mark            : %d (Roll No:", lowest);
            for (i = 0; i < n; i++)
                if (marks[i] == lowest)
                    printf(" %d", i + 1);
            printf(")\n");
            printf("Students above average : %d\n", above);
            break;

        case 3:
            printf("\nPassed          : %d\n", passed);
            printf("Failed          : %d\n", n - passed);
            printf("Pass percentage : %.2f%%\n", passed * 100.0 / n);
            break;

        case 4:
            printf("Enter roll number (1-%d): ", n);
            roll = readNumber(1, n);
            printf("Roll No %d scored %d - %s\n", roll, marks[roll - 1],
                   marks[roll - 1] >= PASS_MARK ? "PASS" : "FAIL");
            break;

        case 5:
            printf("Thank you!\n");
            break;
        }
    } while (choice != 5);

    return 0;
}
