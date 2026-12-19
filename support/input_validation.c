#include "input_validation.h"

int is_valid_length(int length, int minimum, int maximum)
{
    if (minimum < 1 || maximum < minimum)
    {
        return 0;
    }

    if (length >= minimum && length <= maximum)
    {
        return 1;
    }

    return 0;
}

int is_valid_yes_no(char answer)
{
    if (answer == 'y' || answer == 'Y' ||
        answer == 'n' || answer == 'N')
    {
        return 1;
    }

    return 0;
}
