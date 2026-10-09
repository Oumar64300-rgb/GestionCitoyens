# Système de gestion des citoyens d'une commune

Application console en **langage C** pour enregistrer et gérer les citoyens d'une commune : ajout, recherche, tri, statistiques, gestion fiscale, modification et suppression.

## Fonctionnalités

Après une authentification administrateur (3 essais maximum), un menu propose :

| N° | Fonction |
|----|----------|
| 1 | Ajouter un nouveau citoyen |
| 2 | Afficher tous les citoyens (infos sensibles masquées) |
| 3 | Afficher la fiche complète d'un citoyen par identifiant |
| 4 | Liste alphabétique (tri par nom) |
| 5 | Statistiques mineurs / majeurs avec pourcentages |
| 6 | Citoyens mariés |
| 7 | Célibataires |
| 8 | Veufs / veuves |
| 9 | Liste par profession |
| 10 | Citoyens imposables (hommes > 25 ans, femmes > 30 ans, veuves exclues) |
| 11 | Modifier un citoyen |
| 12 | Supprimer un citoyen |
| 13 | Quitter |

Chaque citoyen possède : numéro d'enregistrement unique, nom, prénom, sexe, situation matrimoniale, date et lieu de naissance, filiation (père et mère), profession et adresse (commune, quartier, rue).

Les saisies numériques sont validées (plage de valeurs, doublons d'identifiant, jours max par mois, etc.).

## Structure du projet

```
├── Executable.c       # Point d'entrée (main)
├── GestionCitoyen.c   # Implémentation des fonctions
└── PROJET.h           # Structures, variables globales et prototypes
```

## Compilation

Le programme utilise `conio.h` et la commande `cls` : il est conçu pour **Windows**.

Avec GCC (MinGW) :

```
gcc Executable.c GestionCitoyen.c -o cool.exe
```

Un IDE comme Code::Blocks ou Dev-C++ fonctionne aussi : ajoutez les trois fichiers au projet et compilez.

## Utilisation

1. Lancez `cool.exe`.
2. Définissez le nom d'utilisateur et le mot de passe administrateur.
3. Connectez-vous avec ces identifiants.
4. Naviguez dans le menu en saisissant le numéro de l'option.

## Limites connues

- Les données sont stockées **en mémoire uniquement** : elles sont perdues à la fermeture du programme.
- Capacité maximale : 50 000 citoyens.
- Les champs texte ne tolèrent pas les espaces (ex. saisir `Jean-Pierre` plutôt que `Jean Pierre`).
- Les identifiants administrateur sont définis à chaque lancement.

## Auteurs

Unité de travail n°1 :

- Alpha Oumar Bah
- Alassana Diallo
- Abdoul Rahim Barry
- Alpha Oumar Diaoune
- Mamadou Aliou Diallo
