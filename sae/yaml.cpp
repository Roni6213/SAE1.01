/**
 * @file yaml.cpp
 * @brief Petites fonctions communes a la lecture des fichiers YAML
 *
 * SOURCE : code ecrit par une IA (Claude, Anthropic).
 */
#include "yaml.h"
#include "constantes.h"
using namespace std;

static const string kEspacesBlancs = " \t\r";
static const string kChiffres      = "0123456789";

string nettoyer (const string & texte) {
    size_t debut = texte.find_first_not_of(kEspacesBlancs);
    if (debut == string::npos) {
        return "";
    }
    size_t fin = texte.find_last_not_of(kEspacesBlancs);
    return texte.substr(debut, fin - debut + 1);
}

bool estNombre (const string & texte) {
    return !texte.empty() && texte.size() <= kNbChiffresMax
           && texte.find_first_not_of(kChiffres) == string::npos;
}

void supprimerRetourChariot (string & texte) {
    if (!texte.empty() && texte.back() == kRetourChariot) {
        texte.pop_back();
    }
}

// [IA]
void supprimerBOM (string & texte) {
    if (texte.compare(0, kBOM.size(), kBOM) == 0) {
        texte.erase(0, kBOM.size());
    }
}
