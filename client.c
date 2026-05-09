#include <unistd.h>
#include <sys/socket.h>
#include <fcntl.h>
#include <pthread.h>
#include <arpa/inet.h>
#include <stdio.h>
#include <stdlib.h>
#include <poll.h>
#include <string.h>
#include "buffer/buffer.h"
#include "utils.h"

#define PORT_FREESCORD 4321
#define BUF_SIZE 513

/** se connecter au serveur TCP d'adresse donnée en argument sous forme de
 * chaîne de caractère et au port donné en argument
 * retourne le descripteur de fichier de la socket obtenue ou -1 en cas
 * d'erreur. */
int connect_serveur_tcp(char *adresse, uint16_t port);

int main(int argc, char *argv[])
{
	/*Exercice 1 + Exercice 2*/

	/*char buffer[BUF_SIZE];
	if (argc<2){
		fprintf(stderr, "Il faut donner l'adresse ipv4 du serveur\n");
		exit(1);
	}
	int s_client=connect_serveur_tcp(argv[1],PORT_FREESCORD);
	if (s_client<0){
		perror("connect_serveur_tcp");
		return 1;
	}
	while(1){
		printf("Entrez un message");
		if(fgets(buffer, BUF_SIZE, stdin)==NULL){
			printf("Fin CTRL D \n");
			break;
		}
		write(s_client, buffer, strlen(buffer));
		ssize_t n=read(s_client, buffer, BUF_SIZE);
		if (n<=0){
			printf("Serveur déconnecté\n");
			break;
		}
		write(1, buffer, n);
	}
	close(s_client);*/

	/*Exercice 3*/

	/*char buffer[BUF_SIZE];
	if (argc<2){
		fprintf(stderr, "Il faut donner l'adresse ipv4 du serveur\n");
		exit(1);
	}
	int s_client=connect_serveur_tcp(argv[1],PORT_FREESCORD);
	if (s_client<0){
		perror("connect_serveur_tcp");
		return 1;
	}
	struct pollfd fds[2]={
		{.fd=0, .events=POLLIN},
		{.fd=s_client, .events=POLLIN}
	};
	while(poll(fds,2,-1)>0){
		if(fds[0].revents & POLLIN){
			if(fgets(buffer, BUF_SIZE, stdin)==NULL){
				printf("Fin CTRL D \n");
				break;
			}
			write(s_client, buffer, strlen(buffer));
		}
		if(fds[1].revents & POLLIN){
			ssize_t n=read(s_client, buffer, BUF_SIZE);
			if (n<=0){
				printf("Serveur déconnecté\n");
				break;
			}
			write(1, buffer, n);
			printf("\n");
		}
	}
	close(s_client);*/

	/* Exercice 6 */
	char buffer[BUF_SIZE];
	char message[BUF_SIZE];

	if (argc<2){
		fprintf(stderr, "Il faut donner l'adresse ipv4 du serveur\n");
		exit(1);
	}
	int s_client=connect_serveur_tcp(argv[1],PORT_FREESCORD);
	if (s_client<0){
		perror("connect_serveur_tcp");
		return 1;
	}

	struct buffer *b;
	b=buff_create(s_client, BUF_SIZE);
	if(b==NULL){
		close(s_client);
		return 1;
	}

	while (buff_fgets_crlf(b, buffer, BUF_SIZE)!=NULL){
		crlf_to_lf(buffer);
		if(strcmp(buffer,"\n")==0){
			break;
		}
		write(1,buffer,strlen(buffer));
	}
	char pseudoname[32];
	char name[BUF_SIZE];
	int test=0;

	while (!test){
		printf ("Entrez votre pseudoname:\n");
		if (fgets(pseudoname, sizeof(pseudoname), stdin)==NULL){
			return 1;
		}
		pseudoname[strcspn(pseudoname,"\n")]='\0';
		snprintf(name, sizeof(name), "nickname %s\r\n", pseudoname);
		write(s_client, name, strlen(name));
		/* ************* Q4 Exercice 7************** */

		if(buff_fgets_crlf(b, buffer,BUF_SIZE)==NULL){
			return 1;
		}
		crlf_to_lf(buffer);
		if(buffer[0]=='0'){
			test=1;
		}
		write(1, buffer, strlen(buffer));
	/* ******************************************* */
	}
	struct pollfd fds[2]={
		{.fd=0, .events=POLLIN},
		{.fd=s_client, .events=POLLIN}
	};
	while(poll(fds,2,-1)>0){
		if(fds[0].revents & POLLIN){
			if(fgets(buffer, BUF_SIZE, stdin)==NULL){
				printf("Fin CTRL D \n");
				break;
			}
			lf_to_crlf(buffer);
			write(s_client, buffer, strlen(buffer));
		}
		if(fds[1].revents & POLLIN){
			while (buff_fgets_crlf(b, message,BUF_SIZE)!=NULL){
				crlf_to_lf(message);
				write(1, message, strlen(message));

				if(!buff_ready(b)){
					break;
				}
			}
		}
	}
	buff_free(b);
	close(s_client);
	return 0;
}

int connect_serveur_tcp(char *adresse, uint16_t port)
{
	struct sockaddr_in sa_dest={
		.sin_family=AF_INET,
		.sin_port=htons(port)
	};
	if(inet_pton(AF_INET, adresse, &sa_dest.sin_addr)!=1){
		fprintf(stderr, "adresse ipv4 non valable \n");
		return -1;
	}
	socklen_t slen=sizeof(sa_dest);
	int sock=socket(AF_INET, SOCK_STREAM, 0);
	if(sock<0){
		perror("socket");
		return -1;
	}
	if(connect(sock, (struct sockaddr*) &sa_dest, slen)<0){
		perror("connect");
		close (sock);
		return -1;
	}
	/* pour éviter les warnings de variable non utilisée */
	return sock;
}
