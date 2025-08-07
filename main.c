#include <stdio.h>
#include <stdlib.h>
#include "fonctions.h"


extern Utilisateur utilisateurs[];
extern const int NOMBRE_UTILISATEURS;

int main() {
    int numero_compte_saisi;
    int index_utilisateur;
    int tentatives_compte = 0;

    
    charger_donnees_utilisateurs();

   
    while (tentatives_compte < 3) {
        afficher_message_accueil();
        printf("Tentative %d/3 - Numero de compte : ", tentatives_compte + 1);
        numero_compte_saisi = saisir_entier_securise();

        index_utilisateur = verifier_numero_compte(numero_compte_saisi, utilisateurs, NOMBRE_UTILISATEURS);

        if (index_utilisateur != -1) {
            printf("\nNumero de compte correct !\n");

           
            int tentatives_mdp = 0;
            while (tentatives_mdp < 3) {
                int mot_de_passe_saisi;
                printf("Tentative %d/3 - Mot de passe : ", tentatives_mdp + 1);
                mot_de_passe_saisi = saisir_entier_securise();

                if (verifier_mot_de_passe(mot_de_passe_saisi, utilisateurs[index_utilisateur].mot_de_passe)) {
                    printf("Mot de passe correct ! Connexion reussie.\n");
                    afficher_menu_principal(index_utilisateur, utilisateurs);
                    
                  
                    sauvegarder_donnees_utilisateurs();
                    return 0; 
                } else {
                    printf("Mot de passe incorrect. Veuillez reessayer.\n");
                    tentatives_mdp++;
                }
            }

          
            printf("\nNombre de tentatives de mot de passe epuise. Retour au menu de connexion.\n");
            tentatives_compte++;
        } else {
            printf("Numero de compte incorrect. Veuillez reessayer.\n");
            tentatives_compte++;
        }
    }

    printf("\nNombre de tentatives de compte epuise. Le programme va se fermer.\n");
 
    sauvegarder_donnees_utilisateurs();
    return 0;
}
