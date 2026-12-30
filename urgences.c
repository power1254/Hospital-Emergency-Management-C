#include "urgences.h"

Patient* creer_patient(int id, const char *nom, const char *heure, int urgence, const char *service) {
    Patient *p = (Patient*)malloc(sizeof(Patient));
    if (!p) return NULL;
    p->id = id;
    strncpy(p->nom, nom, 49);
    p->nom[49] = '\0';
    strncpy(p->heure_arrivee, heure, 9);
    p->heure_arrivee[9] = '\0';
    p->niveau_urgence = urgence;
    strncpy(p->service, service, 39);
    p->service[39] = '\0';
    strcpy(p->etat, "Waiting");
    p->suivant = NULL;
    return p;
}

int existe_id(Patient *tete, int id) {
    Patient *courant = tete;
    while (courant != NULL) {
        if (courant->id == id) return 1;
        courant = courant->suivant;
    }
    return 0;
}

void inserer_trie(Patient **tete, Patient *nouveau) {
    if (nouveau == NULL) return;
    nouveau->suivant = NULL;

    if (*tete == NULL || nouveau->niveau_urgence < (*tete)->niveau_urgence) {
        nouveau->suivant = *tete;
        *tete = nouveau;
        return;
    }

    Patient *courant = *tete;
    while (courant->suivant != NULL && courant->suivant->niveau_urgence <= nouveau->niveau_urgence) {
        courant = courant->suivant;
    }

    nouveau->suivant = courant->suivant;
    courant->suivant = nouveau;
}

void liberer_liste(Patient **tete) {
    Patient *courant = *tete;
    while (courant != NULL) {
        Patient *temp = courant;
        courant = courant->suivant;
        free(temp);
    }
    *tete = NULL;
}

int ajouter_patient_gui(Patient **tete, int id, const char *nom, const char *heure, int urgence, const char *service) {
    if (id <= 0 || urgence < 1 || urgence > 3 || strlen(nom) == 0) return -1;
    if (existe_id(*tete, id)) return 0;

    Patient *nouveau = creer_patient(id, nom, heure, urgence, service);
    if (!nouveau) return -2;

    inserer_trie(tete, nouveau);
    return 1;
}

Patient* prendre_en_charge_gui(Patient **tete, StatsGlobales *stats) {
    if (*tete == NULL) return NULL;
    Patient *traite = *tete;
    *tete = (*tete)->suivant;
    traite->suivant = NULL;
    strcpy(traite->etat, "In Consultation");
    stats->nb_pris_en_charge++;
    return traite;
}

int supprimer_patient(Patient **tete, int id) {
    if (*tete == NULL) return 0;
    Patient *courant = *tete, *precedent = NULL;

    while (courant != NULL && courant->id != id) {
        precedent = courant;
        courant = courant->suivant;
    }
    if (courant == NULL) return 0;

    if (precedent == NULL) *tete = courant->suivant;
    else precedent->suivant = courant->suivant;

    free(courant);
    return 1;
}

int modifier_urgence(Patient **tete, int id, int nouvelle_urgence) {
    if (nouvelle_urgence < 1 || nouvelle_urgence > 3 || *tete == NULL) return -1;

    Patient *courant = *tete, *precedent = NULL;
    while (courant != NULL && courant->id != id) {
        precedent = courant;
        courant = courant->suivant;
    }
    if (courant == NULL) return 0;

    if (precedent == NULL) *tete = courant->suivant;
    else precedent->suivant = courant->suivant;

    courant->niveau_urgence = nouvelle_urgence;
    inserer_trie(tete, courant);
    return 1;
}

Patient* rechercher_patient_ptr(Patient *tete, int id) {
    Patient *courant = tete;
    while (courant != NULL) {
        if (courant->id == id) return courant;
        courant = courant->suivant;
    }
    return NULL;
}

int compter_patients(Patient *tete) {
    int count = 0;
    while (tete != NULL) {
        count++;
        tete = tete->suivant;
    }
    return count;
}

void separer_patients(Patient **tete, Patient **liste_critique, Patient **liste_autres) {
    liberer_liste(liste_critique);
    liberer_liste(liste_autres);

    Patient *fin_crit = NULL, *fin_autres = NULL, *courant = *tete;
    while (courant != NULL) {
        Patient *suiv = courant->suivant;
        courant->suivant = NULL;

        if (courant->niveau_urgence == 1) {
            if (*liste_critique == NULL) *liste_critique = fin_crit = courant;
            else { fin_crit->suivant = courant; fin_crit = courant; }
        } else {
            if (*liste_autres == NULL) *liste_autres = fin_autres = courant;
            else { fin_autres->suivant = courant; fin_autres = courant; }
        }
        courant = suiv;
    }
    *tete = NULL;
}

