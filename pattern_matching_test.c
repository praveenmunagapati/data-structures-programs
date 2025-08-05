#include <stdio.h>
#include <string.h>
#define TEST_TEXT "ABABDABACDABABCABAB"
#define TEST_PATTERN "ABABCABAB"
#include "pattern_matching.c"

int main() {
    printf("Test: KMP and Boyer-Moore on sample text and pattern\n");
    printf("Text: %s\n", TEST_TEXT);
    printf("Pattern: %s\n", TEST_PATTERN);
    KMPSearch(TEST_PATTERN, TEST_TEXT);
    BoyerMooreSearch(TEST_PATTERN, TEST_TEXT);
    return 0;
} 