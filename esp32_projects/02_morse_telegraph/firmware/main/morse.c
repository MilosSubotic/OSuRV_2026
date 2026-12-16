#include "morse.h"

#include <ctype.h>
#include <stddef.h>
#include <string.h>

typedef struct {
    char c;
    const char *code;
} entry_t;

static const entry_t TABLE[] = {
    {'A', ".-"},   {'B', "-..."}, {'C', "-.-."}, {'D', "-.."},  {'E', "."},
    {'F', "..-."}, {'G', "--."},  {'H', "...."}, {'I', ".."},   {'J', ".---"},
    {'K', "-.-"},  {'L', ".-.."}, {'M', "--"},   {'N', "-."},   {'O', "---"},
    {'P', ".--."}, {'Q', "--.-"}, {'R', ".-."},  {'S', "..."},  {'T', "-"},
    {'U', "..-"},  {'V', "...-"}, {'W', ".--"},  {'X', "-..-"}, {'Y', "-.--"},
    {'Z', "--.."},
    {'0', "-----"}, {'1', ".----"}, {'2', "..---"}, {'3', "...--"}, {'4', "....-"},
    {'5', "....."}, {'6', "-...."}, {'7', "--..."}, {'8', "---.."}, {'9', "----."},
};

#define TABLE_LEN (sizeof TABLE / sizeof TABLE[0])

const char *morse_encode(char c)
{
    c = (char)toupper((unsigned char)c);
    for (size_t i = 0; i < TABLE_LEN; i++) {
        if (TABLE[i].c == c) return TABLE[i].code;
    }
    return NULL;
}

char morse_decode(const char *code)
{
    for (size_t i = 0; i < TABLE_LEN; i++) {
        if (strcmp(TABLE[i].code, code) == 0) return TABLE[i].c;
    }
    return '?';
}
