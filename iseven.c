// Even Number Checker
////////////////////////////////////
// self-explantory program program based on that one YandereDev twitter post

#include <stdio.h>
#include <stdbool.h>

#define DRAW_LINE printf("######################################\n");

// Defines text colors
#define RED     "\033[31m"
#define GREEN   "\033[32m"
#define YELLOW  "\033[33m"
#define BLUE    "\033[34m"
#define RESET   "\033[0m"

bool isEven(int number) {
    if (number % 2 == 0) {
        return true;
    }
    return false;
}

int main(){
    int num;
    char idk[32];

    start:
    system("cls");
    printf("Is Your Number Even?\n");
    DRAW_LINE;
    printf("Enter a number: ");
    scanf("%d", &num);
    if (isEven(num)) {
        DRAW_LINE;
        printf("True");
    }
    else {
        DRAW_LINE;
        printf("False");
    }
    printf("\nCheck another number? [y/n]: ");
    scanf("%s", idk);
    if (strcmp(idk, "y") == 0) {
        goto start;
    }
    else {
        system("cls");
        printf(RED "B");
        printf(GREEN "y");
        printf(BLUE "e");
        printf(YELLOW "! ");
        printf(RED " B");
        printf(GREEN "y");
        printf(BLUE "e");
        printf(YELLOW "!" RESET);
    }
    return 0;    
}
