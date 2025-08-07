#include <stdio.h>
#include <stdlib.h>
#include "fonctions.h"

// Données des 3 utilisateurs avec leurs comptes et montants
Utilisateur utilisateurs[3] = {
    {12345, 1111, 1500.50},
    {67890, 2222, 500.00},
    {11223, 3333, 120.75}
};

const int NOMBRE_UTILISATEURS = 3;


void vider_buffer_clavier() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}



int saisir_entier_securise() {
    int valeur;
    int resultat_scan;
    
    while (1) { // Boucle infinie pour s'assurer d'obtenir une entrée valide
        // scanf essaie de lire un nombre entier.
      
        resultat_scan = scanf("%d", &valeur);
        
        // Après chaque tentative de lecture, on vide le buffer pour éviter les bugs
        // si l'utilisateur entre du texte non valide ou juste 'Entrée'.
        vider_buffer_clavier();

        if (resultat_scan == 1) {
            return valeur; // La saisie est valide, on renvoie la valeur et on quitte la fonction.
        } else {
            // La saisie est invalide (par exemple, des lettres) ou vide (seulement 'Entrée').
            // On affiche un message d'erreur.
            printf("Entree invalide. Veuillez saisir un nombre entier.\n");
            // La boucle continue et redemande une nouvelle saisie.
        }
    }
}

// Fonction pour afficher le message de bienvenue
void afficher_message_accueil() {
    printf("---------------------------------------------\n");
    printf("  Bienvenue cher utilisateur !\n");
    printf("  Veuillez entrer votre numero de compte.\n");
    printf("  Attention, vous avez 3 essais.\n");
    printf("---------------------------------------------\n");
}

// Fonction pour trouver le compte par son numéro
// Retourne l'index de l'utilisateur ou -1 si non trouvé
int verifier_numero_compte(int numero_saisi, Utilisateur utilisateurs[], int taille) {
    for (int i = 0; i < taille; i++) {
        if (utilisateurs[i].numero_compte == numero_saisi) {
            return i; 
        }
    }
    return -1; 
}

// Fonction pour vérifier le mot de passe
// Retourne 'true' si le mot de passe est correct, 'false' sinon.
bool verifier_mot_de_passe(int mot_de_passe_saisi, int mot_de_passe_correct) {
    return mot_de_passe_saisi == mot_de_passe_correct;
}

// Fonction pour afficher le solde du compte
void afficher_consultation(int index_utilisateur, Utilisateur utilisateurs[]) {
    int choix_consultation;
    do {
        printf("\nVotre solde est de: %.2f\n", utilisateurs[index_utilisateur].montant_compte);
        printf("1. Precedent\n");
        printf("2. Quitter\n");
        printf("Veuillez entrer votre choix : ");
        choix_consultation = saisir_entier_securise();
        if (choix_consultation == 2) {
            printf("Merci d'avoir utilise nos services. Au revoir !\n");
            exit(0);
        }
    } while (choix_consultation != 1);
}

// Fonction pour gérer le retrait
void afficher_retrait(int index_utilisateur, Utilisateur utilisateurs[]) {
    double montant_a_retirer;
    int choix_retrait;

    // Boucle pour permettre plusieurs retraits ou annuler
    while(true) {
        printf("\nVotre solde actuel est de: %.2f\n", utilisateurs[index_utilisateur].montant_compte);
        printf("Veuillez entrer le montant a retirer (ou 0 pour annuler) : ");
        
        int resultat_scan = scanf("%lf", &montant_a_retirer);
        vider_buffer_clavier();

        if (resultat_scan != 1) {
            printf("Entree invalide. Veuillez saisir un nombre.\n");
            continue; // Recommence la boucle
        }

        if (montant_a_retirer == 0) {
            printf("Retrait annule.\n");
            return; // Revient au menu principal
        }
        
        if (montant_a_retirer > 0) {
            if (montant_a_retirer > utilisateurs[index_utilisateur].montant_compte) {
                printf("Fonds insuffisants.\n");
            } else {
                utilisateurs[index_utilisateur].montant_compte -= montant_a_retirer;
                printf("Retrait de %.2f effectue avec succes.\n", montant_a_retirer);
                printf("Votre nouveau solde est de: %.2f\n", utilisateurs[index_utilisateur].montant_compte);
            }
        } else {
            printf("Montant invalide. Veuillez saisir un nombre positif.\n");
        }

        // Options après une tentative de retrait
        printf("\n1. Effectuer un autre retrait\n");
        printf("2. Precedent\n");
        printf("3. Quitter\n");
        printf("Veuillez entrer votre choix : ");
        choix_retrait = saisir_entier_securise();

        if (choix_retrait == 3) {
            printf("Merci d'avoir utilise nos services. Au revoir !\n");
            exit(0);
        }
        if (choix_retrait == 2) {
            
            return; // Revient au menu principal
        }
    }
}

// Fonction pour afficher le menu principal (après connexion)
void afficher_menu_principal(int index_utilisateur, Utilisateur utilisateurs[]) {
    int choix;
    
    do {
        printf("\n---------------------------------------------\n");
        printf("  MENU PRINCIPAL\n");
        printf("  1. Consultation du solde\n");
        printf("  2. Retrait\n");
        printf("  3. Quitter\n");
        printf("---------------------------------------------\n");
        printf("Veuillez entrer votre choix : ");
        
        choix = saisir_entier_securise();

        switch (choix) {
            case 1:
                afficher_consultation(index_utilisateur, utilisateurs);
                break;
            case 2:
                afficher_retrait(index_utilisateur, utilisateurs);
                break;
            case 3:
                printf("Merci d'avoir utilise nos services. Au revoir !\n");
                return; // Sort de la fonction
            default:
                printf("Choix invalide. Veuillez selectionner une option valide.\n");
        }
    } while (choix != 3);
}
