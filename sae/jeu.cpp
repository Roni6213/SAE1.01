/**
 * @file jeu.cpp
 * @brief Règles et mécaniques du jeu
 *
 * SOURCE : code de l'equipe, modifie par une IA (Claude, Anthropic).
 * [IA] Version finale : fichier largement reecrit par l'IA.
 */
#include <iostream>
#include <fstream>
#include <cctype>
#ifdef _WIN32 // [IA] Windows n'a pas termios.h
#include <windows.h>
// [IA] pas de <conio.h> : il declare deja un getch() different du notre
extern "C" int _getch (void);
#include <io.h>
#include <cstdio>
#else
#include <termios.h>
#include <unistd.h>
#endif
#include "jeu.h"
#include "yaml.h"
using namespace std;

// Fonction fournie dans l'enonce du TP 10.
// [IA] ajout : Ctrl+C et fin de saisie renvoient kFinSaisie.
#ifdef _WIN32
// [IA] version Windows
char getch () {
    if (!_isatty(_fileno(stdin))) { // entree redirigee
        int lu = getchar();
        return (lu == EOF || lu == kCtrlC) ? kFinSaisie : static_cast<char>(lu);
    }
    int touche = _getch();
    if (touche == kPrefixeSpecial1 || touche == kPrefixeSpecial2) {
        _getch(); // on jette le second code : la touche est ignoree
        return kEspace;
    }
    return touche == kCtrlC ? kFinSaisie : static_cast<char>(touche);
}

// [IA] active les sequences VT100 dans la console Windows
void preparerConsole () {
    HANDLE sortie = GetStdHandle(STD_OUTPUT_HANDLE);
    DWORD mode = 0;
    if (GetConsoleMode(sortie, &mode)) {
        SetConsoleMode(sortie, mode | ENABLE_VIRTUAL_TERMINAL_PROCESSING);
    }
}
#else
void preparerConsole () {} // [IA] rien a faire sous Linux

// [IA] lit un caractere, renvoie false s'il n'y en a pas
static bool lireCaractere (char & caractere) {
    return read(STDIN_FILENO, &caractere, 1) == 1;
}

// [IA] lit la fin de la sequence d'une fleche ou d'une touche F pour la jeter
static void ignorerSequence () {
    char caractere;
    if (!lireCaractere(caractere)) {
        return; // la touche Echap seule
    }
    if (caractere == kSequenceO) {
        lireCaractere(caractere);
    }
    else if (caractere == kSequenceCrochet) {
        while (lireCaractere(caractere)
               && (caractere < kFinSequenceMin || caractere > kFinSequenceMax)) {
        }
    }
}

char getch () {
    char touche = kFinSaisie;
    termios ancienReglage, nouveauReglage;

    bool estTerminal = tcgetattr(STDIN_FILENO, &ancienReglage) == 0;
    if (estTerminal) {
        nouveauReglage = ancienReglage;
        // ISIG coupe : sinon Ctrl+C tuerait le programme avant que le
        // terminal soit remis dans son etat normal.
        nouveauReglage.c_lflag &= ~(ICANON | ECHO | ISIG);
        tcsetattr(STDIN_FILENO, TCSANOW, &nouveauReglage);
    }

    ssize_t nbLus = read(STDIN_FILENO, &touche, 1);

    if (nbLus > 0 && touche == kEchap) { // [IA]
        if (estTerminal) { // on n'attend pas si rien ne suit Echap
            nouveauReglage.c_cc[VMIN] = 0;
            nouveauReglage.c_cc[VTIME] = kDelaiSequence;
            tcsetattr(STDIN_FILENO, TCSANOW, &nouveauReglage);
        }
        ignorerSequence();
        touche = kEspace; // touche sans effet
    }

    if (estTerminal) {
        tcsetattr(STDIN_FILENO, TCSANOW, &ancienReglage);
    }
    if (nbLus <= 0 || touche == kCtrlC) {
        touche = kFinSaisie;
    }
    return touche;
}
#endif

void initMat (matrice2D & mat, unsigned nbLignes, unsigned nbColonnes,
              position & posJoueur, position & posDrapeau, const parametres & params) {
    mat.assign(nbLignes, ligne(nbColonnes, kVide));
    posJoueur = {0, 0};
    posDrapeau = {0, 0};
    if (nbLignes == 0 || nbColonnes == 0) {
        return;
    }
    posJoueur.abscisse = nbColonnes - 1;
    posDrapeau.ordonnee = nbLignes - 1;
    mat[posDrapeau.ordonnee][posDrapeau.abscisse] = params.symboleDrapeau;
    mat[posJoueur.ordonnee][posJoueur.abscisse] = params.symboleJoueur;
}

bool memePosition (const position & a, const position & b) {
    return a.abscisse == b.abscisse && a.ordonnee == b.ordonnee;
}

bool estNuit (unsigned nbTours) {
    return (nbTours / kDureeCycle) % 2 == 1;
}

// [IA] met une lettre en minuscule
static char enMinuscule (char lettre) {
    return static_cast<char>(tolower(static_cast<unsigned char>(lettre)));
}

