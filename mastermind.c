#include <stdio.h>
#include <stdlib.h>

/* Verifier les repetitions pour le niveau 1*/
int check_doublon(int code[]) {
    int i, j;
    for (i = 0; i < 5; i++) {
        for (j = i + 1; j < 5; j++) {
            if (code[i] == code[j]) return 1;

        }
    }
    return 0;
}

/*saisie du code secret par Joueur 1*/
void saisir_secret(int secret[], int niv) {
    int valide = 0;
    int i;

    while (valide == 0) {
        printf("[Joueur 1] Entrez le code secret de 5 chiffres : \n");
        for (i = 0; i < 5; i++) {
            scanf("%1d", &secret[i]);
        }

        if (niv == 1 && check_doublon(secret) == 1) {
            printf("Erreur : Au niveau 1, tous les chiffres doivent etre distincts !\n");
        } else {
            valide = 1;
        }
    }

    /* effacer l'ecran pour cacher le code*/
    for(i = 0; i < 50; i++) printf("\n");
    printf("--- Le code a ete enregistre. Au tour du Joueur 2 ! ---\n");
    getchar();
}

/*les bien palacer et les mal aussi*/
int verifier(int secret[], int prop[]) {
    int bien = 0,mal = 0;
    int tmp_s[5], tmp_p[5]; /*copies*/
    int i, j;

    for(i = 0; i < 5; i++) {
        tmp_s[i] = secret[i];
        tmp_p[i] = prop[i];
    }
    /*bien places*/
    for (i = 0; i < 5; i++) {
        if (tmp_p[i] == tmp_s[i]) {
            bien++;
            tmp_s[i] = -10;
            tmp_p[i] = -10;
        }
    }
    /*mal places*/
    for (i = 0; i < 5; i++) {
        if (tmp_p[i] != -10) {
            for (j = 0; j < 5; j++) {
                if (tmp_s[j] != -10 && tmp_p[i] == tmp_s[j]) {
                    mal++;
                    tmp_s[j] = -10;
                    break;
                }
            }
        }
    }
    printf("Resultat : %d bien places, %d mal places.\n", bien, mal);

    if (bien == 5) return 1;
    else return 0;
}

/*option joker */
void option_joker(int secret[], int *essais) {
    int i,choix, ch, trouve;

    printf("--- OPTION JOKER DISPONIBLE ---\n");
    printf("1. Reveler un chiffre a une position (Coute 3 essais)\n");
    printf("2. Savoir quel chiffre n'est pas dans le code (Coute 5 essais)\n");
    printf("Votre choix (1 ou 2) ? : ");
    scanf("%d", &choix);

    if (choix == 1) {
        int pos;
        printf("Quelle position voulez-vous reveler (1 a 5) ? ");
        scanf("%d", &pos);

        if (pos >= 1 && pos <= 5) {
            printf("Le chiffre a la position %d est : %d\n", pos, secret[pos - 1]);
            *essais = *essais - 3;
            printf("--> Il vous reste %d essais.\n", *essais);
        }
    } else if (choix == 2) {
        int exclu = -1;
        for (ch = 0; ch <= 9; ch++) {
            trouve = 0;
            for (i = 0; i < 5; i++) {
                if (secret[i] == ch) {
                    trouve = 1;
                    break;
                }
            }
            if (trouve == 0) {
                exclu = ch;
                break;
            }
        }
         if (exclu != -1) printf("Indice : Le chiffre %d n'est PAS dans le code.\n", exclu);
        *essais = *essais - 5;
        printf("--> Il vous reste %d essais.\n", *essais);
    }
}

/* sauvegarde fichier*/
void save_score(char nom[], int score) {
    FILE *f;
    char best_nom[50];
    int best_score = 100;

    /*lecture record*/
    f = fopen("meilleur_score.txt", "r");
    if (f != NULL) {
        fscanf(f, "%s %d", best_nom, &best_score);
        fclose(f);
        printf("\n--- Record actuel : %s avec %d essais ---\n", best_nom, best_score);
    }

    /*ecriture*/
    if (score < best_score) {
        printf("BRAVO ! Vous avez battu le record !\n");
        f = fopen("meilleur_score.txt", "w");
        if (f != NULL) {
            fprintf(f, "%s %d", nom, score);
            fclose(f);
        }
    } else {
        /*historique*/
        f = fopen("historique.txt", "a");
        if (f != NULL) {
            fprintf(f, "Joueur: %s | Essais: %d\n", nom, score);
            fclose(f);
        }
    }
}

int main() {
    int secret[5], prop[5];
    int niv,i;
    int max_essais = 20;
    int tent = 0, gagne = 0, joker_used = 0;
    char nom[50];

    printf("==========================================\n");
    printf("       BIENVENU AU JEU MASTERMIND        \n");
    printf("==========================================\n");

    /*choix niveau*/
    do {
        printf("\nChoix du niveau :\n");
        printf("1. Debutant (Chiffres distincts)\n");
        printf("2. Expert (Repetitions possibles)\n");
        printf("Votre choix : ");
        scanf("%d", &niv);
        if (niv != 1 && niv != 2) printf("Erreur : Veuillez choisir 1 ou 2 !\n");
    } while (niv != 1 && niv != 2);

    saisir_secret(secret, niv);
    printf("-->Vous avez dans le niveau: %d\n",niv);
    printf("Nom du Joueur 2 : ");
    scanf("%s", nom);

    while (tent < max_essais && gagne == 0) {
        printf("\n--- Tentative %d / %d ---\n", tent + 1, max_essais);

/* joker a la 10eme */
        if (tent >= 9 && joker_used == 0) {
            char rep;
            printf("Voulez-vous utiliser le JOKER ? (o/n) : ");

            scanf(" %c", &rep);

            if (rep == 'o' || rep == 'O') {
                option_joker(secret, &max_essais);
                joker_used = 1;
            }
            else if (rep == 'n' || rep == 'N') {
                printf("--> Courage ! Vous avez choisi de continuer sans aide.\n");
            }
        }

        printf("Entrez votre proposition (5 chiffres) :");
        for (i = 0; i < 5; i++) {
            scanf("%1d", &prop[i]);
        }

        gagne = verifier(secret, prop);
        tent++;
    }

    /*le code pour gagne*/
    if (gagne == 1) {
        printf("\n==========================================\n");
        printf(" FELICITATIONS %s ! Code trouve en %d essais.\n", nom, tent);
        printf("==========================================\n");
        save_score(nom, tent);
    } else {
        printf("\n==========================================\n");
        printf(" PERDU ! Nombre maximum d'essais atteint.\n");
        printf(" Le code secret etait : ");
        for(i=0; i<5; i++) printf("%d", secret[i]);
        printf("\n==========================================\n");
    }

    return 0;
}
