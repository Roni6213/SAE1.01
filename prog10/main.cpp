/**
 * @file main.cpp
 * @brief TP R1.01 Prog#10 : Capture The Flag (exercices 1 a 4)
 *
 * SOURCE : code ecrit par une IA (Claude, Anthropic) a partir de l'enonce du TP.
 * Les fonctions clearScreen, couleur et getch viennent de l'enonce
 * (getch a ete completee pour gerer Ctrl+C et la fin de saisie).
 */
#include <cctype>
#include <iostream>
#include <string>
#include <vector>
#include <sys/types.h>
#include <termios.h>
#include <unistd.h>
using namespace std;

// ---------- Types ----------
typedef vector <char> ligne;      // une ligne de la grille
typedef vector <ligne> matrice2D; // la grille : mat[ordonnee][abscisse]
struct position {
    unsigned abscisse; // numero de colonne
    unsigned ordonnee; // numero de ligne
};

// ---------- Symboles ----------
const char kSymboleJoueur1 = 'X';
const char kSymboleArrivee = 'O';
const char kVide           = ' ';
const char kMur            = '#';
const char kBordureH       = '-';
const char kBordureV       = '|';

// ---------- Touches ----------
const char kToucheGauche = 'a';
const char kToucheHaut   = 'z';
const char kToucheDroite = 'e';
const char kToucheBas    = 's';
const char kCtrlC        = 3; // caractere envoye par Ctrl+C
const char kFinSaisie    = 0; // renvoye par getch quand il faut arreter

// ---------- Couleurs et terminal VT100 ----------
const unsigned kReset   (0);
const unsigned kNoir    (30);
const unsigned kRouge   (31);
const unsigned kVert    (32);
const unsigned kJaune   (33);
const unsigned kBleu    (34);
const unsigned kMagenta (35);
const unsigned kCyan    (36);
const string kEffacerEcran = "\033[H\033[2J";
const string kDebutCouleur = "\033[";
const char   kFinCouleur   = 'm';

// ---------- Reglages de la partie ----------
const unsigned kNbLignes   = 6;
const unsigned kNbColonnes = 12;
const ushort   kNbCoupMax  = 65535; // plus grande valeur d'un ushort

// ---------- Exercice 1 : terminal ----------
void clearScreen () {
    cout << kEffacerEcran;
}

void couleur (const unsigned & coul) {
    cout << kDebutCouleur << coul << kFinCouleur;
}

