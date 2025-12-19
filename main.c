
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "lists.h"
#include "wordle.h"
#include "solver.h"

int main() {
    WordNode* dict = load_dictionary_list("words.txt");
    int dict_size = list_size(dict);
    printf("Dictionary loaded: %d words.\n", dict_size);

    int choice;
    do {
        printf("\n----- WORDLE -----\n");
        printf("1. Play (manual mode)\n");
        printf("2. Automatic solver\n");
        printf("0. Exit\n");
        printf("Choice: ");
        scanf("%d", &choice); while(getchar()!='\n');

        if (choice == 1) {
            char *secret = pick_secret_word_list(dict, dict_size);
            int tries = 0, win = 0;
            int tested[26] = {0};
            StackNode *history = NULL;

            printf("\nA secret word has been chosen! Try to guess it (%d letters, %d max attempts)\n",
                   WORD_LENGTH, MAX_TRIES);

            while (tries < MAX_TRIES && !win) {
                char guess[WORD_LENGTH + 2];
                printf("Attempt %d/%d: ", tries + 1, MAX_TRIES);
                fgets(guess, sizeof(guess), stdin);
                guess[strcspn(guess, "\r\n")] = 0;

                if (strlen(guess) != WORD_LENGTH) {
                    printf("The word must have %d letters.\n", WORD_LENGTH);
                    continue;
                }

                for (int i = 0; i < WORD_LENGTH; i++)
                    guess[i] = toupper(guess[i]);

                if (!list_contains(dict, guess)) {
                    printf("Unknown word.\n");
                    continue;
                }

                LetterFeedback fb[WORD_LENGTH];
                get_feedback(guess, secret, fb);
                print_feedback(fb);
                update_tested_letters(guess, tested, fb);
                print_tested_letters(tested);

                history = stack_push(history, guess, fb);
                tries++;

                if (strcmp(guess, secret) == 0) {
                    printf(" Congratulations! You found it in %d attempts!\n", tries);
                    win = 1;
                } 
                else if (tries == MAX_TRIES) {
                    printf(" You’ve used all %d attempts! The secret word was: %s\n",
                           MAX_TRIES, secret);
                }
            }

            printf("\n--- Your attempts history ---\n");
            for (StackNode *cur = history; cur; cur = cur->next) {
                print_feedback(cur->feedback);
                printf("  %s\n", cur->word);
            }
            while (history) history = stack_pop(history);
            free(secret);

        } else if (choice == 2) {
            char *secret = pick_secret_word_list(dict, dict_size);
            solve_wordle_list(dict, dict_size, secret);
            free(secret);
        } else if (choice != 0)
            printf("Invalid choice.\n");
    } while (choice != 0);

    free_word_list(dict);
    printf("Goodbye!\n");
    return 0;
}
