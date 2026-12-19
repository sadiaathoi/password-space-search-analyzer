#ifndef MEMBER1_H
#define MEMBER1_H

#include <stddef.h>

#ifndef MAX_LENGTH
#define MAX_LENGTH 100
#endif

void clearInputBuffer(void);
int  readValidPassword(char password[], size_t bufSize);
int  detectCharacterSet(const char password[]);

#endif
