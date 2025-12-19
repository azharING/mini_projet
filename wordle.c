#include "wordle.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <ctype.h>

// Push a new attempt to stack
StackNode* stack_push(StackNode *stack, const char *word, LetterFeedback fb[WORD_LENGTH]) {
    StackNode *node = malloc(sizeof(StackNode));
    strcpy(node->word, word);
    memcpy(node->feedback, fb, sizeof(LetterFeedback) * WORD_LENGTH);
    node->next = stack;
    return node;
}

// Pop (delete) the last attempt
StackNode* stack_pop(StackNode *stack) {
    if (!stack) return NULL;
    StackNode *tmp = stack;
    stack = stack->next;
    free(tmp);
    return stack;
}

// Pick a random secret word from the dictionary
char *pick_secret_word_list(WordNode *dict, int dict_size) {
    srand((unsigned int)time(NULL));
    int index = rand() % dict_size;
    WordNode *cur = dict;
    for (int i = 0; i < index; i++) cur = cur->next;
    return strdup(cur->word);
}

// Generate feedback (like Wordle)
void get_feedback(const char *guess, const char *secret, LetterFeedback fb[WORD_LENGTH]) {
    int used[WORD_LENGTH] = {0};
    for (int i = 0; i < WORD_LENGTH; i++) {
        fb[i].letter = guess[i];
        if (guess[i] == secret[i]) {
            fb[i].color = COLOR_GREEN;
            used[i] = 1;
        } else {
            fb[i].color = COLOR_GRAY;
        }
    }
    for (int i = 0; i < WORD_LENGTH; i++) {
        if (fb[i].color == COLOR_GREEN) continue;
        for (int j = 0; j < WORD_LENGTH; j++) {
            if (!used[j] && guess[i] == secret[j] && guess[j] != secret[j]) {
                fb[i].color = COLOR_YELLOW;
                used[j] = 1;
                break;
            }
        }
    }
}

// Print feedback using emojis
void print_feedback(const LetterFeedback fb[WORD_LENGTH]) {
    for (int i = 0; i < WORD_LENGTH; i++) {
        switch (fb[i].color) {
            case COLOR_GREEN:  printf("🟩"); break;
            case COLOR_YELLOW: printf("🟨"); break;
            default:           printf("⬜"); break;
        }
    }
    printf("  ");
    for (int i = 0; i < WORD_LENGTH; i++)
        printf("%c", fb[i].letter);
    printf("\n");
}

// Update tested letters
void update_tested_letters(const char *guess, int tested[26], const LetterFeedback fb[WORD_LENGTH]) {
    for (int i = 0; i < WORD_LENGTH; i++) {
        int idx = guess[i] - 'A';
        if (fb[i].color == COLOR_GREEN)
            tested[idx] = 3;
        else if (fb[i].color == COLOR_YELLOW && tested[idx] < 2)
            tested[idx] = 2;
        else if (fb[i].color == COLOR_GRAY && tested[idx] == 0)
            tested[idx] = 1;
    }
}

// Show all tested letters
void print_tested_letters(const int tested[26]) {
    printf("Tested letters: ");
    for (int i = 0; i < 26; i++) {
        if (tested[i] == 0) continue;
        if (tested[i] == 1) printf("⬜");
        if (tested[i] == 2) printf("🟨");
        if (tested[i] == 3) printf("🟩");
        printf("%c ", 'A' + i);
    }
    printf("\n");
}

   
