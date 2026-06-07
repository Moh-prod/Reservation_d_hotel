/**
 * ============================================================
 *  HOTEL PRESTIGE — clients.h
 * ============================================================
 */
#ifndef CLIENTS_H
#define CLIENTS_H

#include "types.h"

void afficher_client(const Client *c);
void afficher_tous_clients(void);
void afficher_clients_fideles(void);       /* Triés par nb séjours */
void rechercher_client_par_nom(const char *nom);
void menu_clients(void);

#endif /* CLIENTS_H */
