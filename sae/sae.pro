# SOURCE : fichier ecrit par une IA (Claude, Anthropic)
TEMPLATE = app
CONFIG += console c++17
CONFIG -= app_bundle
CONFIG -= qt

QMAKE_CXXFLAGS += -Wall -Wextra -pedantic

SOURCES += affichage.cpp chemin.cpp jeu.cpp labyrinthe.cpp main.cpp \
           menu.cpp partie.cpp scores.cpp yaml.cpp

HEADERS += affichage.h chemin.h constantes.h jeu.h labyrinthe.h menu.h \
           partie.h scores.h type.h yaml.h

DISTFILES += config.yaml regles.txt Doxyfile niveaux/niveau1.yaml \
             niveaux/niveau2.yaml niveaux/niveau3.yaml \
             niveaux/niveau4.yaml niveaux/niveau5.yaml
