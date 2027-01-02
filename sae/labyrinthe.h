/**
 * @file labyrinthe.h
 * @brief Generation et chargement des labyrinthes
 *
 * SOURCE : code de l'equipe, modifie par une IA (Claude, Anthropic).
 * [IA] Version finale : fichier largement reecrit par l'IA.
 */
#ifndef LABYRINTHE_H
#define LABYRINTHE_H

#include <string>
#include "type.h"
using namespace std;

/**
 * @brief Teste si une case peut etre creusee (interieur de la grille et encore un mur)
 * @param mat : la grille
 * @param lig : numero de ligne
 * @param col : numero de colonne
 * @return true si la case peut etre creusee
 */
bool estValide (const matrice2D & mat, int lig, int col);

/**
 * @brief Genere un labyrinthe aleatoire avec gardes, bonus et teleporteurs
 * @param laCarte : la carte a remplir
 * @param nbLignes : nombre de lignes demande (corrige : impair, entre kTailleMin et kTailleMax)
 * @param nbColonnes : nombre de colonnes demande (meme correction)
 * @param nbJoueurs : avec 2 joueurs, le drapeau est place a distance a peu pres egale
 * @param params : le symbole du drapeau
 */
void genererLabyrinthe (carte & laCarte, unsigned nbLignes, unsigned nbColonnes,
                        unsigned nbJoueurs, const parametres & params);

/**
 * @brief Charge un niveau depuis un fichier YAML
 * @param nomFichier : le fichier du niveau
 * @param laCarte : la carte a remplir
 * @param params : le symbole du drapeau
 * @return true si le fichier est valide (sinon un message est affiche)
 */
bool initJeuFichier (const string & nomFichier, carte & laCarte, const parametres & params);

#endif // LABYRINTHE_H
