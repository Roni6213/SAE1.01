/**
 * @file jeu.cpp
 * @brief Règles et mécaniques du jeu
 *
 * SOURCE : code de l'equipe, modifie par une IA (Claude, Anthropic).
 * Les parties ecrites ou corrigees par l'IA sont signalees par [IA].
 */
#include <iostream>
#include <fstream>
#include <cctype>
#include <termios.h>
#include <unistd.h>
#include "jeu.h"
#include "yaml.h"
using namespace std;

// Fonction fournie dans l'enonce du TP 10.
// [IA] ajout : Ctrl+C et fin de saisie renvoient kFinSaisie.
char getch () {
    char buf = kFinSaisie;
    struct termios old_tio, new_tio;

    bool estTerminal = tcgetattr(STDIN_FILENO, &old_tio) == 0;
    if (estTerminal) {
        new_tio = old_tio;
        // ISIG coupe : sinon Ctrl+C tuerait le programme avant que le
        // terminal soit remis dans son etat normal.
        new_tio.c_lflag &= ~(ICANON | ECHO | ISIG);
        tcsetattr(STDIN_FILENO, TCSANOW, &new_tio);
    }

    ssize_t nbLus = read(STDIN_FILENO, &buf, 1);

    if (estTerminal) {
        tcsetattr(STDIN_FILENO, TCSANOW, &old_tio);
    }
    if (nbLus <= 0 || buf == kCtrlC) {
        buf = kFinSaisie;
    }
    return buf;
}

void initMat (matrice2D & mat, unsigned nbLignes, unsigned nbColonnes,
             position & posJoueur, position & posDrapeau,
             const parametres & params) {
    mat.assign(nbLignes, ligne(nbColonnes, params.symboleVide));
    posJoueur = {0, 0};  // [IA] jamais de position non initialisee
    posDrapeau = {0, 0};
    if (nbLignes == 0 || nbColonnes == 0) {
        return;
    }
    posJoueur.abscisse = nbColonnes - 1;
    posDrapeau.ordonnee = nbLignes - 1;

    mat[posDrapeau.ordonnee][posDrapeau.abscisse] = params.symboleDrapeau;
    mat[posJoueur.ordonnee][posJoueur.abscisse] = params.symboleJoueur;
}

// [IA] met une lettre en minuscule
static char enMinuscule (char lettre) {
    return static_cast<char>(tolower(static_cast<unsigned char>(lettre)));
}

void moveToken (matrice2D & mat, char deplacement, position & pos,
               ushort & nbCoup, const parametres & params) {
    if (mat.size() == 0) {
        return;
    }
    position nouvelle = pos;
    bool deplacementValide = false;
    char touche = enMinuscule(deplacement);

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
        if (nbCoup < kNbCoupMax) { // [IA] sinon le compteur repart a 0
            nbCoup = nbCoup + 1;
        }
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

// [IA] les touches doivent etre des lettres autorisees, toutes differentes
static bool touchesValides (const string & touches) {
    for (unsigned i = 0; i < touches.size(); i = i + 1) {
        if (kSaisieAutorisee.find(touches[i]) == string::npos
            || touches.find(touches[i], i + 1) != string::npos) {
            return false;
        }
    }
    return true;
}

// [IA] un symbole doit etre affichable et different du mur et du vide
static bool symboleValide (char symbole) {
    return isprint(static_cast<unsigned char>(symbole)) != 0
           && symbole != kMur && symbole != kVide;
}

// [IA] corrige : majuscules acceptees, valeurs incoherentes refusees
void initParams (parametres & params, const string & nomFichierConfig) {
    params = parametres(); // valeurs par defaut
    const map<string, char> config = chargerConfigYAML(nomFichierConfig, kConfigDefaut);

    char haut   = enMinuscule(config.at(kCleToucheHaut));
    char bas    = enMinuscule(config.at(kCleToucheBas));
    char gauche = enMinuscule(config.at(kCleToucheGauche));
    char droite = enMinuscule(config.at(kCleToucheDroite));
    if (touchesValides(string() + haut + bas + gauche + droite)) {
        params.toucheHaut   = haut;
        params.toucheBas    = bas;
        params.toucheGauche = gauche;
        params.toucheDroite = droite;
    }
    else {
        cout << "Touches incorrectes dans " << nomFichierConfig
             << " : touches par defaut utilisees." << endl;
    }

    char joueur  = config.at(kCleSymboleJoueur);
    char drapeau = config.at(kCleSymboleDrapeau);
    if (symboleValide(joueur) && symboleValide(drapeau) && joueur != drapeau) {
        params.symboleJoueur  = joueur;
        params.symboleDrapeau = drapeau;
    }
    else {
        cout << "Symboles incorrects dans " << nomFichierConfig
             << " : symboles par defaut utilises." << endl;
    }
}
