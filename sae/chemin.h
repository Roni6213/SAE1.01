/**
 * @file chemin.h
 * @brief Distances dans le labyrinthe et deplacement des gardes
 *
 * SOURCE : code ecrit par une IA (Claude, Anthropic).
 */
#ifndef CHEMIN_H
#define CHEMIN_H

#include <vector>
#include "type.h"
using namespace std;

/**
 * @brief Teste si une case est dans la grille et n'est ni un mur ni une porte
 * @param grille : la grille
 * @param lig : numero de ligne
 * @param col : numero de colonne
 * @return true si on peut marcher sur la case
 */
bool estLibre (const matrice2D & grille, int lig, int col);

/**
 * @brief Calcule la distance a pied de chaque case (parcours en largeur)
 * @param grille : la grille
 * @param origine : la case de depart
 * @return les distances, kInaccessible pour les cases impossibles a atteindre
 */
vector<vector<int>> calculerDistances (const matrice2D & grille, const position & origine);

/**
 * @brief Teste si un garde voit un joueur : meme ligne ou colonne, assez pres, sans obstacle
 * @param grille : la grille
 * @param garde : position du garde
 * @param cible : position du joueur
 * @return true si le garde le voit
 */
bool voitJoueur (const matrice2D & grille, const position & garde, const position & cible);

/**
 * @brief Deplace chaque garde : vers un joueur qu'il voit, sinon au hasard
 * @param laCarte : la carte (positions des gardes mises a jour)
 * @param joueurs : les joueurs
 */
void deplacerGardes (carte & laCarte, const vector<joueur> & joueurs);

#endif // CHEMIN_H
