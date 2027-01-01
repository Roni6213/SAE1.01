/**
 * @file scores.cpp
 * @brief Sauvegarde et chargement du classement Top 10 (YAML)
 */
#include <fstream>
#include "scores.h"
#include "yaml.h"
using namespace std;

vector<score> chargerScores (const string & nomFichier) {
    vector<score> resultat;
    ifstream ifs(nomFichier);
    if (!ifs.is_open()) {
        return resultat;
    }

    score courant;
    courant.nbCoups = 0;
    string ligneCourante;
    while (getline(ifs, ligneCourante)) {
        size_t posSep = ligneCourante.find(kSeparateur);
        if (posSep != string::npos) {
            string cle = nettoyer(ligneCourante.substr(0, posSep));
            string valeur = nettoyer(ligneCourante.substr(posSep + 1));

            // la clé peut commencer par "- " (début d'un élément de liste)
            if (cle.size() > 0 && cle[0] == kTiret) {
                cle = nettoyer(cle.substr(1));
            }

            if (cle == kClePseudo) {
                courant.pseudo = valeur;
            }
            else if (cle == kCleNbCoups && estNombre(valeur)) {
                courant.nbCoups = stoi(valeur);
            }
            else if (cle == kCleNiveau) {
                courant.niveau = valeur;
                resultat.push_back(courant); // niveau est le dernier champ
            }
        }
    }
    return resultat;
}

void ajouterScore (vector<score> & listeScores, const score & nouveauScore) {
    listeScores.push_back(nouveauScore);

    // tri par sélection : plus petit nombre de coups en premier
    for (unsigned i = 0; i < listeScores.size(); i = i + 1) {
        unsigned indiceMin = i;
        for (unsigned j = i + 1; j < listeScores.size(); j = j + 1) {
            if (listeScores[j].nbCoups < listeScores[indiceMin].nbCoups) {
                indiceMin = j;
            }
        }
        score temp = listeScores[i];
        listeScores[i] = listeScores[indiceMin];
        listeScores[indiceMin] = temp;
    }

    if (listeScores.size() > kNbMaxScores) {
        listeScores.resize(kNbMaxScores);
    }
}

bool sauvegarderScores (const string & nomFichier, const vector<score> & listeScores) {
    ofstream ofs(nomFichier);
    if (!ofs.is_open()) {
        return false;
    }

    ofs << kCleScores << kSeparateur << endl;
    for (unsigned i = 0; i < listeScores.size(); i = i + 1) {
        ofs << "  " << kTiret << kEspace << kClePseudo << kSeparateur << kEspace
            << listeScores[i].pseudo << endl;
        ofs << "    " << kCleNbCoups << kSeparateur << kEspace
            << listeScores[i].nbCoups << endl;
        ofs << "    " << kCleNiveau << kSeparateur << kEspace
            << listeScores[i].niveau << endl;
    }
    return true;
}
