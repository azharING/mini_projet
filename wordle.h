#ifndef WORDLE_H
#define WORDLE_H

#include "lists.h"

#define WORD_LENGTH 5
#define MAX_TRIES 6

typedef enum { COLOR_GRAY, COLOR_YELLOW, COLOR_GREEN } FeedbackColor;

typedef struct {
    char letter;
    FeedbackColor color;
} LetterFeedback;

// Stack for attempts history
typedef struct StackNode {
    char word[WORD_LENGTH + 1];
    LetterFeedback feedback[WORD_LENGTH];
    struct StackNode *next;
} StackNode;

// Stack functions
StackNode* stack_push(StackNode *stack, const char *word, LetterFeedback fb[WORD_LENGTH]);
StackNode* stack_pop(StackNode *stack);

// Secret word
char *pick_secret_word_list(WordNode *dict, int dict_size);

// Feedback functions
void get_feedback(const char *guess, const char *secret, LetterFeedback fb[WORD_LENGTH]);
void print_feedback(const LetterFeedback fb[WORD_LENGTH]);

// Tested letters
void update_tested_letters(const char *guess, int tested[26], const LetterFeedback fb[WORD_LENGTH]);
void print_tested_letters(const int tested[26]);

#endif

