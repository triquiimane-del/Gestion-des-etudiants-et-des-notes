#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX 100
#define MAX_NOTES 100

int NB_NOTES = 0;   // nombre de notes par etudiant

typedef struct {
    int identifiant;
    char nomPrenom[100];
    char filiere[100];
    float *notes;
    float moyenne;
} Etudiant;

// Prototypes
void viderBuffer();
int lireEntier(int *x);
int lireNote(float *x);
int lireTexte(char t[]);
void calculerMoyenne(Etudiant *e);
void ajouterEtudiant(Etudiant tab[], int *n);
void afficherEtudiants(Etudiant tab[], int n);
int rechercherEtudiant(Etudiant tab[], int n, int id);
void modifierEtudiant(Etudiant tab[], int n);
void supprimerEtudiant(Etudiant tab[], int *n);
void trierEtudiants(Etudiant tab[], int n);
void sauvegarder(Etudiant tab[], int n);
void charger(Etudiant tab[], int *n);
void libererMemoire(Etudiant tab[], int n);

// Vider ce qui reste dans le buffer apres un scanf
void viderBuffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

// Lire un entier
int lireEntier(int *x) {
    int r = scanf("%d", x);
    if (r == EOF)
        exit(1);
    viderBuffer();
    return r == 1;
}

// Lire une note entre 0 et 20
int lireNote(float *x) {
    int r = scanf("%f", x);
    if (r == EOF)
        exit(1);
    viderBuffer();
    if (r != 1)
        return 0;
    if (*x < 0 || *x > 20) {
        printf("La note doit etre entre 0 et 20 !\n");
        return 0;
    }
    return 1;
}

// Lire une chaine avec espaces
int lireTexte(char t[]) {
    int r = scanf(" %99[^\n]", t);
    if (r == EOF)
        exit(1);
    viderBuffer();
    return r == 1;
}

// Liberer la memoire
void libererMemoire(Etudiant tab[], int n) {
    int i;
    for (i = 0; i < n; i++) {
        free(tab[i].notes);
        tab[i].notes = NULL;
    }
}

// Calculer la moyenne d'un etudiant
void calculerMoyenne(Etudiant *e) {
    int i;
    float somme = 0;

    if (e == NULL || e->notes == NULL || NB_NOTES <= 0)
        return;

    for (i = 0; i < NB_NOTES; i++)
        somme += e->notes[i];

    e->moyenne = somme / NB_NOTES;
}

// Ajouter un etudiant
void ajouterEtudiant(Etudiant tab[], int *n) {
    int i, id;
    Etudiant e;

    if (*n >= MAX) {
        printf("Tableau plein !\n");
        return;
    }

    printf("Identifiant : ");
    if (!lireEntier(&id)) {
        printf("Identifiant invalide !\n");
        return;
    }

    if (rechercherEtudiant(tab, *n, id) != -1) {
        printf("Identifiant deja utilise !\n");
        return;
    }

    e.identifiant = id;

    printf("Nom et prenom : ");
    if (!lireTexte(e.nomPrenom)) {
        printf("Saisie invalide !\n");
        return;
    }

    printf("Filiere : ");
    if (!lireTexte(e.filiere)) {
        printf("Saisie invalide !\n");
        return;
    }

    e.notes = (float *) malloc(NB_NOTES * sizeof(float));
    if (e.notes == NULL) {
        printf("Erreur d'allocation !\n");
        return;
    }

    for (i = 0; i < NB_NOTES; i++) {
        printf("Note %d : ", i + 1);
        if (!lireNote(&e.notes[i])) {
            printf("Saisie invalide !\n");
            free(e.notes);
            return;
        }
    }

    calculerMoyenne(&e);

    tab[*n] = e;
    (*n)++;

    sauvegarder(tab, *n);

    printf("Etudiant ajoute avec succes !\n");
}

// Afficher les etudiants
void afficherEtudiants(Etudiant tab[], int n) {
    int i, j;

    if (n == 0) {
        printf("Il n'y a aucun etudiant.\n");
        return;
    }

    for (i = 0; i < n; i++) {
        printf("\n--- Etudiant %d ---\n", i + 1);
        printf("Identifiant : %d\n", tab[i].identifiant);
        printf("Nom et prenom : %s\n", tab[i].nomPrenom);
        printf("Filiere : %s\n", tab[i].filiere);

        printf("Notes : ");
        for (j = 0; j < NB_NOTES; j++)
            printf("%.2f ", tab[i].notes[j]);

        printf("\nMoyenne : %.2f\n", tab[i].moyenne);
    }
}

