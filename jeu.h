/**
 * @file jeu.h
 * @brief Règles et mécaniques du jeu
 */
#ifndef JEU_H
#define JEU_H

#include <map>
#include <string>
#include "type.h"
using namespace std;

/**
 * @brief Lit une touche au clavier sans attendre la touche Entrée
 * @return la touche appuyée
 */
char getch ();

/**
 * @brief Crée une grille vide avec le joueur en haut à droite et le drapeau en bas à gauche
 * @param mat : la grille à remplir
 * @param nbligne : nombre de lignes
 * @param nbColumn : nombre de colonnes
 * @param posJoueur : position de départ du joueur (sortie)
 * @param posDrapeau : position du drapeau (sortie)
 * @param params : les symboles à utiliser
 */
void initmat (matrice2D & mat, unsigned nbligne, unsigned nbColumn,
             position & posJoueur, position & posDrapeau,
             const parametres & params);

/**
 * @brief Déplace le joueur d'une case si c'est possible
 * @param mat : la grille
 * @param deplacement : la touche appuyée (minuscule ou majuscule)
 * @param pos : la position du joueur (mise à jour)
 * @param nbCoup : le compteur de coups (augmenté seulement si le déplacement a eu lieu)
 * @param params : les touches et les symboles à utiliser
 */
void moveToken (matrice2D & mat, char deplacement, position & pos,
               ushort & nbCoup, const parametres & params);

/**
 * @brief Teste si deux positions sont identiques
 */
bool memePosition (const position & a, const position & b);

/**
 * @brief Lit un fichier de configuration YAML (une paire cle: valeur par ligne)
 * @param nomFichier : le fichier à lire
 * @param configDefaut : les valeurs par défaut (renvoyées si le fichier n'existe pas)
 * @return la configuration lue
 */
map<string, char> chargerConfigYAML (const string & nomFichier,
                                    const map<string, char> & configDefaut);

/**
 * @brief Remplit les paramètres à partir du fichier de configuration
 * @param params : les paramètres à remplir
 * @param nomFichierConfig : le fichier de configuration
 */
void initParams (parametres & params, const string & nomFichierConfig);

#endif // JEU_H

