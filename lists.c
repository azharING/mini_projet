
#include "lists.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

WordNode* add_word(WordNode *head, const char *word) {
    WordNode *node = malloc(sizeof(WordNode));
    strcpy(node->word, word);
    node->next = head;
    return node;
}

WordNode* load_dictionary_list(const char *filename) {
    FILE* f = fopen(filename, "r");
    if (!f) { perror("Dictionnaire absent"); exit(1);}
    WordNode* head = NULL;
    char buffer[128];
    while (fgets(buffer, sizeof(buffer), f)) {
        buffer[strcspn(buffer, "\r\n")] = 0;
        if (strlen(buffer) == 5) {
            for (int i = 0; i < 5; i++) buffer[i]=toupper(buffer[i]);
            head = add_word(head, buffer);
        }
    }
    fclose(f);
    return head;
}

int list_size(WordNode *head) {
    int n = 0;
    for (WordNode *cur = head; cur; cur = cur->next) n++;
    return n;
}

void free_word_list(WordNode *head) {
    WordNode *tmp;
    while (head) { tmp=head; head=head->next; free(tmp);}
}

int list_contains(WordNode *head, const char *word) {
    for (WordNode* cur=head; cur; cur=cur->next)
        if (strncmp(cur->word, word, 5)==0) return 1;
    return 0;
}

WordNode* copy_list(WordNode *head) {
    WordNode* copy=NULL;
    for (WordNode* cur=head; cur; cur=cur->next)
        copy = add_word(copy, cur->word);
    return copy;
}