/* ============================================================
 * Mini Project: Implementation and Analysis of Rabin-Karp
 * Algorithm   : Rabin-Karp String Matching
 * Author      : Khushi Das  |  USN: [R24EQ051]
 * Date        : [23-05-2026]
 * Description : Matches a pattern within a given text using rolling hash
 * ============================================================ */

/* --- Include necessary header files --- */
#include <stdio.h>
#include <string.h>

/* --- Constants and Macro Definitions --- */
#define d 256   /* Number of characters in the input alphabet */

/* ============================================================
 * Module / Function 1: search
 * Purpose : Finds all occurrences of a pattern in a text
 * Input   : char pat[] (pattern), char txt[] (text), int q (prime number)
 * Output  : void (Prints the matching indices directly)
 * ============================================================ */
void search(char pat[], char txt[], int q) {
    int M = strlen(pat);
    int N = strlen(txt);
    int i, j;
    int p = 0; // hash value for pattern
    int t = 0; // hash value for txt
    int h = 1; // multiplier for the most significant digit

    /* Step 1: The value of h would be "pow(d, M-1)%q" */
    for (i = 0; i < M - 1; i++) {
        h = (h * d) % q;
    }

    /* Step 2: Calculate the hash value of pattern and first window of text */
    for (i = 0; i < M; i++) {
        p = (d * p + pat[i]) % q;
        t = (d * t + txt[i]) % q;
    }

    /* Step 3: Slide the pattern over text one by one */
    for (i = 0; i <= N - M; i++) {
        
        /* Check the hash values of current window of text and pattern. */
        if (p == t) {
            /* Check for characters one by one if hashes match (handle collisions) */
            for (j = 0; j < M; j++) {
                if (txt[i + j] != pat[j])
                    break;
            }

            /* If p == t and pat[0...M-1] = txt[i, i+1, ...i+M-1] */
            if (j == M) {
                printf("Pattern found at index %d \n", i);
            }
        }

        /* Step 4: Calculate hash value for next window of text */
        if (i < N - M) {
            t = (d * (t - txt[i] * h) + txt[i + M]) % q;

            /* We might get negative value of t, converting it to positive */
            if (t < 0) {
                t = (t + q);
            }
        }
    }
}

int main() {
    char txt[] = "AABAACAADAABAABA";
    char pat[] = "AABA";
    /* A prime number used to avoid integer overflow and distribute hashes */
    int q = 101; 
    
    printf("Text: %s\n", txt);
    printf("Pattern: %s\n", pat);
    search(pat, txt, q);
    
    return 0;
}