// [IA] renvoie le teleporteur suivant (dans l'ordre de lecture de la grille)
static position teleporteurSuivant (const matrice2D & grille, const position & actuel) {
    vector<position> liste;
    unsigned indiceActuel = 0;
    for (unsigned i = 0; i < grille.size(); i = i + 1) {
        for (unsigned j = 0; j < grille[i].size(); j = j + 1) {
            if (grille[i][j] == kTeleporteur) {
                if (memePosition({j, i}, actuel)) {
                    indiceActuel = liste.size();
                }
                liste.push_back({j, i});
            }
        }
    }
    return liste[(indiceActuel + 1) % liste.size()];
}

bool moveToken (carte & laCarte, joueur & leJoueur, char deplacement,
                const commandes & touches, bool nuit) {
    char touche = enMinuscule(deplacement);
    int lig = leJoueur.pos.ordonnee;
    int col = leJoueur.pos.abscisse;
    if (touche == touches.haut) lig = lig - 1;
    else if (touche == touches.bas) lig = lig + 1;
    else if (touche == touches.gauche) col = col - 1;
    else if (touche == touches.droite) col = col + 1;
    else return false;

    if (lig < 0 || lig >= static_cast<int>(laCarte.grille.size())
        || col < 0 || col >= static_cast<int>(laCarte.grille[0].size())) {
        return false;
    }
    char & cible = laCarte.grille[lig][col];
    if (cible == kMur || (cible == kPorte && leJoueur.nbCles == 0)) {
        return false;
    }

    leJoueur.pos = {static_cast<unsigned>(col), static_cast<unsigned>(lig)};
    leJoueur.nbCoups = leJoueur.nbCoups + 1;

    if (cible == kPorte) {
        leJoueur.nbCles = leJoueur.nbCles - 1;
        cible = kVide;
    }
    else if (cible == kCle) {
        leJoueur.nbCles = leJoueur.nbCles + 1;
        cible = kVide;
    }
    else if (cible == kBonus) {
        leJoueur.nbBonus = leJoueur.nbBonus + 1;
        // on ne descend jamais sous zero
        leJoueur.nbCoups = leJoueur.nbCoups > kGainBonus ? leJoueur.nbCoups - kGainBonus : 0;
        cible = kVide;
    }
    else if (cible == kTeleporteur && !nuit) {
        leJoueur.pos = teleporteurSuivant(laCarte.grille, leJoueur.pos);
    }
    return true;
}

bool verifierContact (joueur & leJoueur, const vector<position> & gardes) {
    for (unsigned i = 0; i < gardes.size(); i = i + 1) {
        if (memePosition(leJoueur.pos, gardes[i])) {
            leJoueur.nbCoups = leJoueur.nbCoups + kPenaliteGarde;
            leJoueur.nbContacts = leJoueur.nbContacts + 1;
            leJoueur.pos = leJoueur.depart;
            return true;
        }
    }
    return false;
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
        supprimerBOM(ligneCourante); // [IA]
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

// [IA] un symbole doit etre affichable et different de ceux du jeu
static bool symboleValide (char symbole) {
    const string reserves = {kMur, kVide, kGarde, kCle, kPorte, kTeleporteur,
                             kTeleporteurEteint, kBonus, kBrouillard, kSymboleJoueur2};
    return isprint(static_cast<unsigned char>(symbole)) != 0
           && reserves.find(symbole) == string::npos;
}

// [IA] lit les quatre touches d'un joueur
static commandes lireCommandes (const map<string, char> & config, const string & haut,
                                const string & bas, const string & gauche,
                                const string & droite) {
    return {enMinuscule(config.at(haut)), enMinuscule(config.at(bas)),
            enMinuscule(config.at(gauche)), enMinuscule(config.at(droite))};
}

void initParams (parametres & params, const string & nomFichierConfig) {
    params = parametres(); // valeurs par defaut
    const map<string, char> config = chargerConfigYAML(nomFichierConfig, kConfigDefaut);

    commandes lues1 = lireCommandes(config, kCleToucheHaut, kCleToucheBas,
                                    kCleToucheGauche, kCleToucheDroite);
    commandes lues2 = lireCommandes(config, kCleToucheHaut2, kCleToucheBas2,
                                    kCleToucheGauche2, kCleToucheDroite2);
    const string touches = {lues1.haut, lues1.bas, lues1.gauche, lues1.droite,
                            lues2.haut, lues2.bas, lues2.gauche, lues2.droite};
    if (touchesValides(touches)) { // les 8 touches doivent etre differentes
        params.touchesJoueur1 = lues1;
        params.touchesJoueur2 = lues2;
    }
    else {
        cout << "Touches incorrectes dans " << nomFichierConfig
             << " : touches par defaut utilisees." << endl;
    }

    char symboleLu  = config.at(kCleSymboleJoueur);
    char drapeauLu  = config.at(kCleSymboleDrapeau);
    if (symboleValide(symboleLu) && symboleValide(drapeauLu) && symboleLu != drapeauLu) {
        params.symboleJoueur  = symboleLu;
        params.symboleDrapeau = drapeauLu;
    }
    else {
        cout << "Symboles incorrects dans " << nomFichierConfig
             << " : symboles par defaut utilises." << endl;
    }
}
