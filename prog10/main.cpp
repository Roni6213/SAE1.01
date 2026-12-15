#include <iostream>
#include <vector>
#include <termios.h>
#include <unistd.h>
using namespace std;

// ---------- Types et constantes (exo 2 et 3) ----------
typedef vector <char> ligne;      // une ligne de la grille
typedef vector <ligne> matrice2D; // la grille
struct position {
    unsigned abscisse; // numéro de colonne
    unsigned ordonnee; // numéro de ligne
};

const char kSymboleJoueur1 = 'X';
const char kSymboleArrivee = 'O';
const char kVide           = ' ';
const char kMur            = '#'; // exo 3

// ---------- Exo 1 : couleurs et effacement ----------
const unsigned kReset   (0);
const unsigned kNoir    (30);
const unsigned kRouge   (31);
const unsigned kVert    (32);
const unsigned kJaune   (33);
const unsigned kBleu    (34);
const unsigned kMagenta (35);
const unsigned kCyan    (36);

void clearScreen () {
    cout << "\033[H\033[2J";
}

void couleur (const unsigned & coul) {
    cout << "\033[" << coul << "m";
}

// ---------- Exo 4 : lecture d'une touche sans Entrée ----------
char getch () {
    char buf = 0;
    struct termios old_tio, new_tio;

    tcgetattr(STDIN_FILENO, &old_tio);
    new_tio = old_tio;
    new_tio.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &new_tio);

    read(STDIN_FILENO, &buf, 1);

    tcsetattr(STDIN_FILENO, TCSANOW, &old_tio);
    return buf;
}

// ---------- Exo 2 : initialisation de la grille ----------
// Le joueur est en haut à droite, le drapeau en bas à gauche.
// mat[ligne][colonne], donc mat[ordonnee][abscisse].
void initMat (matrice2D & mat, unsigned nbligne, unsigned nbColumn,
              position & positionJoueur, position & posDrapeau) {
    mat.assign(nbligne, ligne(nbColumn, kVide));
    if (nbligne == 0 || nbColumn == 0) {
        return;
    }
    positionJoueur.abscisse = nbColumn - 1;
    positionJoueur.ordonnee = 0;

    posDrapeau.abscisse = 0;
    posDrapeau.ordonnee = nbligne - 1;

    mat[positionJoueur.ordonnee][positionJoueur.abscisse] = kSymboleJoueur1;
    mat[posDrapeau.ordonnee][posDrapeau.abscisse] = kSymboleArrivee;
}

// ---------- Exo 3 : ajout de murs ----------
// Version simple pour tester : un mur vertical une colonne sur deux,
// avec un trou en haut puis en bas, en alternance.
// À remplacer par la fonction de génération fournie sur amubox.
void initLabyrinthe (matrice2D & mat, unsigned nbligne, unsigned nbColumn,
                     position & posJoueur, position & posDrapeau) {
    initMat(mat, nbligne, nbColumn, posJoueur, posDrapeau);

    for (unsigned x = 1; x + 1 < nbColumn; x = x + 2) {
        unsigned trou = 0;
        if ((x / 2) % 2 == 1) {
            trou = nbligne - 1;
        }
        for (unsigned y = 0; y < nbligne; y = y + 1) {
            if (y != trou) {
                mat[y][x] = kMur;
            }
        }
    }
}

// ---------- Exo 2 + 3 : affichage ----------
// Les bordures utilisent la taille d'une ligne (mat[0].size()),
// pas le nombre de lignes : sinon bug sur une grille rectangulaire.
void afficheMatrice2D (const matrice2D & mat) {
    if (mat.size() == 0) {
        return;
    }
    unsigned nbColumn = mat[0].size();

    for (unsigned i = 0; i < nbColumn + 2; i = i + 1) {
        cout << '-';
    }
    cout << endl;

    for (unsigned i = 0; i < mat.size(); i = i + 1) {
        cout << '|';
        for (unsigned j = 0; j < mat[i].size(); j = j + 1) {
            if (mat[i][j] == kSymboleJoueur1) {
                couleur(kRouge);
            }
            else if (mat[i][j] == kSymboleArrivee) {
                couleur(kBleu);
            }
            else if (mat[i][j] == kMur) {
                couleur(kMagenta);
            }
            cout << mat[i][j];
            couleur(kReset);
        }
        cout << '|' << endl;
    }

    for (unsigned i = 0; i < nbColumn + 2; i = i + 1) {
        cout << '-';
    }
    cout << endl;
}

// ---------- Exo 2 + 3 : déplacement ----------
// a = gauche, z = haut, e = droite, s = bas (majuscules acceptées).
// Pas de sortie de grille, pas de traversée de mur.
// nbCoup n'augmente que si le déplacement a vraiment eu lieu.
void bougeJeton (matrice2D & mat, char deplacement, position & pos, ushort & nbCoup) {
    position nouvelle = pos;
    bool deplacementValide = false;

    if ((deplacement == 'a' || deplacement == 'A') && pos.abscisse > 0) {
        nouvelle.abscisse = pos.abscisse - 1;
        deplacementValide = true;
    }
    else if ((deplacement == 'e' || deplacement == 'E')
             && pos.abscisse + 1 < mat[0].size()) {
        nouvelle.abscisse = pos.abscisse + 1;
        deplacementValide = true;
    }
    else if ((deplacement == 'z' || deplacement == 'Z') && pos.ordonnee > 0) {
        nouvelle.ordonnee = pos.ordonnee - 1;
        deplacementValide = true;
    }
    else if ((deplacement == 's' || deplacement == 'S')
             && pos.ordonnee + 1 < mat.size()) {
        nouvelle.ordonnee = pos.ordonnee + 1;
        deplacementValide = true;
    }

    if (deplacementValide && mat[nouvelle.ordonnee][nouvelle.abscisse] != kMur) {
        mat[pos.ordonnee][pos.abscisse] = kVide;
        pos = nouvelle;
        mat[pos.ordonnee][pos.abscisse] = kSymboleJoueur1;
        nbCoup = nbCoup + 1;
    }
}

// ---------- Exo 2.4 + 4 : boucle principale ----------
void ppal () {
    matrice2D mat;
    position posJoueur, posDrapeau;
    ushort nbCoup = 0;

    initLabyrinthe(mat, 6, 12, posJoueur, posDrapeau);

    while (posJoueur.abscisse != posDrapeau.abscisse
           || posJoueur.ordonnee != posDrapeau.ordonnee) {
        clearScreen();
        afficheMatrice2D(mat);

        char touche = getch();
        // Version exo 2 (avant getch) :
        //   char touche;
        //   cin.get(touche);
        //   cin.ignore(1);

        bougeJeton(mat, touche, posJoueur, nbCoup);
    }

    clearScreen();
    afficheMatrice2D(mat);
    cout << "Bravo ! Nombre de deplacements : " << nbCoup << endl;
}

int main () {
    ppal();
    return 0;
}
