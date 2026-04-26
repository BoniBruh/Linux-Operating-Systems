#include "reverse.h"
#include <string.h>

void inplace_reverse(char *str) {
    if (str == NULL)
        return;

    int length = strlen(str);
    if (length <= 1)
        return;

    int i, j;
    for (i = 0, j = length - 1; i < j; ++i, --j) {
        char temp = str[i];
        str[i] = str[j];
        str[j] = temp;
    }
}
