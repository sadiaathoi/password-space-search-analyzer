#include "member1.h"
#include <ctype.h>
#include <stdio.h>
#include <string.h>

void clearInputBuffer(void) {
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF) {
    }
}

int readValidPassword(char password[], size_t bufSize) {
    while (1) {
        printf("\nEnter a password to analyze: ");

        if (fgets(password, (int)bufSize, stdin) == NULL)
            return 0;

        size_t length = strlen(password);

        if (length > 0 && password[length - 1] == '\n') {
            password[--length] = '\0';
            if (length > 0 && password[length - 1] == '\r')
                password[--length] = '\0';
        } else if (!feof(stdin)) {
            clearInputBuffer();
            printf("Password is too long. Maximum length is %d.\n", MAX_LENGTH);
            continue;
        }

        if (length > MAX_LENGTH) {
            printf("Password is too long. Maximum length is %d.\n", MAX_LENGTH);
            continue;
        }

        if (length == 0) {
            printf("Password cannot be empty!\n");
            continue;
        }

        return 1;
    }
}

int detectCharacterSet(const char password[]) {
    int lowercase = 0, uppercase = 0;
    int digits = 0, special = 0, spaces = 0;

    for (int i = 0; password[i] != '\0'; i++) {
        unsigned char ch = (unsigned char)password[i];

        if (ch < 32 || ch > 126)
            return -1;

        if (islower(ch))
            lowercase = 1;
        else if (isupper(ch))
            uppercase = 1;
        else if (isdigit(ch))
            digits = 1;
        else if (ch == ' ')
            spaces = 1;
        else if (ispunct(ch))
            special = 1;
    }

    printf("\n--- CHARACTER ANALYSIS ---\n");
    printf("Lowercase letters:  %s\n", lowercase ? "Yes" : "No");
    printf("Uppercase letters:  %s\n", uppercase ? "Yes" : "No");
    printf("Numbers:            %s\n", digits ? "Yes" : "No");
    printf("Special characters: %s\n", special ? "Yes" : "No");
    printf("Spaces:             %s\n", spaces ? "Yes" : "No");

    int size = 0;
    if (lowercase) size += 26;
    if (uppercase) size += 26;
    if (digits)    size += 10;
    if (special)   size += 32;
    if (spaces)    size += 1;

    return size;
}