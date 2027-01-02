/**
 * @file jeu.h
 * @brief Clavier, configuration et regles de deplacement
 *
 * SOURCE : code de l'equipe, modifie par une IA (Claude, Anthropic).
 * [IA] Version finale : fichier largement reecrit par l'IA.
 */
#ifndef JEU_H
#define JEU_H

#include <map>
#include <string>
#include "type.h"
using namespace std;

/** @brief Prepare la console (couleurs VT100 sous Windows) */
void preparerConsole ();

/**
 * @brief Lit une touche sans attendre la touche Entree
 * @return kFinSaisie apres Ctrl+C ou fin de saisie, kEspace pour une fleche, sinon la touche
 */
char getch ();

/**
 * @brief Cree une grille vide avec le joueur en haut a droite et le drapeau en bas a gauche
 * @param mat : la grille a remplir
 * @param nbLignes : nombre de lignes
 * @param nbColonnes : nombre de colonnes
 * @param posJoueur : position du joueur (sortie)
 * @param posDrapeau : position du drapeau (sortie)
 * @param params : les symboles a utiliser
 */
void initMat (matrice2D & mat, unsigned nbLignes, unsigned nbColonnes,
              position & posJoueur, position & posDrapeau, const parametres & params);

/**
 * @brief Teste si deux positions sont identiques
 * @param a : la premiere position
 * @param b : la seconde position
 * @return true si ce sont les memes coordonnees
 */
bool memePosition (const position & a, const position & b);

/**
 * @brief Dit s'il fait nuit
 * @param nbTours : nombre de tours joues
 * @return true une periode de kDureeCycle tours sur deux
 */
bool estNuit (unsigned nbTours);

/**
 * @brief Deplace un joueur d'une case et applique l'effet de la case
 * @param laCarte : la carte (les objets ramasses disparaissent)
 * @param leJoueur : le joueur a deplacer
 * @param deplacement : la touche appuyee
 * @param touches : les touches de ce joueur
 * @param nuit : true s'il fait nuit (teleporteurs coupes)
 * @return true si le deplacement a eu lieu
 */
bool moveToken (carte & laCarte, joueur & leJoueur, char deplacement,
                const commandes & touches, bool nuit);

/**
 * @brief Applique la penalite si un garde est sur le joueur
 * @param leJoueur : le joueur (renvoye au depart si touche)
 * @param gardes : les positions des gardes
 * @return true si le joueur a ete touche
 */
bool verifierContact (joueur & leJoueur, const vector<position> & gardes);

/**
 * @brief Lit un fichier de configuration YAML (une paire cle: valeur par ligne)
 * @param nomFichier : le fichier a lire
 * @param configDefaut : les valeurs par defaut
 * @return la configuration lue
 */
map<string, char> chargerConfigYAML (const string & nomFichier,
                                     const map<string, char> & configDefaut);

/**
 * @brief Remplit les parametres a partir du fichier de configuration
 * @param params : les parametres a remplir
 * @param nomFichierConfig : le fichier de configuration
 */
void initParams (parametres & params, const string & nomFichierConfig);

#endif // JEU_H
