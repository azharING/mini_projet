
#ifndef LISTS_H
#define LISTS_H

typedef struct WordNode {
    char word[6]; // 5 lettres + '\0'
    struct WordNode *next;
} WordNode;

// Ajoute un mot en tête de liste
WordNode* add_word(WordNode *head, const char *word);

// Charge tout le dictionnaire depuis le fichier sous forme de liste
WordNode* load_dictionary_list(const char *filename);

// Compte les mots d'une liste
int list_size(WordNode *head);

// Libère toute la liste
void free_word_list(WordNode *head);

// Teste si le mot existe dans la liste
int list_contains(WordNode *head, const char *word);

// Copie toute la liste (utile pour le solveur)
WordNode* copy_list(WordNode *head);

#endif