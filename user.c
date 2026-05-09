#include "user.h"
#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include <sys/socket.h>

/** accepter une connection TCP depuis la socket d'écoute sl et retourner un
 * pointeur vers un struct user, dynamiquement alloué et convenablement
 * initialisé */
struct user *user_accept(int sl)
{
	struct user *u= malloc(sizeof(struct user));
	if (u==NULL){
		return NULL;
	}
	u->address=malloc(sizeof(struct sockaddr));
	if (u->address==NULL){
		free(u);
		return NULL;
	}
	u->addr_len=sizeof(struct sockaddr);
	int s=accept(sl,(u->address), &u->addr_len);
	if (s<0){
		perror("accept");
		return NULL;
	}
	u->sock=s;
	/* pour éviter les warnings de variable non utilisée */
	return u;
}

/** libérer toute la mémoire associée à user */
void user_free(struct user *user)
{
	if (user==NULL){
		return;
	}
	close(user->sock);
	free(user->address);
	free(user);
	/* pour éviter les warnings de variable non utilisée */
	user = NULL;
}
