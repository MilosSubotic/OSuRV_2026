#pragma once

/*
 * International Morse code table. Ready to use, nothing to do here.
 * A code is a string of '.' and '-', for example "...---..." would be SOS
 * if it were sent without the gaps between letters.
 */

/* Returns the code for a letter or digit (case does not matter),
 * or NULL if the character has no code. */
const char *morse_encode(char c);

/* Returns the character for a code such as ".-", or '?' if it is unknown. */
char morse_decode(const char *code);