// ---------- Exercice 4 : lecture d'une touche sans Entree ----------
// Renvoie kFinSaisie si l'entree est fermee ou si le joueur fait Ctrl+C.
char getch () {
    char buf = kFinSaisie;
    struct termios old_tio, new_tio;

    // echoue si l'entree n'est pas un terminal : il n'y a alors rien a regler
    bool estTerminal = tcgetattr(STDIN_FILENO, &old_tio) == 0;
    if (estTerminal) {
        new_tio = old_tio;
        // ISIG coupe : Ctrl+C devient un simple caractere. Sinon le programme
        // serait tue avant d'avoir remis le terminal dans son etat normal.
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

// ---------- Exercice 2 : initialisation ----------
// Joueur en haut a droite, drapeau en bas a gauche.
void initMat (matrice2D & mat, unsigned nbligne, unsigned nbColumn,
              position & positionJoueur, position & posDrapeau) {
    mat.assign(nbligne, ligne(nbColumn, kVide));
    positionJoueur = {0, 0};
    posDrapeau = {0, 0};
    if (nbligne == 0 || nbColumn == 0) {
        return; // grille vide : aucune case a remplir
    }

    positionJoueur.abscisse = nbColumn - 1;
    posDrapeau.ordonnee = nbligne - 1;

    mat[posDrapeau.ordonnee][posDrapeau.abscisse] = kSymboleArrivee;
    mat[positionJoueur.ordonnee][positionJoueur.abscisse] = kSymboleJoueur1;
}

// ---------- Exercice 3 : ajout des murs ----------
// Un mur vertical une colonne sur deux, avec un trou tantot en haut,
// tantot en bas : il existe donc toujours un chemin jusqu'au drapeau.
void initLabyrinthe (matrice2D & mat, unsigned nbligne, unsigned nbColumn,
                     position & positionJoueur, position & posDrapeau) {
    initMat(mat, nbligne, nbColumn, positionJoueur, posDrapeau);

    bool trouEnHaut = true;
    for (unsigned colonne = 1; colonne + 1 < nbColumn; colonne = colonne + 2) {
        for (unsigned i = 0; i < nbligne; i = i + 1) {
            bool estTrou = (trouEnHaut && i == 0)
                           || (!trouEnHaut && i + 1 == nbligne);
            if (!estTrou) {
                mat[i][colonne] = kMur;
            }
        }
        trouEnHaut = !trouEnHaut;
    }
}

// ---------- Exercices 2 et 3 : affichage ----------
void afficheBordure (unsigned nbColonnes) {
    // + 2 pour les deux bordures verticales
    cout << string(nbColonnes + 2, kBordureH) << endl;
}

void afficheMatrice2D (const matrice2D & mat) {
    if (mat.empty()) {
        return;
    }
    afficheBordure(mat[0].size());
    for (const ligne & uneLigne : mat) {
        cout << kBordureV;
        for (char symbole : uneLigne) {
            if (symbole == kSymboleJoueur1) {
                couleur(kRouge);
            }
            else if (symbole == kSymboleArrivee) {
                couleur(kBleu);
            }
            else if (symbole == kMur) {
                couleur(kMagenta);
            }
            cout << symbole;
            couleur(kReset);
        }
        cout << kBordureV << endl;
    }
    afficheBordure(mat[0].size());
}

// ---------- Exercices 2 et 3 : deplacement ----------
// On calcule d'abord la case visee, on la verifie, et seulement apres on bouge.
void bougeJeton (matrice2D & mat, char deplacement, position & pos, ushort & nbCoup) {
    if (mat.empty()) {
        return;
    }
    position nouvelle = pos;
    // majuscules et minuscules sont traitees de la meme facon
    char touche = static_cast<char>(tolower(static_cast<unsigned char>(deplacement)));

    // Les bornes sont testees AVANT le calcul : en unsigned, 0 - 1 est enorme.
    if (touche == kToucheGauche && pos.abscisse > 0) {
        nouvelle.abscisse = pos.abscisse - 1;
    }
    else if (touche == kToucheDroite
             && pos.abscisse + 1 < mat[0].size()) {
        nouvelle.abscisse = pos.abscisse + 1;
    }
    else if (touche == kToucheHaut && pos.ordonnee > 0) {
        nouvelle.ordonnee = pos.ordonnee - 1;
    }
    else if (touche == kToucheBas
             && pos.ordonnee + 1 < mat.size()) {
        nouvelle.ordonnee = pos.ordonnee + 1;
    }
    else {
        return; // touche inconnue ou bord de la grille : le coup ne compte pas
    }

    if (mat[nouvelle.ordonnee][nouvelle.abscisse] == kMur) {
        return; // mur : le coup ne compte pas
    }

    mat[pos.ordonnee][pos.abscisse] = kVide;
    pos = nouvelle;
    mat[pos.ordonnee][pos.abscisse] = kSymboleJoueur1;
    if (nbCoup < kNbCoupMax) { // sinon le compteur repartirait a 0
        nbCoup = nbCoup + 1;
    }
}

bool memePosition (const position & a, const position & b) {
    return a.abscisse == b.abscisse && a.ordonnee == b.ordonnee;
}

// ---------- Boucle principale ----------
void ppal () {
    matrice2D mat;
    position positionJoueur, posDrapeau;
    ushort nbCoup = 0;
    bool abandon = false;

    initLabyrinthe(mat, kNbLignes, kNbColonnes, positionJoueur, posDrapeau);

    while (!abandon && !memePosition(positionJoueur, posDrapeau)) {
        clearScreen();
        afficheMatrice2D(mat);

        char touche = getch();
        if (touche == kFinSaisie) {
            abandon = true;
        }
        else {
            bougeJeton(mat, touche, positionJoueur, nbCoup);
        }
    }

    clearScreen();
    afficheMatrice2D(mat);
    if (abandon) {
        cout << "Partie interrompue." << endl;
    }
    else {
        cout << "Bravo ! Nombre de deplacements : " << nbCoup << endl;
    }
}

int main () {
    ppal();
    return 0;
}
