#ifndef URGENCES_H
#define URGENCES_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* Patient structure (Singly Linked List Node) */
typedef struct Patient {
    int id;
    char nom[50];
    char heure_arrivee[10];
    int niveau_urgence; /* 1: Critical, 2: Urgent, 3: Normal */
    char service[40];
    char etat[20];      /* "Waiting", "In Consultation", "Treated" */
    struct Patient *suivant;
} Patient;

/* Structure to track global statistics */
typedef struct {
    int nb_pris_en_charge;
} StatsGlobales;

/* Utility functions */
Patient* creer_patient(int id, const char *nom, const char *heure, int urgence, const char *service);
int existe_id(Patient *tete, int id);
void inserer_trie(Patient **tete, Patient *nouveau);
void liberer_liste(Patient **tete);

/* Part 1: Patient Management */
int ajouter_patient_gui(Patient **tete, int id, const char *nom, const char *heure, int urgence, const char *service);
Patient* prendre_en_charge_gui(Patient **tete, StatsGlobales *stats);
int supprimer_patient(Patient **tete, int id);
int modifier_urgence(Patient **tete, int id, int nouvelle_urgence);
Patient* rechercher_patient_ptr(Patient *tete, int id);
int compter_patients(Patient *tete);

/* Part 2: Advanced Manipulations */
void separer_patients(Patient **tete, Patient **liste_critique, Patient **liste_autres);
Patient* fusionner_listes(Patient **liste1, Patient **liste2);
Patient* rechercher_k_ieme_fin_ptr(Patient *tete, int k);
int supprimer_doublons(Patient **tete);
void urgence_plus_frequente_str(Patient *tete, char *buffer, size_t max_len);

/* Part 3: File Persistence */
int sauvegarder_donnees(Patient *tete, StatsGlobales stats, const char *nom_fichier);
int charger_donnees(Patient **tete, StatsGlobales *stats, const char *nom_fichier);

#endif