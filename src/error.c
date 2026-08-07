#include "error.h"

void fatal_error(error_code err_code)
{
    (void)err_code;

    while (1) {}
}
