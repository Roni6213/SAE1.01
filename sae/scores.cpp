/**
 * @file scores.cpp
 * @brief Sauvegarde et chargement du classement Top 10 (YAML)
 *
 * SOURCE : code de l'equipe, modifie par une IA (Claude, Anthropic).
 * Les parties ecrites ou corrigees par l'IA sont signalees par [IA].
 */
#include <fstream>
#include "scores.h"
#include "yaml.h"
using namespace std;

// [IA] tri par selection de l'equipe, mis dans une fonction pour servir
// aussi au chargement (le fichier a pu etre modifie a la main)
static void trierEtLimiter (vector<score> & listeScores) {
    for (unsigned i = 0; i < listeScores.size(); i = i + 1) {
        unsigned indiceMin = i;
        for (unsigned j = i + 1; j < listeScores.size(); j = j + 1) {
            if (listeScores[j].nbCoups < listeScores[indiceMin].nbCoups) {
                indiceMin = j;
            }
        }
        score echange = listeScores[i];
        listeScores[i] = listeScores[indiceMin];
        listeScores[indiceMin] = echange;
    }

    if (listeScores.size() > kNbMaxScores) {
        listeScores.resize(kNbMaxScores);
    }
}

vector<score> chargerScores (const string & nomFichier) {
    vector<score> resultat;
    ifstream ifs(nomFichier);
    if (!ifs.is_open()) {
        return resultat;
    }

    const score scoreVide = {"", 0, ""};
    score courant = scoreVide;
    bool nbCoupsLu = false;
    string ligneCourante;
    while (getline(ifs, ligneCourante)) {
        supprimerBOM(ligneCourante); // [IA]
        size_t posSep = ligneCourante.find(kSeparateur);
        if (posSep != string::npos) {
            string cle = nettoyer(ligneCourante.substr(0, posSep));
            string valeur = nettoyer(ligneCourante.substr(posSep + 1));

            // "- " marque le debut d'un nouveau score
            if (cle.size() > 0 && cle[0] == kTiret) {
                cle = nettoyer(cle.substr(1));
                courant = scoreVide; // [IA] on oublie le score precedent
                nbCoupsLu = false;
            }

            if (cle == kClePseudo) {
                courant.pseudo = valeur;
            }
            else if (cle == kCleNbCoups && estNombre(valeur)) {
                courant.nbCoups = stoi(valeur);
                nbCoupsLu = true;
            }
            else if (cle == kCleNiveau && nbCoupsLu) { // [IA] score incomplet ignore
                courant.niveau = valeur;
                resultat.push_back(courant); // niveau est le dernier champ
            }
        }
    }
    trierEtLimiter(resultat);
    return resultat;
}

void ajouterScore (vector<score> & listeScores, const score & nouveauScore) {
    listeScores.push_back(nouveauScore);
    trierEtLimiter(listeScores);
}

bool sauvegarderScores (const string & nomFichier, const vector<score> & listeScores) {
    ofstream ofs(nomFichier);
    if (!ofs.is_open()) {
        return false;
    }

    ofs << kCleScores << kSeparateur << endl;
    for (unsigned i = 0; i < listeScores.size(); i = i + 1) {
        ofs << string(kIndentationListe, kEspace) << kTiret << kEspace << kClePseudo << kSeparateur << kEspace
            << listeScores[i].pseudo << endl;
        ofs << string(kIndentationChamp, kEspace) << kCleNbCoups << kSeparateur << kEspace
            << listeScores[i].nbCoups << endl;
        ofs << string(kIndentationChamp, kEspace) << kCleNiveau << kSeparateur << kEspace
            << listeScores[i].niveau << endl;
    }
    return ofs.good(); // [IA] false aussi si l'ecriture a echoue (disque plein)
}
