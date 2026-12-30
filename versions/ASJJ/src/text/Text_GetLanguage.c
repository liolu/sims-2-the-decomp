#include "m2c.h"

extern u8 data_0213daec;

/* Returns the text language: 1 English, 2 French, 3 German, 4 Italian, 5 Spanish. */
u8 Text_GetLanguage(void) {
    return data_0213daec;
}
