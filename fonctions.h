#include <stdbool.h>


typedef struct {
    int numero_compte;
    int mot_de_passe; 
    double montant_compte;
} Utilisateur;


void afficher_message_accueil();
int verifier_numero_compte(int numero_saisi, Utilisateur utilisateurs[], int taille);
bool verifier_mot_de_passe(int mot_de_passe_saisi, int mot_de_passe_correct);
void afficher_menu_principal(int index_utilisateur, Utilisateur utilisateurs[]);
void afficher_consultation(int index_utilisateur, Utilisateur utilisateurs[]);
void afficher_retrait(int index_utilisateur, Utilisateur utilisateurs[]);
void afficher_depot(int index_utilisateur, Utilisateur utilisateurs[]);
void vider_buffer_clavier();
int saisir_entier_securise();


void charger_donnees_utilisateurs();
void sauvegarder_donnees_utilisateurs();


void enregistrer_transaction(int numero_compte, const char* type_transaction, double montant);
void afficher_historique_transactions(int numero_compte);
