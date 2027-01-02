/**
 * @file type.h
 * @brief Types et structures de donnees du jeu
 *
 * SOURCE : code de l'equipe, modifie par une IA (Claude, Anthropic).
 * [IA] Version finale : fichier largement reecrit par l'IA.
 */
#ifndef TYPE_H
#define TYPE_H

#include <string>
#include <vector>
#include "constantes.h"
using namespace std;

typedef vector <char> ligne;      ///< une ligne de la grille
typedef vector <ligne> matrice2D; ///< la grille

/** @brief Une coordonnee dans la grille */
struct position {
    unsigned abscisse; ///< numero de colonne
    unsigned ordonnee; ///< numero de ligne
};

/** @brief Les quatre touches d'un joueur */
struct commandes {
    char haut;   ///< touche pour monter
    char bas;    ///< touche pour descendre
    char gauche; ///< touche pour aller a gauche
    char droite; ///< touche pour aller a droite
};

/** @brief Les parametres de configuration du jeu */
struct parametres {
    commandes touchesJoueur1 = {kToucheHautDefaut, kToucheBasDefaut,
                                kToucheGaucheDefaut, kToucheDroiteDefaut};
    commandes touchesJoueur2 = {kToucheHaut2Defaut, kToucheBas2Defaut,
                                kToucheGauche2Defaut, kToucheDroite2Defaut};
    char symboleJoueur  = kSymboleJoueur1; ///< joueur 1
    char symboleDrapeau = kSymboleArrivee; ///< drapeau
    unsigned couleurMur = KReset;          ///< couleur des murs
};

/** @brief Une carte : la grille et les positions de depart */
struct carte {
    matrice2D grille;        ///< murs, vides et objets
    position depart1;        ///< depart du joueur 1
    position depart2;        ///< depart du joueur 2
    position drapeau;        ///< case a atteindre
    vector<position> gardes; ///< positions des gardes
};

/** @brief L'etat d'un joueur pendant une partie */
struct joueur {
    position pos;            ///< position actuelle
    position depart;         ///< retour ici apres un contact
    unsigned nbCoups = 0;    ///< compteur de coups
    unsigned nbCles = 0;     ///< cles en poche
    unsigned nbContacts = 0; ///< fois touche par un garde
    unsigned nbBonus = 0;    ///< bonus ramasses
};

/** @brief Une entree du classement */
struct score {
    string pseudo;    ///< nom du joueur
    unsigned nbCoups; ///< total des coups
    string niveau;    ///< ex : "Campagne" ou "Aleatoire"
};

#endif // TYPE_H