// Rechercher un etudiant
int rechercherEtudiant(Etudiant tab[], int n, int id) {
    int i;

    for (i = 0; i < n; i++) {
        if (tab[i].identifiant == id)
            return i;
    }

    return -1;
}

// Modifier un etudiant
void modifierEtudiant(Etudiant tab[], int n) {
    int id, pos, i;
    char nom[100], filiere[100];
    float *notes;

    printf("Identifiant de l'etudiant : ");
    if (!lireEntier(&id)) {
        printf("Identifiant invalide !\n");
        return;
    }

    pos = rechercherEtudiant(tab, n, id);
    if (pos == -1) {
        printf("Etudiant introuvable !\n");
        return;
    }

    printf("Nouveau nom et prenom : ");
    if (!lireTexte(nom)) {
        printf("Saisie invalide !\n");
        return;
    }

    printf("Nouvelle filiere : ");
    if (!lireTexte(filiere)) {
        printf("Saisie invalide !\n");
        return;
    }

    // On lit d'abord les notes dans un tableau temporaire
    notes = (float *) malloc(NB_NOTES * sizeof(float));
    if (notes == NULL) {
        printf("Erreur d'allocation !\n");
        return;
    }

    for (i = 0; i < NB_NOTES; i++) {
        printf("Nouvelle note %d : ", i + 1);
        if (!lireNote(&notes[i])) {
            printf("Saisie invalide ! Aucune modification.\n");
            free(notes);
            return;
        }
    }

    strcpy(tab[pos].nomPrenom, nom);
    strcpy(tab[pos].filiere, filiere);
    for (i = 0; i < NB_NOTES; i++)
        tab[pos].notes[i] = notes[i];
    free(notes);

    calculerMoyenne(&tab[pos]);

    sauvegarder(tab, n);

    printf("Modification effectuee !\n");
}

// Supprimer un etudiant
void supprimerEtudiant(Etudiant tab[], int *n) {
    int id, pos, i;

    printf("Identifiant de l'etudiant a supprimer : ");
    if (!lireEntier(&id)) {
        printf("Identifiant invalide !\n");
        return;
    }

    pos = rechercherEtudiant(tab, *n, id);
    if (pos == -1) {
        printf("Etudiant introuvable !\n");
        return;
    }

    free(tab[pos].notes);

    for (i = pos; i < *n - 1; i++)
        tab[i] = tab[i + 1];

    (*n)--;
    tab[*n].notes = NULL;

    sauvegarder(tab, *n);

    printf("Etudiant supprime !\n");
}

// Trier par moyenne decroissante
void trierEtudiants(Etudiant tab[], int n) {
    int i, j;
    Etudiant temp;

    if (n == 0) {
        printf("Il n'y a aucun etudiant a trier.\n");
        return;
    }

    for (i = 0; i < n - 1; i++) {
        for (j = 0; j < n - 1 - i; j++) {
            if (tab[j].moyenne < tab[j + 1].moyenne) {
                temp = tab[j];
                tab[j] = tab[j + 1];
                tab[j + 1] = temp;
            }
        }
    }

    sauvegarder(tab, n);

    printf("Tri effectue !\n");
}

// Sauvegarder les donnees dans un fichier binaire
void sauvegarder(Etudiant tab[], int n) {
    FILE *f;
    int i;

    f = fopen("etudiants.bin", "wb");
    if (f == NULL) {
        printf("Erreur d'ouverture du fichier !\n");
        return;
    }

    fwrite(&n, sizeof(int), 1, f);
    fwrite(&NB_NOTES, sizeof(int), 1, f);

    for (i = 0; i < n; i++) {
        fwrite(&tab[i].identifiant, sizeof(int), 1, f);
        fwrite(tab[i].nomPrenom, sizeof(tab[i].nomPrenom), 1, f);
        fwrite(tab[i].filiere, sizeof(tab[i].filiere), 1, f);
        fwrite(tab[i].notes, sizeof(float), NB_NOTES, f);
        fwrite(&tab[i].moyenne, sizeof(float), 1, f);
    }

    fclose(f);
}

