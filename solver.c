
#include "solver.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Compare le feedback généré et attendu
static int compare_feedback(const char *word, const char *guess, const LetterFeedback fb[WORD_LENGTH]) {
    LetterFeedback fb2[WORD_LENGTH]; get_feedback(guess, word, fb2);
    for (int i=0; i<WORD_LENGTH; i++) if (fb2[i].color!=fb[i].color) return 0;
    return 1;
}

// Filtre les mots compatibles (liste chaînée)
WordNode* filter_candidates(WordNode* candidats, const char* guess, const LetterFeedback fb[WORD_LENGTH]) {
    WordNode *filtered=NULL;
    for (WordNode *cur=candidats; cur; cur=cur->next)
        if (compare_feedback(cur->word, guess, fb)) filtered=add_word(filtered, cur->word);
    free_word_list(candidats);
    return filtered;
}

void solve_wordle_list(WordNode *dict, int dict_size, const char *secret) {
    WordNode *candidats = copy_list(dict);

    printf("\n Solveur automatique : Mot secret = %s\n", secret);

    for (int essai=1; essai<=MAX_TRIES; essai++) {
        if (!candidats) { printf("Échec, plus de mots compatibles\n"); break; }
        char* guess = candidats->word;
        LetterFeedback fb[WORD_LENGTH];
        get_feedback(guess, secret, fb);

        printf("Essai %d : %s\n", essai, guess);
        print_feedback(fb);

        if (strcmp(guess, secret)==0) { printf("Trouvé en %d essais 🎉\n", essai); break; }
        candidats = filter_candidates(candidats, guess, fb);
        printf("Candidats restants : %d\n", list_size(candidats));
        if (essai==MAX_TRIES) printf("Défaite, mot secret : %s\n", secret);
    }
    free_word_list(candidats);
}