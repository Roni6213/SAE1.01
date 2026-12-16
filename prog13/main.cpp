#include <iostream>
#include <map>
#include <string>
#include <vector>

using namespace std;

void insertIfNotExists(map<string, char> & maMap,
                       const string & cle,
                       char valeur) {
    if (maMap.find(cle) == maMap.end()) {
        maMap[cle] = valeur;
    }
}

template <typename T, typename U>
void afficheMap(const map<T, U> & maMap) {
    for (const pair<const T, U> & paire : maMap) {
        cout << paire.first << " : " << paire.second << endl;
    }
}

int main() {
    map<string, char> config;

    config["toucheHaut"] = 'z';
    config["toucheBas"] = 's';
    config.insert({"toucheGauche", 'a'});
    config.insert(make_pair("toucheDroite", 'e'));

    insertIfNotExists(config, "toucheHaut", 'w');
    insertIfNotExists(config, "symboleJoueur", 'X');

    afficheMap(config);

    return 0;
}