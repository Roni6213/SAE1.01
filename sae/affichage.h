/**
 * @file affichage.h
 * @brief Affichage dans le terminal (VT100)
 *
 * SOURCE : code de l'equipe, modifie par une IA (Claude, Anthropic).
 * [IA] Version finale : fichier largement reecrit par l'IA.
 */
#ifndef AFFICHAGE_H
#define AFFICHAGE_H

#include <string>
#include <vector>
#include "type.h"
using namespace std;

/** @brief Efface le terminal */
void clearScreen ();

/**
 * @brief Change la couleur d'ecriture
 * @param coul : le code couleur VT100
 */
void couleur (const unsigned & coul);

/**
 * @brief Affiche la grille, les joueurs et les gardes
 * @param laCarte : la carte
 * @param joueurs : les joueurs
 * @param nuit : true s'il fait nuit
 * @param brouillard : false pour tout montrer
 * @param params : symboles et couleurs
 */
void showmatrice2D (const carte & laCarte, const vector<joueur> & joueurs,
                    bool nuit, bool brouillard, const parametres & params);

/**
 * @brief Affiche le tour, le jour ou la nuit, les compteurs et les touches
 * @param joueurs : les joueurs
 * @param actif : indice du joueur qui doit jouer
 * @param nbTours : nombre de tours joues
 * @param params : les touches
 */
void afficherHUD (const vector<joueur> & joueurs, unsigned actif,
                  unsigned nbTours, const parametres & params);

/** @brief Affiche le menu principal */
void afficherMenu ();

/**
 * @brief Affiche le classement
 * @param listeScores : les scores deja tries
 */
void afficherTop10 (const vector<score> & listeScores);

/**
 * @brief Affiche le fichier des regles
 * @param nomFichier : le fichier texte
 */
void afficherRegles (const string & nomFichier);

/**
 * @brief Affiche le bilan d'une partie gagnee
 * @param joueurs : les joueurs
 * @param gagnant : indice du vainqueur
 * @param nbTours : nombre de tours joues
 */
void afficherFinPartie (const vector<joueur> & joueurs, unsigned gagnant, unsigned nbTours);

#endif // AFFICHAGE_H