// Charger les donnees depuis le fichier binaire
void charger(Etudiant tab[], int *n) {
    FILE *f;
    int i, nbNotes;

    *n = 0;

    f = fopen("etudiants.bin", "rb");
    if (f == NULL)
        return;

    if (fread(n, sizeof(int), 1, f) != 1 ||
        fread(&nbNotes, sizeof(int), 1, f) != 1 ||
        *n < 0 || *n > MAX ||
        nbNotes <= 0 || nbNotes > MAX_NOTES) {
        *n = 0;
        fclose(f);
        return;
    }

    NB_NOTES = nbNotes;

    for (i = 0; i < *n; i++) {
        tab[i].notes = (float *) malloc(NB_NOTES * sizeof(float));
        if (tab[i].notes == NULL)
            break;

        if (fread(&tab[i].identifiant, sizeof(int), 1, f) != 1 || fread(tab[i].nomPrenom, sizeof(tab[i].nomPrenom), 1, f) != 1 || fread(tab[i].filiere, sizeof(tab[i].filiere), 1, f) != 1 || fread(tab[i].notes, sizeof(float), NB_NOTES, f) != NB_NOTES || fread(&tab[i].moyenne, sizeof(float), 1, f) != 1) {
            free(tab[i].notes);
            tab[i].notes = NULL;
            break;
        }
    }

    // Si la lecture s'est arretee avant la fin : on annule tout
    if (i != *n) {
        int j;
        for (j = 0; j < i; j++) {
            free(tab[j].notes);
            tab[j].notes = NULL;
        }
        *n = 0;
        NB_NOTES = 0;
    }

    fclose(f);
}

// Programme principal
int main() {
    Etudiant tab[MAX];
    int n = 0;
    int choix, i, id, pos, nb;

    for (i = 0; i < MAX; i++)
        tab[i].notes = NULL;

    charger(tab, &n);

    // Si le fichier n'existe pas, on demande le nombre de notes
    while (NB_NOTES == 0) {
        printf("Donner le nombre de notes par etudiant : ");
        if (!lireEntier(&nb)) {
            printf("Saisie invalide !\n");
        } else if (nb <= 0 || nb > MAX_NOTES) {
            printf("Donner un nombre entre 1 et %d !\n", MAX_NOTES);
        } else {
            NB_NOTES = nb;
        }
    }

    printf("\nNombre d'etudiants charges : %d\n", n);

    do {
        printf("\n_____ GESTION DES ETUDIANTS _____\n");
        printf("1. Ajouter un etudiant\n2. Afficher la liste des etudiants\n3. Rechercher un etudiant par identifiant\n4. Modifier un etudiant\n5. Supprimer un etudiant\n");
        printf("6. Calculer la moyenne d'un etudiant\n7. Trier les etudiants selon la moyenne\n0. Quitter\n");
        printf("Votre choix : ");
        if (!lireEntier(&choix)) {
            printf("Choix invalide !\n");
            choix = -1;
            continue;
        }

        switch (choix) {
            case 1:
                ajouterEtudiant(tab, &n);
                break;

            case 2:
                afficherEtudiants(tab, n);
                break;

            case 3:
                printf("Identifiant recherche : ");
                if (!lireEntier(&id)) {
                    printf("Identifiant invalide !\n");
                    break;
                }
                pos = rechercherEtudiant(tab, n, id);
                if (pos != -1)
                    afficherEtudiants(&tab[pos], 1);
                else
                    printf("Etudiant introuvable !\n");
                break;

            case 4:
                modifierEtudiant(tab, n);
                break;

            case 5:
                supprimerEtudiant(tab, &n);
                break;

            case 6:
                printf("Identifiant : ");
                if (!lireEntier(&id)) {
                    printf("Identifiant invalide !\n");
                    break;
                }
                pos = rechercherEtudiant(tab, n, id);
                if (pos != -1) {
                    calculerMoyenne(&tab[pos]);
                    printf("Moyenne : %.2f\n", tab[pos].moyenne);
                    sauvegarder(tab, n);
                } else {
                    printf("Etudiant introuvable !\n");
                }
                break;

            case 7:
                trierEtudiants(tab, n);
                afficherEtudiants(tab, n);
                break;

            case 0:
                sauvegarder(tab, n);
                printf("Fin du programme.\n");
                break;

            default:
                printf("Choix invalide !\n");
        }

    } while (choix != 0);

    libererMemoire(tab, n);

    return 0;
}
