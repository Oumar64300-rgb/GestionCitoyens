#ifndef __PROJET__
#define __PROJET__

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>
#include <conio.h>

#define NB_MAX 50000

typedef struct filiation {
    char mere[20];
    char pere[20];
} filiation;

typedef struct Date {
    int jour;
    int mois;
    int annee;
} Date;

typedef struct residence {
    char commune[20];
    char quartier[20];
    int  rue;           // numero de rue, saisi avec strtol
} residence;

typedef struct citoyen {
    int       enregistrement;    // identifiant unique du citoyen
    char      nom[20];
    char      prenom[20];
    char      sexe;              // 'M' ou 'F'
    int       situation;         // 1 marie, 2 celibataire, 3 veuf, 4 divorce
    Date      naissance;
    char      lieu_naissance[50];
    filiation parent;
    char      profession[50];
    residence adresse;
} citoyen;

extern citoyen *tab;  // defini dans GestionCitoyen.c
extern int      nbCitoyens;  // nombre de citoyens enregistres
extern char     identifiant[50];  // identifiant de l'admin
extern char     mot_passe[20];  // mot de passe de l'admin

void  viderTampon(void);  // fonctions utilitaires
int   calculerAge(int jour, int mois, int annee);
char *getSituation(int s);
int   enregist_existe(int ID);
void  masquer_chaine(char *str);

void presentation(void);  // accueil et connexion
void information_user(void);
int  authentification(void);

void ajouterCitoyen(void);  // menus 1 a 12
void afficherTout(void);
int  rechercherCitoyen(void);
void trierAlphabetique(void);
void statistiquesAge(void);
void listeCouple(void);
void listeCelibataires(void);
void listeVeufs(void);
void listeParProfession(void);
void listeImposables(void);
void modifierCitoyen(void);
void supprimerCitoyen(void);

void menu(void);  // menu principal

#endif // __PROJET__
