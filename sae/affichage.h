/**
 * @file affichage.h
 * @brief Fonctions d'affichage dans le terminal (VT100)
 *
 * SOURCE : code de l'equipe, modifie par une IA (Claude, Anthropic).
 * Ajout de l'IA : afficherHUD.
 */
#ifndef AFFICHAGE_H
#define AFFICHAGE_H

#include <vector>
#include "type.h"
using namespace std;

/** @brief Efface le terminal */
void clearScreen ();

/**
 * @brief Change la couleur d'écriture
 * @param coul : le code couleur VT100 (KRouge, KBleu...)
 */
void couleur (const unsigned & coul);

/**
 * @brief Affiche la grille avec ses bordures et ses couleurs
 * @param mat : la grille
 * @param params : les symboles et les couleurs à utiliser
 */
void showmatrice2D (const matrice2D & mat, const parametres & params);

/**
 * @brief [IA] Affiche le nombre de coups et les touches de deplacement
 * @param nbCoup : le compteur de coups
 * @param params : les touches a afficher
 */
void afficherHUD (ushort nbCoup, const parametres & params);

/** @brief Affiche le menu principal */
void afficherMenu ();

/**
 * @brief Affiche le classement des meilleurs scores
 * @param listeScores : les scores, déjà triés
 */
void afficherTop10 (const vector<score> & listeScores);

#endif // AFFICHAGE_H
