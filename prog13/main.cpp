/**
 * @file main.cpp
 * @brief TP R1.01 Prog#13, exercice 1 : tableaux associatifs (map)
 *
 * SOURCE : code ecrit par une IA (Claude, Anthropic) a partir de l'enonce du TP.
 */
#include <fstream>
#include <iostream>
#include <map>
#include <string>
using namespace std;

const char   kSeparateur        = ':';
const string kEspaces           = " \t\r"; // \r : fichiers crees sous Windows
const string kFichierConfig     = "config.yaml";
const string kFichierInexistant = "inexistant.yaml";

// Question 2 : ajoute le couple seulement si la cle n'existe pas encore.
// On utilise find et pas maMap[cle], car [] creerait la cle.
void insertIfNotExists (map<string, char> & maMap,
                        const string & cle,
                        char valeur) {
    if (maMap.find(cle) == maMap.end()) {
        maMap[cle] = valeur;
    }
}

// Questions 1 et 2 : une map est toujours parcourue dans l'ordre de ses cles.
template <typename T, typename U>
void afficheMap (const map<T, U> & maMap) {
    for (const pair<const T, U> & paire : maMap) {
        cout << paire.first << " : " << paire.second << endl;
    }
}

// Enleve les espaces au debut et a la fin d'un texte.
string nettoyer (const string & texte) {
    size_t debut = texte.find_first_not_of(kEspaces);
    if (debut == string::npos) {
        return ""; // texte vide, ou compose uniquement d'espaces
    }
    size_t fin = texte.find_last_not_of(kEspaces);
    return texte.substr(debut, fin - debut + 1);
}

// Question 3 : lit un fichier contenant une paire "cle: valeur" par ligne.
map<string, char> chargerConfigYAML (const string & nomFichier,
                                     const map<string, char> & configDefaut) {
    ifstream ifs(nomFichier);
    if (!ifs.is_open()) {
        return configDefaut;
    }

    // On part des valeurs par defaut : une cle absente du fichier la conserve.
    map<string, char> config = configDefaut;
    string ligneCourante;
    while (getline(ifs, ligneCourante)) {
        size_t posSeparateur = ligneCourante.find(kSeparateur);
        if (posSeparateur != string::npos) {
            string cle = nettoyer(ligneCourante.substr(0, posSeparateur));
            string valeur = nettoyer(ligneCourante.substr(posSeparateur + 1));
            if (!cle.empty() && !valeur.empty()) {
                config[cle] = valeur[0];
            }
        }
    }
    return config;
}

int main () {
    // Question 1
    map<string, char> config;
    config["toucheHaut"] = 'z';
    config["toucheBas"] = 's';
    config.insert({"toucheGauche", 'a'});
    config.insert({"toucheDroite", 'e'});
    cout << "--- Question 1 ---" << endl;
    afficheMap(config);

    // Question 2
    map<string, char> configCompletee = config;
    insertIfNotExists(configCompletee, "toucheHaut", 'w');    // ignore : existe deja
    insertIfNotExists(configCompletee, "symboleJoueur", 'X'); // ajoute
    cout << "--- Question 2 ---" << endl;
    afficheMap(configCompletee);

    // Question 3
    cout << "--- Question 3 : " << kFichierConfig << " ---" << endl;
    afficheMap(chargerConfigYAML(kFichierConfig, config));
    cout << "--- Question 3 : " << kFichierInexistant << " ---" << endl;
    afficheMap(chargerConfigYAML(kFichierInexistant, config));

    return 0;
}
