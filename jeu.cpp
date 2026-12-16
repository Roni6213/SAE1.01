/**
 * @file jeu.cpp
 * @brief Règles et mécaniques du jeu
 */
#include <iostream>
#include <fstream>
#include <cctype>
#include <termios.h>
#include <unistd.h>
#include "jeu.h"
#include "yaml.h"
using namespace std;

char getch () {
    char buf = 0;
    struct termios old_tio, new_tio;

    tcgetattr(STDIN_FILENO, &old_tio);
    new_tio = old_tio;
    new_tio.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &new_tio);

    ssize_t nbLus = read(STDIN_FILENO, &buf, 1);
    if (nbLus <= 0) {
        buf = 0;
    }

    tcsetattr(STDIN_FILENO, TCSANOW, &old_tio);
    return buf;
}

void initmat (matrice2D & mat, unsigned nbligne, unsigned nbColumn,
             position & posJoueur, position & posDrapeau,
             const parametres & params) {
    mat.assign(nbligne, ligne(nbColumn, params.symboleVide));
    if (nbligne == 0 || nbColumn == 0) {
        return;
    }
    posJoueur.abscisse = nbColumn - 1;
    posJoueur.ordonnee = 0;

    posDrapeau.abscisse = 0;
    posDrapeau.ordonnee = nbligne - 1;

    mat[posJoueur.ordonnee][posJoueur.abscisse] = params.symboleJoueur;
    mat[posDrapeau.ordonnee][posDrapeau.abscisse] = params.symboleDrapeau;
}

void moveToken (matrice2D & mat, char deplacement, position & pos,
               ushort & nbCoup, const parametres & params) {
    if (mat.size() == 0) {
        return;
    }
    position nouvelle = pos;
    bool deplacementValide = false;
    char touche = static_cast<char>(tolower(static_cast<unsigned char>(deplacement)));

    if (touche == params.toucheGauche && pos.abscisse > 0) {
        nouvelle.abscisse = pos.abscisse - 1;
        deplacementValide = true;
    }
    else if (touche == params.toucheDroite && pos.abscisse + 1 < mat[0].size()) {
        nouvelle.abscisse = pos.abscisse + 1;
        deplacementValide = true;
    }
    else if (touche == params.toucheHaut && pos.ordonnee > 0) {
        nouvelle.ordonnee = pos.ordonnee - 1;
        deplacementValide = true;
    }
    else if (touche == params.toucheBas && pos.ordonnee + 1 < mat.size()) {
        nouvelle.ordonnee = pos.ordonnee + 1;
        deplacementValide = true;
    }

    if (deplacementValide
        && mat[nouvelle.ordonnee][nouvelle.abscisse] != params.symboleMur) {
        mat[pos.ordonnee][pos.abscisse] = params.symboleVide;
        pos = nouvelle;
        mat[pos.ordonnee][pos.abscisse] = params.symboleJoueur;
        nbCoup = nbCoup + 1;
    }
}

bool memePosition (const position & a, const position & b) {
    return a.abscisse == b.abscisse && a.ordonnee == b.ordonnee;
}

map<string, char> chargerConfigYAML (const string & nomFichier,
                                    const map<string, char> & configDefaut) {
    ifstream ifs(nomFichier);
    if (!ifs.is_open()) {
        return configDefaut;
    }

    map<string, char> config = configDefaut;
    string ligneCourante;
    while (getline(ifs, ligneCourante)) {
        size_t posSep = ligneCourante.find(kSeparateur);
        if (posSep != string::npos) {
            string cle = nettoyer(ligneCourante.substr(0, posSep));
            string valeur = nettoyer(ligneCourante.substr(posSep + 1));
            if (cle.size() > 0 && valeur.size() > 0) {
                config[cle] = valeur[0]; // premier caractère non espace
            }
        }
    }
    return config;
}

void initParams (parametres & params, const string & nomFichierConfig) {
    map<string, char> config = chargerConfigYAML(nomFichierConfig, kConfigDefaut);

    params.toucheHaut     = config[kCleToucheHaut];
    params.toucheBas      = config[kCleToucheBas];
    params.toucheGauche   = config[kCleToucheGauche];
    params.toucheDroite   = config[kCleToucheDroite];
    params.symboleJoueur  = config[kCleSymboleJoueur];
    params.symboleDrapeau = config[kCleSymboleDrapeau];
}
