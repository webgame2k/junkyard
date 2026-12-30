// n0 code
//////////////////////////

#include <stdio.h>
#include <string.h>

int main() {
    // 1. Open the file in read mode ("r")
    FILE *file = fopen("data.n0", "r");
    if (file == NULL) {
        printf("Error: Could not open file.\n");
        return 1;
    }

    char line[256];
    char lowercaseAbcs[1] = {"a", "b", "c", "d", "e", "f", "g", "h", "i", "j", "k", "l", "m", "n", "o", "p", "q", "r", "s", "t", "u", "v", "w", "x", "y", "z"};
    char uppercaseAbcs[1] = {"A", "B", "C", "D", "E", "F", "G", "H", "I", "J", "K", "L", "M", "N", "O", "P", "Q", "R", "S", "T", "U", "V", "W", "X", "Y", "Z"};
    char nums[1] = {"1", "2", "3", "4", "5", "6", "7", "8", "9", "0"};

    // 2. Read the file line by line until the end
    while (fgets(line, sizeof(line), file) != NULL) {
        
        // stuff to read
        if (strstr(line, "n0") != NULL) {
            printf("n0 read\n");
        } 
        else if (strstr(line, "zx") != NULL) {
            printf("zx read\n");
        }

        /*
        if (line[0] == 'n') {
            switch (line[1]) {
            case '0':   
                // Handle "n0"
                break;
            case '1':
                // Handle "n1"
                break;
            default:
                break;
            }
        }
        */
    }

    // 4. Always close the file
    fclose(file);
    return 0;
}
