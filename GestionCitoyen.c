#include "PROJET.h"

int      nbCitoyens = 0;  // nombre de citoyens enregistres
citoyen *tab;  // tableau des citoyens, alloue dans main
char     identifiant[50];  // identifiant de l'admin
char     mot_passe[20];  // mot de passe de l'admin

void viderTampon()  // vide le reste de la ligne apres un scanf
{
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

int calculerAge(int jour, int mois, int annee)  // age en annees pleines
{
    time_t t = time(NULL);
    struct tm *auj = localtime(&t);
    int age = (auj->tm_year + 1900) - annee;
    if (mois > auj->tm_mon + 1) age--;
    else if (mois == auj->tm_mon + 1 && jour > auj->tm_mday) age--;
    return age;
}

char* getSituation(int s)  // code de situation -> texte
{
    switch (s)
    {
        case 1: return "Marie(e)";
        case 2: return "Celibataire";
        case 3: return "Veuf(ve)";
        case 4: return "Divorce(e)";
        default: return "Inconnu";
    }
}

int enregist_existe(int ID)  // renvoie 1 si le numero est deja pris
{
    for (int i = 0; i < nbCitoyens; i++)
        if (tab[i].enregistrement == ID) return 1;
    return 0;
}

void masquer_chaine(char *str)  // remplace chaque lettre par un X
{
    int longueur = strlen(str);

    for (int i = 0; i < longueur; i++) {
        if (str[i] != ' ') { // on garde les espaces tels quels
            str[i] = 'X';
        }
    }
}

void presentation()  // ecran d'accueil
{
    system("cls");
    printf("\n\t\t\t\t\t========================================================\n");
    printf("\t\t\t\t\t   SYSTEME DE GESTION DES CITOYENS D'UNE COMMUNE       \n");
    printf("\t\t\t\t\t========================================================\n");
    printf("\n\t\t\t\t\tDescription : Enregistrement, tri, modification,\n");
    printf("\t\t\t\t\tsuppression et gestion fiscale des citoyens.\n");
    printf("\n\t\t\t\t\tAuteur : ALPHA OUMAR BAH\n");
    printf("\n\t\t\t\t\t========================================================\n");
    printf("\n\n\t\t\t\t\tTapez sur une touche pour continuer...\n");
    getch();
    system("cls");
}

void information_user()  // l'admin choisit son identifiant et son mot de passe
{
    system("cls");
    printf("\n\t\t\t\t\t========================================================\n");
    printf("\t\t\t\t\t              CONFIGURATION DE BASE                 \n");
    printf("\t\t\t\t\t========================================================\n");
    printf("\n\t\t\t\t\tInformations de l'administrateur :\n");
    printf("\n\t\t\t\t\tNom d'utilisateur : ");
    scanf("%49s", identifiant); viderTampon();
    printf("\t\t\t\t\tMot de passe      : ");
    scanf("%19s", mot_passe); viderTampon();
    printf("\n\t\t\t\t\tInformations enregistrees. Veuillez vous connecter.\n");
    printf("\n\n\t\t\t\t\tTapez sur une touche pour continuer...\n");
    getch();
    system("cls");
}

int authentification()  // 3 essais maximum
{
    char id[50], mdp[20];
    int essais = 3;

    while (essais > 0)
    {
        system("cls");
        printf("\n\t\t\t\t\t========================================================\n");
        printf("\t\t\t\t\t                    CONNEXION                       \n");
        printf("\t\t\t\t\t========================================================\n");
        printf("\n\t\t\t\t\tEssais restants   : %d\n", essais);
        printf("\n\t\t\t\t\tNom d'utilisateur : ");
        scanf("%49s", id); viderTampon();
        printf("\t\t\t\t\tMot de passe      : ");
        scanf("%19s", mdp); viderTampon();

        if (strcmp(identifiant, id) == 0 && strcmp(mot_passe, mdp) == 0)
        {
            printf("\n\t\t\t\t\t========================================================\n");
            printf("\t\t\t\t\t>>> ACCES AUTORISE ! Bienvenue.\n");
            printf("\t\t\t\t\t========================================================\n");
            printf("\n\n\t\t\t\t\tTapez sur une touche pour continuer...\n");
            getch();
            system("cls");
            return 1;
        }

        essais--;
        printf("\n\t\t\t\t\t>>> ACCES REFUSE. Identifiants incorrects.\n");
        if (essais > 0)
        {
            printf("\n\t\t\t\t\tTapez sur une touche pour reessayer...\n");
            getch();
        }
    }

    system("cls");
    printf("\n\t\t\t\t\t========================================================\n");
    printf("\t\t\t\t\t  ACCES DEFINITIVEMENT REFUSE. Trop de tentatives.     \n");
    printf("\t\t\t\t\t========================================================\n");
    printf("\n\t\t\t\t\tTapez sur une touche pour quitter...\n");
    getch();
    return 0;
}

void ajouterCitoyen()  // menu 1
{
    system("cls");

    if (nbCitoyens >= NB_MAX)
    {
        printf("\n\t\t\t\t\t========================================================\n");
        printf("\t\t\t\t\t  ERREUR : Capacite maximale atteinte (%d).\n", NB_MAX);
        printf("\t\t\t\t\t========================================================\n");
        printf("\n\t\t\t\t\tTapez sur une touche pour continuer...\n");
        getch();
        system("cls"); return;
    }

    printf("\n\t\t\t\t\t========================================================\n");
    printf("\t\t\t\t\t        ENREGISTREMENT D'UN NOUVEAU CITOYEN         \n");
    printf("\t\t\t\t\t========================================================\n\n");

    char buf[20];
    char *endPtr;
    long  val;

    int num_enreg;  // numero unique, on redemande tant qu'il est invalide
    do
    {
        printf("\t\t\t\t\tNumero d'enregistrement (1-999999) : ");
        scanf("%19s", buf); viderTampon();
        val = strtol(buf, &endPtr, 10);
        if (endPtr == buf || *endPtr != '\0' || val < 1 || val > 999999)
        {
            printf("\t\t\t\t\t!! Saisie invalide (1 a 999999), reessayez.\n");
            num_enreg = -1;
        }
        else if (enregist_existe((int)val))
        {
            printf("\t\t\t\t\t!! Numero %ld deja attribue. Choisissez un autre.\n", val);
            num_enreg = -1;
        }
        else
        {
            num_enreg = (int)val;
        }
    } while (num_enreg == -1);
    tab[nbCitoyens].enregistrement = num_enreg;

    printf("\t\t\t\t\tNom                                : ");  // on demande le nom
    scanf("%19s", tab[nbCitoyens].nom); viderTampon();

    printf("\t\t\t\t\tPrenom                             : ");  // on demande le prenom
    scanf("%19s", tab[nbCitoyens].prenom); viderTampon();

    int choix_sexe;  // 1 pour masculin, 2 pour feminin
    do
    {
        printf("\t\t\t\t\tSexe (1:Masculin / 2:Feminin)      : ");
        scanf("%19s", buf); viderTampon();
        val = strtol(buf, &endPtr, 10);
        if (endPtr == buf || *endPtr != '\0' || (val != 1 && val != 2))
        {
            printf("\t\t\t\t\t!! Choix invalide, entrez 1 ou 2.\n");
            choix_sexe = -1;
        }
        else
        {
            choix_sexe = (int)val;
            tab[nbCitoyens].sexe = (choix_sexe == 1) ? 'M' : 'F';
        }
    } while (choix_sexe == -1);

    int choix_sit;  // situation matrimoniale (1 a 4)
    do
    {
        printf("\t\t\t\t\tSituation (1:Marie 2:Celib 3:Veuf 4:Div) : ");
        scanf("%19s", buf); viderTampon();
        val = strtol(buf, &endPtr, 10);
        if (endPtr == buf || *endPtr != '\0' || val < 1 || val > 4)
        {
            printf("\t\t\t\t\t!! Choix invalide (1 a 4), reessayez.\n");
            choix_sit = -1;
        }
        else
        {
            choix_sit = (int)val;
            tab[nbCitoyens].situation = choix_sit;
        }
    } while (choix_sit == -1);

    printf("\t\t\t\t\t-- Date de naissance --\n");  // la date est saisie en trois temps : jour, mois, annee

    int jour_ok;  // jour de naissance
    do
    {
        printf("\t\t\t\t\t  Jour   (1-31)                    : ");
        scanf("%19s", buf); viderTampon();
        val = strtol(buf, &endPtr, 10);
        if (endPtr == buf || *endPtr != '\0' || val < 1 || val > 31)
        {
            printf("\t\t\t\t\t!! Jour invalide (1 a 31), reessayez.\n");
            jour_ok = -1;
        }
        else
        {
            jour_ok = (int)val;
            tab[nbCitoyens].naissance.jour = jour_ok;
        }
    } while (jour_ok == -1);

    int mois_ok;  // mois de naissance
    do
    {
        printf("\t\t\t\t\t  Mois   (1-12)                    : ");
        scanf("%19s", buf); viderTampon();
        val = strtol(buf, &endPtr, 10);
        if (endPtr == buf || *endPtr != '\0' || val < 1 || val > 12)
        {
            printf("\t\t\t\t\t!! Mois invalide (1 a 12), reessayez.\n");
            mois_ok = -1;
        }
        else
        {
            mois_ok = (int)val;
            tab[nbCitoyens].naissance.mois = mois_ok;
        }
    } while (mois_ok == -1);

    int joursMax[] = {0,31,28,31,30,31,30,31,31,30,31,30,31};  // fevrier a 28 jours, les annees bissextiles ne sont pas gerees
    while (tab[nbCitoyens].naissance.jour > joursMax[tab[nbCitoyens].naissance.mois])
    {
        printf("\t\t\t\t\t!! Jour invalide pour ce mois (%d max), reessayez.\n",
               joursMax[tab[nbCitoyens].naissance.mois]);
        do
        {
            printf("\t\t\t\t\t  Jour   (1-31)                    : ");
            scanf("%19s", buf); viderTampon();
            val = strtol(buf, &endPtr, 10);
            if (endPtr == buf || *endPtr != '\0' || val < 1 || val > 31)
            {
                printf("\t\t\t\t\t!! Jour invalide (1 a 31), reessayez.\n");
                jour_ok = -1;
            }
            else
            {
                jour_ok = (int)val;
                tab[nbCitoyens].naissance.jour = jour_ok;
            }
        } while (jour_ok == -1);
    }

    int annee_ok;  // annee de naissance
    do
    {
        printf("\t\t\t\t\t  Annee  (1900-2026)               : ");
        scanf("%19s", buf); viderTampon();
        val = strtol(buf, &endPtr, 10);
        if (endPtr == buf || *endPtr != '\0' || val < 1900 || val > 2026)
        {
            printf("\t\t\t\t\t!! Annee invalide (1900 a 2026), reessayez.\n");
            annee_ok = -1;
        }
        else
        {
            annee_ok = (int)val;
            tab[nbCitoyens].naissance.annee = annee_ok;
        }
    } while (annee_ok == -1);

    printf("\t\t\t\t\tLieu de naissance                  : ");  // lieu de naissance
    scanf("%49s", tab[nbCitoyens].lieu_naissance); viderTampon();

    printf("\t\t\t\t\tNom du pere                        : ");  // on demande les parents
    scanf("%19s", tab[nbCitoyens].parent.pere); viderTampon();

    printf("\t\t\t\t\tNom de la mere                     : ");
    scanf("%19s", tab[nbCitoyens].parent.mere); viderTampon();

    printf("\t\t\t\t\tProfession                         : ");  // profession du citoyen
    scanf("%49s", tab[nbCitoyens].profession); viderTampon();

    printf("\t\t\t\t\t-- Adresse --\n");  // adresse de residence

    printf("\t\t\t\t\t  Commune                          : ");
    scanf("%19s", tab[nbCitoyens].adresse.commune); viderTampon();

    printf("\t\t\t\t\t  Quartier                         : ");
    scanf("%19s", tab[nbCitoyens].adresse.quartier); viderTampon();

    int rue_ok;
    do
    {
        printf("\t\t\t\t\t  Numero de rue (1-9999)          : ");
        scanf("%19s", buf); viderTampon();
        val = strtol(buf, &endPtr, 10);
        if (endPtr == buf || *endPtr != '\0' || val < 1 || val > 9999)
        {
            printf("\t\t\t\t\t!! Numero invalide (1 a 9999), reessayez.\n");
            rue_ok = -1;
        }
        else
        {
            rue_ok = (int)val;
            tab[nbCitoyens].adresse.rue = rue_ok;
        }
    } while (rue_ok == -1);

    nbCitoyens++;  // le citoyen est enregistre, l'effectif augmente
    printf("\n\t\t\t\t\t========================================================\n");
    printf("\t\t\t\t\t  Citoyen enregistre ! Effectif actuel : %d\n", nbCitoyens);
    printf("\t\t\t\t\t========================================================\n");
    printf("\n\t\t\t\t\tTapez sur une touche pour continuer...\n");
    getch();
    system("cls");
}

void afficherTout()  // menu 2, infos sensibles masquees
{
    system("cls");
    if (nbCitoyens == 0)
    {
        printf("\n\t\t\t\t\tAucun citoyen enregistre.\n");
        printf("\n\t\t\t\t\tTapez sur une touche pour continuer...\n");
        getch();
        system("cls"); return;
    }

    printf("\n\t\t\t\t\t========================================================\n");
    printf("\t\t\t\t\t        LISTE DES %d CITOYEN(S) ENREGISTRE(S)          \n", nbCitoyens);
    printf("\t\t\t\t\t========================================================\n\n");

    printf("\t\t\t\t\t%-6s | %-15s | %-15s | %-3s | %-9s | %-20s\n",
           "ID","NOM","PRENOM","AGE","SEXE","PROFESSION");
    printf("\t\t\t\t\t------------------------------------------------------------------------\n");

    for (int i = 0; i < nbCitoyens; i++)
    {
        char nom_masque[20];  // on masque des copies, jamais les vraies donnees
        char prenom_masque[20];
        char profession_masque[50];

        strncpy(nom_masque,        tab[i].nom,        sizeof(nom_masque)        - 1);
        strncpy(prenom_masque,     tab[i].prenom,     sizeof(prenom_masque)     - 1);
        strncpy(profession_masque, tab[i].profession, sizeof(profession_masque) - 1);
        nom_masque[sizeof(nom_masque)           - 1] = '\0';
        prenom_masque[sizeof(prenom_masque)     - 1] = '\0';
        profession_masque[sizeof(profession_masque) - 1] = '\0';

        masquer_chaine(nom_masque);  // tout est remplace par des X
        masquer_chaine(prenom_masque);
        masquer_chaine(profession_masque);

        printf("\t\t\t\t\t%-6s | %-15s | %-15s | %-3s | %-9s | %-20s\n",
               "XXX",
               nom_masque, prenom_masque, "XXX",
               tab[i].sexe == 'M' ? "Masculin" : "Feminin",
               profession_masque);

        if ((i + 1) % 19 == 0 && (i + 1) < nbCitoyens)  // pause toutes les 19 lignes pour garder l'ecran lisible
        {
            printf("\n\t\t\t\t\t--- Appuyez sur une touche pour continuer ---\n");
            getch(); system("cls");
            printf("\n\t\t\t\t\t========================================================\n");
            printf("\t\t\t\t\t        LISTE DES %d CITOYEN(S) (suite)                \n", nbCitoyens);
            printf("\t\t\t\t\t========================================================\n\n");
            printf("\t\t\t\t\t%-6s | %-15s | %-15s | %-3s | %-9s | %-20s\n",
                   "ID","NOM","PRENOM","AGE","SEXE","PROFESSION");
            printf("\t\t\t\t\t------------------------------------------------------------------------\n");
        }
    }

    printf("\t\t\t\t\t------------------------------------------------------------------------\n");
    printf("\t\t\t\t\t  Effectif total : %d citoyen(s)\n", nbCitoyens);
    printf("\t\t\t\t\t  [Filiation, adresse, situation : Menu 3 - Fiche individuelle]\n");
    printf("\n\t\t\t\t\tTapez sur une touche pour continuer...\n");
    getch();
    system("cls");
}

int rechercherCitoyen()  // menu 3, fiche complete d'un citoyen
{
    system("cls");
    if (nbCitoyens == 0)
    {
        printf("\n\t\t\t\t\tAucun citoyen enregistre.\n");
        printf("\n\t\t\t\t\tTapez sur une touche pour continuer...\n");
        getch();
        system("cls"); return -1;
    }

    printf("\n\t\t\t\t\t========================================================\n");
    printf("\t\t\t\t\t        RECHERCHE D'UN CITOYEN PAR IDENTIFIANT      \n");
    printf("\t\t\t\t\t========================================================\n\n");

    char buf[20]; char *endPtr; long val;
    int  num_rech;
    do
    {
        printf("\t\t\t\t\tNumero d'enregistrement : ");
        scanf("%19s", buf); viderTampon();
        val = strtol(buf, &endPtr, 10);
        if (endPtr == buf || *endPtr != '\0' || val < 1 || val > 999999)
        {
            printf("\t\t\t\t\t!! Saisie invalide (1 a 999999), reessayez.\n");
            num_rech = -1;
        }
        else
        {
            num_rech = (int)val;
        }
    } while (num_rech == -1);

    int temoin = -1;
    for (int i = 0; i < nbCitoyens; i++)
        if (tab[i].enregistrement == num_rech) { temoin = i; break; }

    if (temoin == -1)
    {
        printf("\t\t\t\t\tAucun citoyen avec le numero %d.\n", num_rech);
        printf("\n\t\t\t\t\tTapez sur une touche pour continuer...\n");
        getch();
        system("cls"); return -1;
    }

    int i   = temoin;
    int age = calculerAge(tab[i].naissance.jour,
                          tab[i].naissance.mois,
                          tab[i].naissance.annee);
    system("cls");
    printf("\n\t\t\t\t\t========================================================\n");
    printf("\t\t\t\t\t                  FICHE DU CITOYEN                  \n");
    printf("\t\t\t\t\t========================================================\n\n");
    printf("\t\t\t\t\tNumero        : %d\n",  tab[i].enregistrement);
    printf("\t\t\t\t\tNom           : %s\n",  tab[i].nom);
    printf("\t\t\t\t\tPrenom        : %s\n",  tab[i].prenom);
    printf("\t\t\t\t\tNaissance     : %02d/%02d/%04d  (%d ans)\n",
                    tab[i].naissance.jour, tab[i].naissance.mois,
                    tab[i].naissance.annee, age);
    printf("\t\t\t\t\tLieu naiss.   : %s\n",  tab[i].lieu_naissance);
    printf("\t\t\t\t\tSexe          : %c\n",  tab[i].sexe);
    printf("\t\t\t\t\tSituation     : %s\n",  getSituation(tab[i].situation));
    printf("\t\t\t\t\tFiliation     : de %s et de %s\n",
                    tab[i].parent.pere, tab[i].parent.mere);
    printf("\t\t\t\t\tProfession    : %s\n",  tab[i].profession);
    printf("\t\t\t\t\tAdresse       : %s, %s, Rue %d\n",
                    tab[i].adresse.commune,
                    tab[i].adresse.quartier,
                    tab[i].adresse.rue);
    printf("\t\t\t\t\t========================================================\n");
    printf("\n\t\t\t\t\tTapez sur une touche pour continuer...\n");
    getch();
    system("cls");
    return temoin;
}

void trierAlphabetique()  // menu 4
{
    system("cls");
    if (nbCitoyens == 0)
    {
        printf("\n\t\t\t\t\tAucun citoyen a trier.\n");
        printf("\n\t\t\t\t\tTapez sur une touche pour continuer...\n");
        getch();
        system("cls"); return;
    }

    citoyen *copie = (citoyen*)malloc(nbCitoyens * sizeof(citoyen));
    if (!copie)
    {
        printf("\n\t\t\t\t\tErreur d'allocation memoire.\n");
        getch(); return;
    }
    for (int k = 0; k < nbCitoyens; k++) copie[k] = tab[k];

    citoyen temp;  // tri a bulles sur la copie, le tableau d'origine reste intact
    for (int i = 0; i < nbCitoyens - 1; i++)
        for (int j = 0; j < nbCitoyens - 1 - i; j++)
            if (strcmp(copie[j].nom, copie[j+1].nom) > 0)
            {
                temp = copie[j]; copie[j] = copie[j+1]; copie[j+1] = temp;
            }

    printf("\n\t\t\t\t\t========================================================\n");
    printf("\t\t\t\t\t    LISTE ALPHABETIQUE (%d citoyen(s))                  \n", nbCitoyens);
    printf("\t\t\t\t\t========================================================\n\n");
    printf("\t\t\t\t\t%-20s | %-20s | %-6s\n", "NOM","PRENOM","ID");
    printf("\t\t\t\t\t--------------------------------------------------\n");

    for (int i = 0; i < nbCitoyens; i++)
    {
        printf("\t\t\t\t\t%-20s | %-20s | %-6d\n",
               copie[i].nom, copie[i].prenom, copie[i].enregistrement);

        if ((i + 1) % 19 == 0 && (i + 1) < nbCitoyens)
        {
            printf("\n\t\t\t\t\t--- Touche pour continuer ---\n");
            getch();
            system("cls");
            printf("\n\t\t\t\t\t========================================================\n");
            printf("\t\t\t\t\t    LISTE ALPHABETIQUE (suite)                           \n");
            printf("\t\t\t\t\t========================================================\n\n");
            printf("\t\t\t\t\t%-20s | %-20s | %-6s\n", "NOM","PRENOM","ID");
            printf("\t\t\t\t\t--------------------------------------------------\n");
        }
    }
    free(copie);
    printf("\n\t\t\t\t\tEffectif : %d\n", nbCitoyens);
    printf("\n\t\t\t\t\tTapez sur une touche pour continuer...\n");
    getch();
    system("cls");
}

void statistiquesAge()  // menu 5, mineurs et majeurs
{
    system("cls");
    if (nbCitoyens == 0)
    {
        printf("\n\t\t\t\t\tAucun citoyen enregistre.\n");
        printf("\n\t\t\t\t\tTapez sur une touche pour continuer...\n");
        getch();
        system("cls"); return;
    }

    printf("\n\t\t\t\t\t========================================================\n");
    printf("\t\t\t\t\t              STATISTIQUES PAR AGE                  \n");
    printf("\t\t\t\t\t========================================================\n\n");

    int nbMin = 0, nbMaj = 0;

    printf("\t\t\t\t\t--- MINEURS (< 18 ans) ---\n");
    for (int i = 0; i < nbCitoyens; i++)
    {
        int age = calculerAge(tab[i].naissance.jour,
                              tab[i].naissance.mois,
                              tab[i].naissance.annee);
        if (age < 18)
        {
            printf("\t\t\t\t\t- %-15s %-15s (%d ans)\n", tab[i].nom, tab[i].prenom, age);
            nbMin++;
        }
    }
    if (nbMin == 0) { printf("\t\t\t\t\t  Aucun mineur.\n"); }

    printf("\n\t\t\t\t\t--- MAJEURS (>= 18 ans) ---\n");
    for (int i = 0; i < nbCitoyens; i++)
    {
        int age = calculerAge(tab[i].naissance.jour,
                              tab[i].naissance.mois,
                              tab[i].naissance.annee);
        if (age >= 18)
        {
            printf("\t\t\t\t\t- %-15s %-15s (%d ans)\n", tab[i].nom, tab[i].prenom, age);
            nbMaj++;
        }
    }
    if (nbMaj == 0) { printf("\t\t\t\t\t  Aucun majeur.\n"); }

    float pMin = ((float)nbMin / nbCitoyens) * 100;
    float pMaj = ((float)nbMaj / nbCitoyens) * 100;

    printf("\n\t\t\t\t\t========================================================\n");
    printf("\t\t\t\t\tTotal   : %d\n", nbCitoyens);
    printf("\t\t\t\t\tMineurs : %d  (%.2f%%)\n", nbMin, pMin);
    printf("\t\t\t\t\tMajeurs : %d  (%.2f%%)\n", nbMaj, pMaj);
    printf("\t\t\t\t\t========================================================\n");
    printf("\n\t\t\t\t\tTapez sur une touche pour continuer...\n");
    getch();
    system("cls");
}

static void afficherParSituation(int sit, const char *titre)  // sert aux menus 6, 7 et 8
{
    system("cls");
    printf("\n\t\t\t\t\t========================================================\n");
    printf("\t\t\t\t\t%s\n", titre);
    printf("\t\t\t\t\t========================================================\n\n");
    printf("\t\t\t\t\t%-6s | %-15s | %-15s\n", "ID","NOM","PRENOM");
    printf("\t\t\t\t\t------------------------------------------\n");

    int nb = 0;
    for (int i = 0; i < nbCitoyens; i++)
        if (tab[i].situation == sit)
        {
            printf("\t\t\t\t\t%-6d | %-15s | %-15s\n",
                   tab[i].enregistrement, tab[i].nom, tab[i].prenom);
            nb++;
        }
    if (nb == 0) { printf("\t\t\t\t\t  Aucun citoyen dans cette categorie.\n"); }

    printf("\n\t\t\t\t\tEffectif : %d\n", nb);
    printf("\n\t\t\t\t\tTapez sur une touche pour continuer...\n");
    getch();
    system("cls");
}

void listeCouple()       { afficherParSituation(1, "           CITOYENS EN COUPLE                       "); }
void listeCelibataires() { afficherParSituation(2, "           CITOYENS CELIBATAIRES                    "); }
void listeVeufs()        { afficherParSituation(3, "           VEUFS / VEUVES                           "); }

void listeParProfession()  // menu 9
{
    system("cls");
    printf("\n\t\t\t\t\t========================================================\n");
    printf("\t\t\t\t\t              LISTE PAR PROFESSION                  \n");
    printf("\t\t\t\t\t========================================================\n\n");

    char prof[50];
    printf("\t\t\t\t\tProfession recherchee : ");
    scanf("%49s", prof); viderTampon();

    printf("\n\t\t\t\t\t%-6s | %-15s | %-15s\n", "ID","NOM","PRENOM");
    printf("\t\t\t\t\t------------------------------------------\n");

    int nb = 0;
    for (int i = 0; i < nbCitoyens; i++)
        if (strcasecmp(tab[i].profession, prof) == 0)
        {
            printf("\t\t\t\t\t%-6d | %-15s | %-15s\n",
                   tab[i].enregistrement, tab[i].nom, tab[i].prenom);
            nb++;
        }
    if (nb == 0) { printf("\t\t\t\t\t  Aucun citoyen avec cette profession.\n"); }

    printf("\n\t\t\t\t\tEffectif : %d\n", nb);
    printf("\n\t\t\t\t\tTapez sur une touche pour continuer...\n");
    getch();
    system("cls");
}

void listeImposables()  // menu 10
{
    system("cls");
    printf("\n\t\t\t\t\t========================================================\n");
    printf("\t\t\t\t\t    CITOYENS IMPOSABLES (H > 25 ans / F > 30 ans)      \n");
    printf("\t\t\t\t\t========================================================\n\n");
    printf("\t\t\t\t\t%-6s | %-15s | %-15s | %-4s | %-3s\n",
           "ID","NOM","PRENOM","SEXE","AGE");
    printf("\t\t\t\t\t---------------------------------------------------\n");

    int nb = 0;
    for (int i = 0; i < nbCitoyens; i++)
    {
        int age = calculerAge(tab[i].naissance.jour,
                              tab[i].naissance.mois,
                              tab[i].naissance.annee);
        if (tab[i].sexe == 'F' && tab[i].situation == 3) continue;  // les veuves ne sont pas imposables
        if ((tab[i].sexe == 'M' && age > 25) ||
            (tab[i].sexe == 'F' && age > 30))
        {
            printf("\t\t\t\t\t%-6d | %-15s | %-15s | %-4c | %-3d\n",
                   tab[i].enregistrement, tab[i].nom,
                   tab[i].prenom, tab[i].sexe, age);
            nb++;
        }
    }
    if (nb == 0) { printf("\t\t\t\t\t  Aucun citoyen imposable.\n"); }

    printf("\t\t\t\t\t---------------------------------------------------\n");
    printf("\t\t\t\t\tEffectif imposables : %d\n", nb);
    printf("\n\t\t\t\t\tTapez sur une touche pour continuer...\n");
    getch();
    system("cls");
}

void modifierCitoyen()  // menu 11
{
    system("cls");
    printf("\n\t\t\t\t\t========================================================\n");
    printf("\t\t\t\t\t              MODIFICATION D'UN CITOYEN             \n");
    printf("\t\t\t\t\t========================================================\n\n");

    char buf[20]; char *endPtr; long val;
    int  idRecherche;

    do
    {
        printf("\t\t\t\t\tNumero d'enregistrement : ");
        scanf("%19s", buf); viderTampon();
        val = strtol(buf, &endPtr, 10);
        if (endPtr == buf || *endPtr != '\0' || val < 1 || val > 999999)
        {
            printf("\t\t\t\t\t!! Saisie invalide, reessayez.\n");
            idRecherche = -1;
        }
        else
        {
            idRecherche = (int)val;
        }
    } while (idRecherche == -1);

    int trouve = -1;
    for (int i = 0; i < nbCitoyens; i++)
        if (tab[i].enregistrement == idRecherche) { trouve = i; break; }

    if (trouve == -1)
    {
        printf("\t\t\t\t\tAucun citoyen avec l'ID %d.\n", idRecherche);
        printf("\n\t\t\t\t\tTapez sur une touche pour continuer...\n");
        getch();
        system("cls"); return;
    }

    printf("\t\t\t\t\tCitoyen : %s %s\n", tab[trouve].nom, tab[trouve].prenom);

    int confirmer;  // confirmation avant d'agir
    do
    {
        printf("\t\t\t\t\tConfirmer modification ? (1:Oui / 0:Non) : ");
        scanf("%19s", buf); viderTampon();
        val = strtol(buf, &endPtr, 10);
        if (endPtr == buf || *endPtr != '\0' || (val != 0 && val != 1))
        {
            printf("\t\t\t\t\t!! Entrez 1 ou 0.\n");
            confirmer = -1;
        }
        else
        {
            confirmer = (int)val;
        }
    } while (confirmer == -1);

    if (confirmer == 0)
    {
        printf("\t\t\t\t\tModification annulee.\n");
        printf("\n\t\t\t\t\tTapez sur une touche pour continuer...\n");
        getch();
        system("cls"); return;
    }

    system("cls");
    printf("\n\t\t\t\t\t========================================================\n");
    printf("\t\t\t\t\t           SAISIE DES NOUVELLES DONNEES             \n");
    printf("\t\t\t\t\t========================================================\n\n");

    printf("\t\t\t\t\tNouveau Nom           : ");  // nouveau nom
    scanf("%19s", tab[trouve].nom); viderTampon();

    printf("\t\t\t\t\tNouveau Prenom        : ");  // nouveau prenom
    scanf("%19s", tab[trouve].prenom); viderTampon();

    int jour_ok;  // jour de naissance
    do
    {
        printf("\t\t\t\t\tJour naissance (1-31)  : ");
        scanf("%19s", buf); viderTampon();
        val = strtol(buf, &endPtr, 10);
        if (endPtr == buf || *endPtr != '\0' || val < 1 || val > 31)
        {
            printf("\t\t\t\t\t!! Jour invalide (1 a 31).\n");
            jour_ok = -1;
        }
        else
        {
            jour_ok = (int)val;
            tab[trouve].naissance.jour = jour_ok;
        }
    } while (jour_ok == -1);

    int mois_ok;  // mois de naissance
    do
    {
        printf("\t\t\t\t\tMois naissance (1-12)  : ");
        scanf("%19s", buf); viderTampon();
        val = strtol(buf, &endPtr, 10);
        if (endPtr == buf || *endPtr != '\0' || val < 1 || val > 12)
        {
            printf("\t\t\t\t\t!! Mois invalide (1 a 12).\n");
            mois_ok = -1;
        }
        else
        {
            mois_ok = (int)val;
            tab[trouve].naissance.mois = mois_ok;
        }
    } while (mois_ok == -1);

    int annee_ok;  // annee de naissance
    do
    {
        printf("\t\t\t\t\tAnnee naissance (1900-2026) : ");
        scanf("%19s", buf); viderTampon();
        val = strtol(buf, &endPtr, 10);
        if (endPtr == buf || *endPtr != '\0' || val < 1900 || val > 2026)
        {
            printf("\t\t\t\t\t!! Annee invalide (1900 a 2026).\n");
            annee_ok = -1;
        }
        else
        {
            annee_ok = (int)val;
            tab[trouve].naissance.annee = annee_ok;
        }
    } while (annee_ok == -1);

    printf("\t\t\t\t\tNouvelle Profession   : ");  // nouvelle profession
    scanf("%49s", tab[trouve].profession); viderTampon();

    int sit_ok;  // nouvelle situation
    do
    {
        printf("\t\t\t\t\tSituation (1-4)       : ");
        scanf("%19s", buf); viderTampon();
        val = strtol(buf, &endPtr, 10);
        if (endPtr == buf || *endPtr != '\0' || val < 1 || val > 4)
        {
            printf("\t\t\t\t\t!! Choix invalide (1 a 4).\n");
            sit_ok = -1;
        }
        else
        {
            sit_ok = (int)val;
            tab[trouve].situation = sit_ok;
        }
    } while (sit_ok == -1);

    printf("\t\t\t\t\tNouvelle Commune      : ");  // nouvelle adresse
    scanf("%19s", tab[trouve].adresse.commune); viderTampon();

    printf("\t\t\t\t\tNouveau Quartier      : ");
    scanf("%19s", tab[trouve].adresse.quartier); viderTampon();

    int rue_ok;
    do
    {
        printf("\t\t\t\t\tNumero de rue (1-9999) : ");
        scanf("%19s", buf); viderTampon();
        val = strtol(buf, &endPtr, 10);
        if (endPtr == buf || *endPtr != '\0' || val < 1 || val > 9999)
        {
            printf("\t\t\t\t\t!! Numero invalide (1 a 9999).\n");
            rue_ok = -1;
        }
        else
        {
            rue_ok = (int)val;
            tab[trouve].adresse.rue = rue_ok;
        }
    } while (rue_ok == -1);

    printf("\n\t\t\t\t\t========================================================\n");
    printf("\t\t\t\t\t>>> Modification effectuee avec succes !\n");
    printf("\t\t\t\t\t========================================================\n");
    printf("\n\t\t\t\t\tTapez sur une touche pour continuer...\n");
    getch();
    system("cls");
}

void supprimerCitoyen()  // menu 12
{
    system("cls");
    printf("\n\t\t\t\t\t========================================================\n");
    printf("\t\t\t\t\t              SUPPRESSION D'UN CITOYEN              \n");
    printf("\t\t\t\t\t========================================================\n\n");

    char buf[20]; char *endPtr; long val;
    int  idRecherche;

    do
    {
        printf("\t\t\t\t\tNumero d'enregistrement : ");
        scanf("%19s", buf); viderTampon();
        val = strtol(buf, &endPtr, 10);
        if (endPtr == buf || *endPtr != '\0' || val < 1 || val > 999999)
        {
            printf("\t\t\t\t\t!! Saisie invalide, reessayez.\n");
            idRecherche = -1;
        }
        else
        {
            idRecherche = (int)val;
        }
    } while (idRecherche == -1);

    int trouve = -1;
    for (int i = 0; i < nbCitoyens; i++)
        if (tab[i].enregistrement == idRecherche) { trouve = i; break; }

    if (trouve == -1)
    {
        printf("\t\t\t\t\tAucun citoyen avec l'ID %d.\n", idRecherche);
        printf("\n\t\t\t\t\tTapez sur une touche pour continuer...\n");
        getch();
        system("cls"); return;
    }

    printf("\t\t\t\t\tCitoyen : %s %s\n", tab[trouve].nom, tab[trouve].prenom);

    int confirmer;  // confirmation avant d'agir
    do
    {
        printf("\t\t\t\t\tConfirmer suppression ? (1:Oui / 0:Non) : ");
        scanf("%19s", buf); viderTampon();
        val = strtol(buf, &endPtr, 10);
        if (endPtr == buf || *endPtr != '\0' || (val != 0 && val != 1))
        {
            printf("\t\t\t\t\t!! Entrez 1 ou 0.\n");
            confirmer = -1;
        }
        else
        {
            confirmer = (int)val;
        }
    } while (confirmer == -1);

    if (confirmer == 0)
    {
        printf("\t\t\t\t\tSuppression annulee.\n");
        printf("\n\t\t\t\t\tTapez sur une touche pour continuer...\n");
        getch();
        system("cls"); return;
    }

    for (int i = trouve; i < nbCitoyens - 1; i++)
        tab[i] = tab[i + 1];
    nbCitoyens--;

    printf("\n\t\t\t\t\t========================================================\n");
    printf("\t\t\t\t\t>>> Citoyen supprime ! Effectif actuel : %d\n", nbCitoyens);
    printf("\t\t\t\t\t========================================================\n");
    printf("\n\t\t\t\t\tTapez sur une touche pour continuer...\n");
    getch();
    system("cls");
}

void menu()  // menu principal
{
    char buf[20]; char *endPtr; long val;
    int  choix;

    do
    {
        system("cls");
        printf("\n\t\t\t\t\t========================================================\n");
        printf("\t\t\t\t\t   SYSTEME DE GESTION DES CITOYENS D'UNE COMMUNE       \n");
        printf("\t\t\t\t\t========================================================\n");
        printf("\t\t\t\t\t  1.  Ajouter un nouveau citoyen\n");
        printf("\t\t\t\t\t  2.  Afficher tous les citoyens\n");
        printf("\t\t\t\t\t  3.  Afficher un citoyen par identifiant\n");
        printf("\t\t\t\t\t  4.  Liste alphabetique\n");
        printf("\t\t\t\t\t  5.  Mineurs et majeurs (statistiques)\n");
        printf("\t\t\t\t\t  6.  Citoyens en couple\n");
        printf("\t\t\t\t\t  7.  Celibataires\n");
        printf("\t\t\t\t\t  8.  Veufs / Veuves\n");
        printf("\t\t\t\t\t  9.  Liste par profession\n");
        printf("\t\t\t\t\t  10. Citoyens imposables\n");
        printf("\t\t\t\t\t  11. Modifier un citoyen\n");
        printf("\t\t\t\t\t  12. Supprimer un citoyen\n");
        printf("\t\t\t\t\t  13. Quitter\n");
        printf("\t\t\t\t\t========================================================\n");

        do
        {
            printf("\t\t\t\t\t  Votre choix (1-13) : ");
            scanf("%19s", buf); viderTampon();
            val = strtol(buf, &endPtr, 10);
            if (endPtr == buf || *endPtr != '\0' || val < 1 || val > 13)
            {
                printf("\t\t\t\t\t!! Choix invalide (1 a 13), reessayez.\n");
                choix = -1;
            }
            else
            {
                choix = (int)val;
            }
        } while (choix == -1);

        switch (choix)
        {
            case  1: ajouterCitoyen();    break;
            case  2: afficherTout();      break;
            case  3: rechercherCitoyen(); break;
            case  4: trierAlphabetique(); break;
            case  5: statistiquesAge();   break;
            case  6: listeCouple();       break;
            case  7: listeCelibataires(); break;
            case  8: listeVeufs();        break;
            case  9: listeParProfession();break;
            case 10: listeImposables();   break;
            case 11: modifierCitoyen();   break;
            case 12: supprimerCitoyen();  break;
            case 13:
                system("cls");
                printf("\n\t\t\t\t\t========================================================\n");
                printf("\t\t\t\t\t   Merci d'avoir utilise notre systeme. Au revoir !     \n");
                printf("\t\t\t\t\t========================================================\n");
                printf("\n\t\t\t\t\tTapez sur une touche pour quitter...\n");
                getch();
                system("cls");
                break;
        }
    } while (choix != 13);
}
