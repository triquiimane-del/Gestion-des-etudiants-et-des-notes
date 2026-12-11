# Gestion-des-etudiants-et-des-notes
Mini-projet en langage C pour la gestion des étudiants et de leurs notes.
*Les données sont sauvegardées dans un fichier binaire*
# Mini-projet 1 : Gestion des étudiants


## Fichier source

- `gestion_etudiants.c`

## Compilation et exécution

```
gcc gestion_etudiants.c -o gestion_etudiants
./gestion_etudiants
```

Bibliothèques utilisées : `stdio.h`, `stdlib.h`, `string.h`.

## Structure utilisée

```c
typedef struct {
    int identifiant;
    char nomPrenom[100];
    char filiere[100];
    float *notes;      // tableau alloué dynamiquement
    float moyenne;
} Etudiant;
```

Le nombre de notes par étudiant (`NB_NOTES`) est demandé au premier lancement.
Il est ensuite enregistré dans le fichier et rechargé automatiquement aux lancements suivants.

## Fonctionnalités

| Choix | Fonctionnalité |
|-------|----------------|
| 1 | Ajouter un étudiant |
| 2 | Afficher la liste des étudiants |
| 3 | Rechercher un étudiant par identifiant |
| 4 | Modifier un étudiant |
| 5 | Supprimer un étudiant |
| 6 | Calculer la moyenne d'un étudiant |
| 7 | Trier les étudiants selon la moyenne (ordre décroissant) |
| 0 | Quitter |

## Sauvegarde

- Fichier : `etudiants.bin` (créé automatiquement dans le dossier du programme).
- Le fichier est mis à jour après chaque ajout, modification, suppression ou tri.
- Les données sont chargées au démarrage du programme.

Pour changer le nombre de notes par étudiant, il faut supprimer `etudiants.bin` (les données seront perdues).

## Contrôles de saisie

- L'identifiant doit être un entier et doit être unique.
- Les notes doivent être comprises entre 0 et 20.
- Les champs texte (nom, filière) ne peuvent pas être vides.
- Lors d'une modification, l'étudiant n'est modifié que si toutes les nouvelles valeurs sont valides.

## Limites

- Maximum 100 étudiants et 100 notes par étudiant (`MAX` et `MAX_NOTES`).
- Le nom et la filière sont limités à 99 caractères.
