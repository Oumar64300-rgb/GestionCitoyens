
#include "PROJET.h"

int main()
{
    /* 1. Allocation dynamique */
    tab = (citoyen*)malloc(NB_MAX * sizeof(citoyen));
    if (tab == NULL)
    {
        printf("Erreur critique : allocation memoire impossible.\n");
        return 1;
    }

    /* 2. Presentation */
    presentation();

    /* 3. Configuration administrateur */
    information_user();

    /* 4. Authentification — menu uniquement si succes */
    if (authentification() == 1)
        menu();
    else
        {
            free(tab);
            tab = NULL; return 0;
        }

    /* 5. Liberation memoire */
    free(tab);
    tab = NULL;

    return 0;
}
