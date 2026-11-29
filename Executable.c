#include "PROJET.h"

int main()
{
    tab = (citoyen*)malloc(NB_MAX * sizeof(citoyen));  // on reserve la place pour tous les citoyens
    if (tab == NULL)
    {
        printf("Erreur critique : allocation memoire impossible.\n");
        return 1;
    }

    presentation();  // ecran d'accueil

    information_user();  // l'admin cree son compte

    if (authentification() == 1)  // le menu ne s'ouvre que si la connexion reussit
        menu();
    else
        {
            free(tab);
            tab = NULL; return 0;
        }

    free(tab);  // on rend la memoire avant de quitter
    tab = NULL;

    return 0;
}
