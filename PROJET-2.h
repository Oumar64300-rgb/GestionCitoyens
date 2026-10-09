
#ifndef __PROJET__
#define __PROJET__

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>
#include <conio.h>

#define NB_MAX 50000

/* ─────────────────────────────────────────────
   STRUCTURES
   ───────────────────────────────────────────── */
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
    int  rue;           /* saisir avec strtol, pas scanf %s */
} residence;

typedef struct citoyen {
    int       enregistrement;    /* identifiant unique          */
    char      nom[20];
    char      prenom[20];
    char      sexe;              /* 'M' ou 'F'                 */
    int       situation;         /* 1:Marie 2:Celib 3:Veuf 4:Div */
    Date      naissance;
    char      lieu_naissance[50];
    filiation parent;
    char      profession[50];
    residence adresse;
} citoyen;

                       
   //VARIABLES GLOBALES
   
extern citoyen *tab;
extern int      nbCitoyens;
extern char     identifiant[50];
extern char     mot_passe[20];


   //PROTOTYPES UTILITAIRES
   
void  viderTampon(void);
int   calculerAge(int jour, int mois, int annee);
char *getSituation(int s);
int   enregist_existe(int ID);
void  masquer_chaine(char *str);


   //PROTOTYPES PRÉSENTATION & AUTH
   
void presentation(void);
void information_user(void);
int  authentification(void);


   //PROTOTYPES MENUS 1-12
   
void ajouterCitoyen(void);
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


   //PROTOTYPE MENU PRINCIPAL
   
void menu(void);

#endif /* __PROJET__ */
