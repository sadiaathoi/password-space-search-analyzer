#ifndef INPUT_VALIDATION_H
#define INPUT_VALIDATION_H

// Checks whether password length is within the allowed range
int is_valid_length(int length, int minimum, int maximum);

// Checks whether user enters a valid yes/no response
int is_valid_yes_no(char answer);

#endif
