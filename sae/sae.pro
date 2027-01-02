# SOURCE : fichier ecrit par une IA (Claude, Anthropic)
TEMPLATE = app
CONFIG += console c++17
CONFIG -= app_bundle
CONFIG -= qt

QMAKE_CXXFLAGS += -Wall -Wextra -pedantic

SOURCES += \
        affichage.cpp \
        jeu.cpp \
        labyrinthe.cpp \
        main.cpp \
        scores.cpp \
        yaml.cpp

HEADERS += \
        affichage.h \
        constantes.h \
        jeu.h \
        labyrinthe.h \
        scores.h \
        type.h \
        yaml.h

DISTFILES += \
        config.yaml \
        niveaux/niveau1.yaml
