/**
 * @file partie.h
 * @brief Deroulement d'une partie
 *
 * SOURCE : code ecrit par une IA (Claude, Anthropic).
 */
#ifndef PARTIE_H
#define PARTIE_H

#include <vector>
#include "type.h"
using namespace std;

/**
 * @brief Joue une carte jusqu'a la victoire ou l'abandon, a tour de role
 * @param laCarte : la carte (copiee : l'original n'est pas modifie)
 * @param nbJoueurs : 1 ou 2
 * @param params : les parametres du jeu
 * @param joueurs : l'etat final des joueurs (sortie)
 * @return true si un joueur a atteint le drapeau, false en cas d'abandon
 */
bool jouerPartie (carte laCarte, unsigned nbJoueurs, const parametres & params,
                  vector<joueur> & joueurs);

#endif // PARTIE_H
