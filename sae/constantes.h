/**
 * @file constantes.h
 * @brief Toutes les constantes du jeu Capture The Flag
 *
 * SOURCE : code de l'equipe, modifie par une IA (Claude, Anthropic).
 * Les ajouts de l'IA sont signales par [IA].
 */
#ifndef CONSTANTES_H
#define CONSTANTES_H

#include <map>
#include <string>
using namespace std;

// ---------- Couleurs VT100 ----------
const unsigned KReset   (0);
const unsigned KNoir    (30);
const unsigned KRouge   (31);
const unsigned KVert    (32);
const unsigned KJaune   (33);
const unsigned KBleu    (34);
const unsigned KMagenta (35);
const unsigned KCyan    (36);
// [IA] sequences VT100, auparavant en dur dans affichage.cpp
const string kEffacerEcran = "\033[H\033[2J";
const string kDebutCouleur = "\033[";
const char   kFinCouleur   = 'm';

// ---------- Symboles de la grille ----------
const char kSymboleJoueur1 = 'X';
const char kSymboleArrivee = 'O';
const char kMur            = '#';
const char kVide           = ' ';

// ---------- Touches par défaut ----------
const char kToucheHautDefaut   = 'z';
const char kToucheBasDefaut    = 's';
const char kToucheGaucheDefaut = 'a';
const char kToucheDroiteDefaut = 'e';
// [IA] lettres que config.yaml a le droit d'associer a un deplacement
const string kSaisieAutorisee = "abcdefghijklmnopqrstuvwxyz";
const char kCtrlC     = 3; ///< [IA] caractere envoye par Ctrl+C
const char kFinSaisie = 0; ///< [IA] renvoye par getch quand il faut arreter

// ---------- Clés du fichier config.yaml ----------
const string kCleToucheHaut     = "toucheHaut";
const string kCleToucheBas      = "toucheBas";
const string kCleToucheGauche   = "toucheGauche";
const string kCleToucheDroite   = "toucheDroite";
const string kCleSymboleJoueur  = "symboleJoueur";
const string kCleSymboleDrapeau = "symboleDrapeau";

const map<string, char> kConfigDefaut = {
    {kCleToucheHaut,     kToucheHautDefaut},
    {kCleToucheBas,      kToucheBasDefaut},
    {kCleToucheGauche,   kToucheGaucheDefaut},
    {kCleToucheDroite,   kToucheDroiteDefaut},
    {kCleSymboleJoueur,  kSymboleJoueur1},
    {kCleSymboleDrapeau, kSymboleArrivee}
};

// ---------- Clés d'un fichier de niveau ----------
const string kCleNbLignes   = "nbLignes";
const string kCleNbColonnes = "nbColonnes";
const string kCleJoueur     = "joueur";
const string kCleDrapeau    = "drapeau";
const string kCleOrdonnee   = "ordonnee";
const string kCleAbscisse   = "abscisse";
const string kCleGrille     = "grille";

// ---------- Clés du fichier scores.yaml ----------
const string kCleScores  = "scores";
const string kClePseudo  = "pseudo";
const string kCleNbCoups = "nbCoups";
const string kCleNiveau  = "niveau";

// ---------- Fichiers ----------
const string kFichierConfig = "config.yaml";
const string kFichierScores = "scores.yaml";
const string kNomAleatoire  = "Aleatoire"; // [IA] nom du niveau dans les scores

// ---------- Caractères et nombres utilisés dans les .cpp ----------
const char kSeparateur     = ':';
const char kEspace         = ' ';
const char kTiret          = '-';
const char kRetourChariot  = '\r';
const char kBordureH       = '-';
const char kBordureV       = '|';
const unsigned kIndentationGrille = 2;  // espaces avant chaque ligne de grille
const unsigned kNbChiffresMax     = 9;  // taille max d'un nombre lu ([IA] : 9 au lieu de 4, trop court pour les scores)
const unsigned kNbMaxScores       = 10; // taille du classement
const unsigned kTailleMin         = 5;  // taille minimale d'un labyrinthe
const unsigned kTailleMax         = 99; // [IA] au-dela, la recursion peut deborder de la pile
const unsigned kNbCoupMax         = 65535; // [IA] plus grande valeur d'un ushort
const int      kPasCreusage       = 2;  // on creuse de 2 cases en 2 cases
const int      kDebutLaby         = 1;  // première case creusée
const unsigned kNbDirections      = 4;

// ---------- Menu ----------
const unsigned kChoixAleatoire = 1;
const unsigned kChoixFichier   = 2;
const unsigned kChoixTop10     = 3;
const unsigned kChoixQuitter   = 4;

#endif // CONSTANTES_H