Patient* fusionner_listes(Patient **liste1, Patient **liste2) {
    Patient *resultat = NULL, *fin = NULL;

    while (*liste1 != NULL && *liste2 != NULL) {
        Patient *choisi = NULL;
        if ((*liste1)->niveau_urgence <= (*liste2)->niveau_urgence) {
            choisi = *liste1;
            *liste1 = (*liste1)->suivant;
        } else {
            choisi = *liste2;
            *liste2 = (*liste2)->suivant;
        }
        choisi->suivant = NULL;

        if (existe_id(resultat, choisi->id)) {
            free(choisi);
        } else {
            if (resultat == NULL) resultat = fin = choisi;
            else { fin->suivant = choisi; fin = choisi; }
        }
    }

    Patient *reste = (*liste1 != NULL) ? *liste1 : *liste2;
    while (reste != NULL) {
        Patient *suiv = reste->suivant;
        reste->suivant = NULL;
        if (existe_id(resultat, reste->id)) {
            free(reste);
        } else {
            if (resultat == NULL) resultat = fin = reste;
            else { fin->suivant = reste; fin = reste; }
        }
        reste = suiv;
    }

    *liste1 = NULL;
    *liste2 = NULL;
    return resultat;
}

Patient* rechercher_k_ieme_fin_ptr(Patient *tete, int k) {
    if (tete == NULL || k <= 0) return NULL;
    Patient *rapide = tete, *lent = tete;

    for (int i = 0; i < k; i++) {
        if (rapide == NULL) return NULL;
        rapide = rapide->suivant;
    }
    while (rapide != NULL) {
        rapide = rapide->suivant;
        lent = lent->suivant;
    }
    return lent;
}

int supprimer_doublons(Patient **tete) {
    Patient *courant = *tete;
    int supprimes = 0;
    while (courant != NULL) {
        Patient *verif = courant;
        while (verif->suivant != NULL) {
            if (verif->suivant->id == courant->id) {
                Patient *doublon = verif->suivant;
                verif->suivant = doublon->suivant;
                free(doublon);
                supprimes++;
            } else {
                verif = verif->suivant;
            }
        }
        courant = courant->suivant;
    }
    return supprimes;
}

void urgence_plus_frequente_str(Patient *tete, char *buffer, size_t max_len) {
    if (tete == NULL) {
        snprintf(buffer, max_len, "No patients");
        return;
    }
    int c1 = 0, c2 = 0, c3 = 0;
    while (tete != NULL) {
        if (tete->niveau_urgence == 1) c1++;
        else if (tete->niveau_urgence == 2) c2++;
        else if (tete->niveau_urgence == 3) c3++;
        tete = tete->suivant;
    }
    int max = c1;
    if (c2 > max) max = c2;
    if (c3 > max) max = c3;

    snprintf(buffer, max_len, "%s%s%s (%d)",
             (c1 == max) ? "[Lvl 1: Critical] " : "",
             (c2 == max) ? "[Lvl 2: Urgent] " : "",
             (c3 == max) ? "[Lvl 3: Normal] " : "", max);
}

int sauvegarder_donnees(Patient *tete, StatsGlobales stats, const char *nom_fichier) {
    FILE *f = fopen(nom_fichier, "w");
    if (!f) return 0;
    fprintf(f, "%d\n", stats.nb_pris_en_charge);
    while (tete != NULL) {
        fprintf(f, "%d;%s;%s;%d;%s;%s\n",
                tete->id, tete->nom, tete->heure_arrivee,
                tete->niveau_urgence, tete->service, tete->etat);
        tete = tete->suivant;
    }
    fclose(f);
    return 1;
}

int charger_donnees(Patient **tete, StatsGlobales *stats, const char *nom_fichier) {
    FILE *f = fopen(nom_fichier, "r");
    if (!f) return 0;
    liberer_liste(tete);
    if (fscanf(f, "%d\n", &stats->nb_pris_en_charge) != 1) stats->nb_pris_en_charge = 0;

    int id, urgence;
    char nom[50], heure[10], service[40], etat[20];
    while (fscanf(f, "%d;%49[^;];%9[^;];%d;%39[^;];%19[^\n]\n",
                  &id, nom, heure, &urgence, service, etat) == 6) {
        Patient *p = creer_patient(id, nom, heure, urgence, service);
        if (p != NULL) {
            strcpy(p->etat, etat);
            inserer_trie(tete, p);
        }
    }
    fclose(f);
    return 1;
}