#include <unistd.h>
#include <sys/socket.h>
#include <fcntl.h>
#include <pthread.h>
#include <arpa/inet.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <signal.h>
#include "list/list.h"
#include "user.h"
#include "buffer/buffer.h"
#include "utils.h"

#define PORT_FREESCORD 4321
#define BUF_SIZE 513

pthread_mutex_t verrou;
int tube[2];
struct list *clts;

/** Gérer toutes les communications avec le client renseigné dans
 * user, qui doit être l'adresse d'une struct user */
void *handle_client(void *user);
/** Créer et configurer une socket d'écoute sur le port donné en argument
 * retourne le descripteur de cette socket, ou -1 en cas d'erreur */
int create_listening_sock(uint16_t port);

void *repeteur(void *arg);

int main(int argc, char *argv[])
{
	signal(SIGPIPE, SIG_IGN);
	pthread_mutex_init(&verrou,NULL);
	int sockfd=create_listening_sock(PORT_FREESCORD);
	if (sockfd<0){
		perror("create_listening_sock");
		return 1;
	}
	if(pipe(tube)<0){
		perror("pipe");
		return 1;
	}
	clts=list_create();
	pthread_t t1;
	pthread_create(&t1, NULL, repeteur, NULL);
	pthread_detach(t1);

	while(1){
		struct user *u=user_accept(sockfd);
		if(u==NULL){
			continue;
		}
		/******************* Q1 Exercice 7*****************/
		char *s="Bienvenue\r\n"
		"dans le serveur\r\n"
		"Comment je peux vous aider\r\n"
		"\r\n";
		write(u->sock, s, strlen(s));
		/* ************************************************ */

		/**************** Q3 Exercice 7******************** */
		char pseudo[BUF_SIZE];
		char msg[BUF_SIZE];
		struct buffer *buff=buff_create(u->sock,BUF_SIZE);
		if(buff==NULL){
			user_free(u);
			continue;
		}

		int test=0;
		while (!test){
			if(buff_fgets_crlf(buff, pseudo, BUF_SIZE)==NULL){
				buff_free(buff);
				user_free(u);
				test=1;
				break;
			}
			if(strncmp(pseudo, "nickname ", 9)!=0){
				strcpy(msg,"3 Commande ne commence pas par nickname\r\n");
				write(u->sock, msg, strlen(msg));
				continue;
			}
			char *name=pseudo+9;
			crlf_to_lf(name);
			name[strcspn(name,"\n")]='\0';
			if(strlen(name)>16){
				strcpy(msg, "2 Nickname trop long\r\n");
				write(u->sock, msg, strlen(msg));
				continue;
			}
			int ok=0;
			for(int i=0;i<strlen(name); i++){
				if(name[i]==':'){
					ok=1;
					break;
				}
			}
			if(ok){
				strcpy(msg,"2 Messsage interdit, contient le caractère :\r\n");
				write(u->sock, msg, strlen(msg));
				continue;
			}
			pthread_mutex_lock(&verrou);
			struct node *curr=clts->first;
			int pris=0;
			while (curr!=NULL){
				struct user *o=curr->elt;
				if (strcmp(name, o->nickname)==0){
					pris=1;
					break;
				}
				curr=curr->next;
			}
			pthread_mutex_unlock(&verrou);
			if(pris){
				strcpy(msg, "1 Nickname déjà pris par un autre utilisateur\r\n");
				write(u->sock, msg, strlen(msg));
				continue;
			}
			strcpy(u->nickname, name);
			strcpy(msg, "0 Nickname valide\r\n");
			write(u->sock, msg, strlen(msg));
			test=1;
		}
		buff_free(buff);

		/* *********************************************** */
		pthread_mutex_lock(&verrou);
		clts=list_add_first(clts,u);
		pthread_mutex_unlock(&verrou);
		pthread_t t;
		if (pthread_create(&t, NULL, handle_client, u)!=0){
			perror("Pthread_create");
			user_free(u);
			continue;
		}
		pthread_detach(t);
	}
	close(sockfd);
          
	/*int sockfd=create_listening_sock(PORT_FREESCORD);
	if (sockfd<0){
		perror("create_listening_sock");
		return 1;
	}
	while(1){
		struct user *u=user_accept(sockfd);
		if (u==NULL)
			continue;
		pthread_t t;
		if (pthread_create(&t, NULL, handle_client, u)!=0){
			perror("Pthread_create");
			user_free(u);
			continue;
		}
		pthread_detach(t);
	}
	close(sockfd);*/
      
	/*int sockfd=create_listening_sock(PORT_FREESCORD);
	if (sockfd<0){
		perror("create_listening_sock");
		return 1;
	}
	while (1){
		struct sockaddr_in sa_client;
		socklen_t sl=sizeof(sa_client);

		int s=accept(sockfd, (struct sockaddr *) & sa_client, &sl);
		if(s<0){
			perror("accept");
			continue;
		}
		char buf[BUF_SIZE];
		while(1){
			ssize_t n=read(s, buf, BUF_SIZE);
			if (n==0){
				printf("Client déconnecté \n");
				break;
			}
			if (n<0){
				perror("read");
				exit(1);
			}
			write(s, buf,n);
		}
		close(s);
	}*/
	return 0;
}

/*void *handle_client(void *clt)
{
	char buf[BUF_SIZE];
	struct user *u=clt;
	while(1){
		ssize_t n=read(u->sock, buf, BUF_SIZE);
		if (n==0){
			printf("Client déconnecté\n");
			break;
		}
		if (n<0){
			perror("read");
			break;
		}
		write(u->sock, buf,n);
	}
	user_free(u);
}*/

void *handle_client(void *clt){
	struct user *u=clt;
	char buf[BUF_SIZE];
	char message[1024];
	while(1){
		ssize_t n=read(u->sock,buf, BUF_SIZE);
		if (n==0){
			pthread_mutex_lock(&verrou);
			list_remove_element(clts, u);
			pthread_mutex_unlock(&verrou);
			printf("Client déconnecté: %s \n", u->nickname);
			user_free(u);
			return NULL;
		}
		if (n<0){
			perror("read");
			break;
		}
		snprintf(message, sizeof(message),"%s: %s\r\n", u->nickname, buf);
		write(tube[1], message, strlen(message));
	}
	user_free(u);
	return NULL;
}

void *repeteur(void *arg){
	char buf[BUF_SIZE];
	while(1){
		ssize_t n=read(tube[0], buf, BUF_SIZE);
		if (n<=0){
			perror("read");
			break;
		}
		pthread_mutex_lock(&verrou);
		struct node *cur=clts->first;
		while(cur!=NULL){
			struct user *u=cur->elt;
			write(u->sock, buf,n);
			cur=cur->next;
		}
		pthread_mutex_unlock(&verrou);
	}
	return NULL;
}

int create_listening_sock(uint16_t port)
{
	struct sockaddr_in sa={
		.sin_family=AF_INET,
		.sin_port=htons(port),
		.sin_addr.s_addr=htonl(INADDR_ANY)
	};
	int s=socket(AF_INET, SOCK_STREAM, 0);
	if(s<0){
		perror("socket");
		return -1;
	}
	int opt=1;
	setsockopt(s,SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(int));
	if(bind(s,(struct sockaddr *) &sa, sizeof(sa))<0){
		perror("bind");
		return -1;
	}
	if(listen(s,128)<0){
		perror("listen");
		return -1;
	}
	return s;
}
