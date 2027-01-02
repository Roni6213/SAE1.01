/**
 * @file constantes.h
 * @brief Toutes les constantes du jeu Capture The Flag
 *
 * SOURCE : code de l'equipe, modifie par une IA (Claude, Anthropic).
 * [IA] Version finale : fichier largement reecrit par l'IA.
 */
#ifndef CONSTANTES_H
#define CONSTANTES_H

#include <map>
#include <string>
#include <vector>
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
const string kEffacerEcran = "\033[H\033[2J";
const string kDebutCouleur = "\033[";
const char   kFinCouleur   = 'm';

/// couleurs proposees pour les murs, et leurs noms (meme ordre)
const vector<unsigned> kCouleursMur = {KReset, KRouge, KVert, KJaune, KBleu, KMagenta, KCyan};
const vector<string> kNomsCouleurs  = {"blanc", "rouge", "vert", "jaune", "bleu", "magenta", "cyan"};

// ---------- Symboles de la grille ----------
const char kSymboleJoueur1    = 'X';
const char kSymboleJoueur2    = 'Y';
const char kSymboleArrivee    = 'O';
const char kMur               = '#';
const char kVide              = ' ';
const char kGarde             = 'M';
const char kCle               = 'K';
const char kPorte             = 'D';
const char kTeleporteur       = 'T';
const char kTeleporteurEteint = 't';
const char kBonus             = 'B';
const char kBrouillard        = '.';

// ---------- Touches ----------
const char kToucheHautDefaut    = 'z';
const char kToucheBasDefaut     = 's';
const char kToucheGaucheDefaut  = 'a';
const char kToucheDroiteDefaut  = 'e';
const char kToucheHaut2Defaut   = 'i';
const char kToucheBas2Defaut    = 'k';
const char kToucheGauche2Defaut = 'j';
const char kToucheDroite2Defaut = 'l';
const string kSaisieAutorisee   = "abcdefghijklmnopqrstuvwxyz";
const char kCtrlC           = 3;
const char kEchap           = 27;
const char kSequenceCrochet = '[';
const char kSequenceO       = 'O';
const char kFinSequenceMin  = '@';
const char kFinSequenceMax  = '~';
const unsigned kDelaiSequence = 1;   ///< en dixiemes de seconde
const char kFinSaisie       = 0;
const int  kPrefixeSpecial1 = 0;     ///< fleches et touches F sous Windows
const int  kPrefixeSpecial2 = 224;

// ---------- Cles du fichier config.yaml ----------
const string kCleToucheHaut     = "toucheHaut";
const string kCleToucheBas      = "toucheBas";
const string kCleToucheGauche   = "toucheGauche";
const string kCleToucheDroite   = "toucheDroite";
const string kCleToucheHaut2    = "toucheHaut2";
const string kCleToucheBas2     = "toucheBas2";
const string kCleToucheGauche2  = "toucheGauche2";
const string kCleToucheDroite2  = "toucheDroite2";
const string kCleSymboleJoueur  = "symboleJoueur";
const string kCleSymboleDrapeau = "symboleDrapeau";

const map<string, char> kConfigDefaut = {
    {kCleToucheHaut,     kToucheHautDefaut},
    {kCleToucheBas,      kToucheBasDefaut},
    {kCleToucheGauche,   kToucheGaucheDefaut},
    {kCleToucheDroite,   kToucheDroiteDefaut},
    {kCleToucheHaut2,    kToucheHaut2Defaut},
    {kCleToucheBas2,     kToucheBas2Defaut},
    {kCleToucheGauche2,  kToucheGauche2Defaut},
    {kCleToucheDroite2,  kToucheDroite2Defaut},
    {kCleSymboleJoueur,  kSymboleJoueur1},
    {kCleSymboleDrapeau, kSymboleArrivee}
};

// ---------- Cles d'un fichier de niveau ----------
const string kCleNbLignes   = "nbLignes";
const string kCleNbColonnes = "nbColonnes";
const string kCleJoueur     = "joueur";
const string kCleJoueur2    = "joueur2";
const string kCleDrapeau    = "drapeau";
const string kCleOrdonnee   = "ordonnee";
const string kCleAbscisse   = "abscisse";
const string kCleGrille     = "grille";

// ---------- Cles du fichier scores.yaml ----------
const string kCleScores  = "scores";
const string kClePseudo  = "pseudo";
const string kCleNbCoups = "nbCoups";
const string kCleNiveau  = "niveau";

// ---------- Fichiers ----------
const string kFichierConfig = "config.yaml";
const string kFichierScores = "scores.yaml";
const string kFichierRegles = "regles.txt";
const string kDossierParent = "../";
const unsigned kNbRemontees = 4; ///< nombre de dossiers parents explores
const vector<string> kNiveauxCampagne = {
    "niveaux/niveau1.yaml", "niveaux/niveau2.yaml", "niveaux/niveau3.yaml",
    "niveaux/niveau4.yaml", "niveaux/niveau5.yaml"
};
const string kNomAleatoire = "Aleatoire";
const string kNomCampagne  = "Campagne";

// ---------- Lecture des fichiers et affichage ----------
const char kSeparateur    = ':';
const char kEspace        = ' ';
const char kTiret         = '-';
const char kRetourChariot = '\r';
const string kBOM         = "\xEF\xBB\xBF";
const char kBordureH      = '-';
const char kBordureV      = '|';
const string kDecoration  = "=====";
const unsigned kIndentationGrille = 2;
const unsigned kIndentationListe  = 2;
const unsigned kIndentationChamp  = 4;
const unsigned kNbChiffresMax     = 9;

// ---------- Labyrinthe ----------
const unsigned kTailleMin       = 5;
const unsigned kTailleMax       = 99;
const int      kPasCreusage     = 2; ///< on creuse de 2 cases en 2 cases
const int      kEpaisseurBordure = 1;
const int      kDebutLaby       = 1;
const unsigned kNbDirections    = 4;
const int kDecalageLigne[kNbDirections]   = {-1, 0, 1, 0};
const int kDecalageColonne[kNbDirections] = {0, 1, 0, -1};
const int kInaccessible = -1;

// ---------- Regles du jeu ----------
const unsigned kNbMaxScores         = 10;
const unsigned kDureeCycle          = 10; ///< tours entre jour et nuit
const int      kRayonJour           = 3;
const int      kRayonNuit           = 1;
const int      kRayonGarde          = 4;
const unsigned kPenaliteGarde       = 5;
const unsigned kGainBonus           = 5;
const unsigned kNbGardesAleatoire   = 3;
const unsigned kNbBonusAleatoire    = 3;
const unsigned kNbTeleportAleatoire = 2;
const int      kDistanceMinDepart   = 6; ///< aucun objet plus pres d'un depart

// ---------- Menu ----------
const unsigned kChoixAleatoire = 1;
const unsigned kChoixFichier   = 2;
const unsigned kChoixCampagne  = 3;
const unsigned kChoixTop10     = 4;
const unsigned kChoixRegles    = 5;
const unsigned kChoixCouleur   = 6;
const unsigned kChoixQuitter   = 7;
const unsigned kUnJoueur       = 1;
const unsigned kDeuxJoueurs    = 2;

#endif // CONSTANTES_H
