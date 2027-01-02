/**
 * @file jeu.h
 * @brief Règles et mécaniques du jeu
 *
 * SOURCE : code de l'equipe, modifie par une IA (Claude, Anthropic).
 * Modifications : noms, getch, commentaires de memePosition.
 */
#ifndef JEU_H
#define JEU_H

#include <map>
#include <string>
#include "type.h"
using namespace std;

/**
 * @brief Lit une touche au clavier sans attendre la touche Entrée
 * @return kFinSaisie si l'entree est fermee ou apres Ctrl+C [IA], sinon la touche appuyée
 */
char getch ();

/**
 * @brief Crée une grille vide avec le joueur en haut à droite et le drapeau en bas à gauche
 * @param mat : la grille à remplir
 * @param nbLignes : nombre de lignes
 * @param nbColonnes : nombre de colonnes
 * @param posJoueur : position de départ du joueur (sortie)
 * @param posDrapeau : position du drapeau (sortie)
 * @param params : les symboles à utiliser
 */
void initMat (matrice2D & mat, unsigned nbLignes, unsigned nbColonnes,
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
 * @param a : la premiere position
 * @param b : la seconde position
 * @return true si ce sont les memes coordonnees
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

