#include <stdio.h>
#include <stdlib.h>
#include <string.h>


#define MAX_LIVRES 100


typedef struct {
    int id;
    char titre[100];
    char auteur[100];
    int emprunte;
}
Livre;

Livre bibliotheque[MAX_LIVRES];
int nbLivres = 0;




int main() {
    int choix;


    chargerLivres("bibliotheque.txt");

    do {
        printf("***** Bienvenu(e) dans la bibliotheque Keneth's space *****\n");
        printf("1. Ajouter un Livre\n");
        printf("2. Lister les Livres\n");
        printf("3. Rechercher un Livre par Titre\n");
        printf("4. Emprunter/Retourner un Livre\n");
        printf("5. Quitter le Programme\n");
        printf("Votre choix : ");
        scanf("%d", &choix);
        while(getchar() != '\n');

        switch(choix) {
            case 1:
                ajouterLivre();
                break;
            case 2:
                listerLivres();
                break;
            case 3:
                rechercherLivre();
                break;
            case 4:
                changerStatutLivre();
                break;
            case 5:
                sauvegarderLivres("bibliotheque.txt");
                printf("Au revoir !\n");
                break;
            default:
                printf("Choix invalide, veuillez réessayer.\n");
                break;
        }
    } while(choix != 5);

    return 0;
}


void chargerLivres(const char *nomFichier) {
    FILE *fichier = fopen(nomFichier, "r");
    if (fichier == NULL) {
        return;
    }
    char ligne[256];
    while (fgets(ligne, sizeof(ligne), fichier) != NULL && nbLivres < MAX_LIVRES) {
        char *token = strtok(ligne, "|");
        if (token != NULL)
            bibliotheque[nbLivres].id = atoi(token);

        token = strtok(NULL, "|");
        if (token != NULL) {
            strcpy(bibliotheque[nbLivres].titre, token);
            bibliotheque[nbLivres].titre[strcspn(bibliotheque[nbLivres].titre, "\n")] = '\0';
        }

        token = strtok(NULL, "|");
        if (token != NULL) {
            strcpy(bibliotheque[nbLivres].auteur, token);
            bibliotheque[nbLivres].auteur[strcspn(bibliotheque[nbLivres].auteur, "\n")] = '\0';
        }

        token = strtok(NULL, "|");
        if (token != NULL)
            bibliotheque[nbLivres].emprunte = atoi(token);

        nbLivres++;
    }
    fclose(fichier);
}

void sauvegarderLivres(const char *nomFichier) {
    FILE *fichier = fopen(nomFichier, "w");
    if (fichier == NULL) {
        printf("Erreur : impossible d'ouvrir le fichier de sauvegarde.\n");
        return;
    }
    int i;
    for(i = 0; i < nbLivres; i++) {
        fprintf(fichier, "%d|%s|%s|%d\n",
                bibliotheque[i].id,
                bibliotheque[i].titre,
                bibliotheque[i].auteur,
                bibliotheque[i].emprunte);
    }
    fclose(fichier);
}
void ajouterLivre() {
    if (nbLivres >= MAX_LIVRES) {
        printf("La bibliothèque est pleine.\n");
        return;
    }
    Livre nouveau;
    printf("Entrez l'identifiant unique : ");
    scanf("%d", &nouveau.id);
    while(getchar() != '\n');

    printf("Entrez le titre du livre : ");
    fgets(nouveau.titre, sizeof(nouveau.titre), stdin);
    nouveau.titre[strcspn(nouveau.titre, "\n")] = '\0';

    printf("Entrez le nom de l'auteur : ");
    fgets(nouveau.auteur, sizeof(nouveau.auteur), stdin);
    nouveau.auteur[strcspn(nouveau.auteur, "\n")] = '\0';

    int statut;
    printf("Entrez le statut (0 pour disponible, 1 pour emprunté) : ");
    scanf("%d", &statut);
    nouveau.emprunte = statut;
    while(getchar() != '\n');

    bibliotheque[nbLivres++] = nouveau;
    printf("Livre ajouté avec succès !\n");
}
void listerLivres() {
    if (nbLivres == 0) {
        printf("Aucun livre dans la bibliothèque.\n");
        return;
    }
    int i;
    printf("\nListe des livres :\n");
    for(i = 0; i < nbLivres; i++) {
        printf("ID : %d, Titre : %s, Auteur : %s, Statut : %s\n",
               bibliotheque[i].id,
               bibliotheque[i].titre,
               bibliotheque[i].auteur,
               bibliotheque[i].emprunte ? "Emprunté" : "Disponible");
    }
}
void rechercherLivre() {
    char titreRecherche[100];
    printf("Entrez le titre à rechercher : ");
    fgets(titreRecherche, sizeof(titreRecherche), stdin);
    titreRecherche[strcspn(titreRecherche, "\n")] = '\0';

    int trouve = 0;
    int i;
    for(i = 0; i < nbLivres; i++) {
        if(strcmp(titreRecherche, bibliotheque[i].titre) == 0) {
            printf("\nLivre trouvé :\n");
            printf("ID : %d, Titre : %s, Auteur : %s, Statut : %s\n",
                   bibliotheque[i].id,
                   bibliotheque[i].titre,
                   bibliotheque[i].auteur,
                   bibliotheque[i].emprunte ? "Emprunté" : "Disponible");
            trouve = 1;
            break;
        }
    }
    if (!trouve) {
        printf("Aucun livre ne correspond à ce titre.\n");
    }
}

void changerStatutLivre() {
    int idRecherche;
    printf("Entrez l'identifiant du livre : ");
    scanf("%d", &idRecherche);
    while(getchar() != '\n');

    int trouve = 0;
    int i;
    for(i = 0; i < nbLivres; i++) {
        if(bibliotheque[i].id == idRecherche) {
            trouve = 1;
            if(bibliotheque[i].emprunte == 1) {
                bibliotheque[i].emprunte = 0;
                printf("Le livre '%s' est maintenant disponible.\n", bibliotheque[i].titre);
            } else {
                bibliotheque[i].emprunte = 1;
                printf("Le livre '%s' a été emprunté.\n", bibliotheque[i].titre);
            }
            break;
        }
    }
    if (!trouve) {
        printf("Aucun livre avec cet identifiant n'a été trouvé dans la bobliothèque.\n");
    }
}
