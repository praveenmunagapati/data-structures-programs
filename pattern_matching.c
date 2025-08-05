#include <stdio.h>
#include <string.h>
#define MAX_TEXT 1000
#define MAX_PATTERN 100
#define ALPHABET_SIZE 256

// KMP Preprocessing
void computeLPSArray(char* pat, int M, int* lps) {
    int len = 0;
    lps[0] = 0;
    int i = 1;
    while (i < M) {
        if (pat[i] == pat[len]) {
            len++;
            lps[i] = len;
            i++;
        } else {
            if (len != 0) {
                len = lps[len - 1];
            } else {
                lps[i] = 0;
                i++;
            }
        }
    }
}

// KMP Search
void KMPSearch(char* pat, char* txt) {
    int M = strlen(pat);
    int N = strlen(txt);
    int lps[MAX_PATTERN];
    computeLPSArray(pat, M, lps);
    int i = 0, j = 0;
    printf("KMP Matches at positions: ");
    while (i < N) {
        if (pat[j] == txt[i]) {
            i++;
            j++;
        }
        if (j == M) {
            printf("%d ", i - j);
            j = lps[j - 1];
        } else if (i < N && pat[j] != txt[i]) {
            if (j != 0)
                j = lps[j - 1];
            else
                i++;
        }
    }
    printf("\n");
}

// Boyer-Moore Preprocessing (Bad Character Heuristic)
void badCharHeuristic(char* str, int size, int badchar[ALPHABET_SIZE]) {
    for (int i = 0; i < ALPHABET_SIZE; i++)
        badchar[i] = -1;
    for (int i = 0; i < size; i++)
        badchar[(unsigned char)str[i]] = i;
}

// Boyer-Moore Search
void BoyerMooreSearch(char* pat, char* txt) {
    int m = strlen(pat);
    int n = strlen(txt);
    int badchar[ALPHABET_SIZE];
    badCharHeuristic(pat, m, badchar);
    int s = 0;
    printf("Boyer-Moore Matches at positions: ");
    while (s <= (n - m)) {
        int j = m - 1;
        while (j >= 0 && pat[j] == txt[s + j])
            j--;
        if (j < 0) {
            printf("%d ", s);
            s += (s + m < n) ? m - badchar[(unsigned char)txt[s + m]] : 1;
        } else {
            int shift = j - badchar[(unsigned char)txt[s + j]];
            s += (shift > 1) ? shift : 1;
        }
    }
    printf("\n");
}

int main() {
    char txt[MAX_TEXT], pat[MAX_PATTERN];
    int choice;
    printf("=== Pattern Matching Algorithms ===\n");
    printf("Enter the text: ");
    fgets(txt, MAX_TEXT, stdin);
    txt[strcspn(txt, "\n")] = 0;
    printf("Enter the pattern: ");
    fgets(pat, MAX_PATTERN, stdin);
    pat[strcspn(pat, "\n")] = 0;
    do {
        printf("\n1. Knuth-Morris-Pratt (KMP)\n");
        printf("2. Boyer-Moore\n");
        printf("3. Both\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        getchar(); // consume newline
        switch (choice) {
            case 1:
                KMPSearch(pat, txt);
                break;
            case 2:
                BoyerMooreSearch(pat, txt);
                break;
            case 3:
                KMPSearch(pat, txt);
                BoyerMooreSearch(pat, txt);
                break;
            case 4:
                printf("Exiting...\n");
                break;
            default:
                printf("Invalid choice! Please try again.\n");
        }
    } while (choice != 4);
    return 0;
} 