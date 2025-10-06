#include <stdio.h>
#include <stdlib.h>

#define MAX_TEXT 10000

int main() {
    char filename[100], text[MAX_TEXT];
    FILE *fp;
    int choice;

    printf("Simple Text Editor\n");
    printf("1. Create new file\n2. Open existing file\nEnter choice: ");
    scanf("%d", &choice);
    getchar(); // clear newline

    printf("Enter filename: ");
    fgets(filename, sizeof(filename), stdin);
    filename[strcspn(filename, "\n")] = '\0';  // remove newline

    if (choice == 2) {
        fp = fopen(filename, "r");
        if (!fp) {
            printf("File not found!\n");
            return 1;
        }
        fread(text, 1, sizeof(text), fp);
        fclose(fp);
        printf("\n--- File Content ---\n%s\n", text);
    }

    printf("\nEnter new text (end with ~ on new line):\n");
    int i = 0;
    char c;
    while ((c = getchar()) != '~' && i < MAX_TEXT - 1)
        text[i++] = c;
    text[i] = '\0';

    fp = fopen(filename, "w");
    fprintf(fp, "%s", text);
    fclose(fp);

    printf("File saved successfully!\n");
    return 0;
}
