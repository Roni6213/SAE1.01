/**
 * @file labyrinthe.h
 * @brief Génération et chargement des labyrinthes
 *
 * SOURCE : code de l'equipe, modifie par une IA (Claude, Anthropic).
 * Modification : taille maximale.
 */
#ifndef LABYRINTHE_H
#define LABYRINTHE_H

#include <string>
#include "type.h"
using namespace std;

/**
 * @brief Teste si une case peut être creusée (à l'intérieur de la grille et encore un mur)
 * @param mat : la grille
 * @param lig : numéro de ligne de la case
 * @param col : numéro de colonne de la case
 * @param params : les symboles à utiliser
 * @return true si la case peut être creusée
 */
bool estValide (const matrice2D & mat, int lig, int col, const parametres & params);

/**
 * @brief Génère un labyrinthe aléatoire (la taille est corrigée si besoin : impaire, entre kTailleMin et kTailleMax)
 * @param mat : la grille à remplir
 * @param nbLignes : nombre de lignes demandé
 * @param nbColonnes : nombre de colonnes demandé
 * @param posJoueur : position de départ du joueur (sortie)
 * @param posDrapeau : position du drapeau (sortie)
 * @param params : les symboles à utiliser
 */
void genererLabyrinthe (matrice2D & mat, unsigned nbLignes, unsigned nbColonnes,
                       position & posJoueur, position & posDrapeau,
                       const parametres & params);

/**
 * @brief Charge un niveau depuis un fichier YAML
 * @param nomFichier : le fichier du niveau
 * @param mat : la grille à remplir
 * @param posJoueur : position du joueur (sortie)
 * @param posDrapeau : position du drapeau (sortie)
 * @param params : les symboles à utiliser
 * @return true si le fichier est lu et valide, false sinon (un message d'erreur est affiché)
 */
bool initJeuFichier (const string & nomFichier, matrice2D & mat,
                    position & posJoueur, position & posDrapeau,
                    const parametres & params);

#endif // LABYRINTHE_H
