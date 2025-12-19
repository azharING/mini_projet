
#ifndef SOLVER_H
#define SOLVER_H

#include "wordle.h"
#include "lists.h"

// Résoudre le Wordle automatiquement (utilise liste chaînée de candidats)
void solve_wordle_list(WordNode *dict, int dict_size, const char *secret);

#endif