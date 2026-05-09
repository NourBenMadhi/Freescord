#include "buffer.h"
#include <stdio.h>
#include <fcntl.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>

struct buffer {
	int fd;
	char *buf;
	size_t taille;
	size_t pos;
	ssize_t n;
	int eof;
	/* autres champs, à vous */
};

buffer *buff_create(int fd, size_t buffsz)
{
	buffer *b=malloc(sizeof(struct buffer));
	if(b==NULL){
		perror("malloc");
		return NULL;
	}
	b->fd=fd;
	b->taille=buffsz;
	b->buf=malloc(buffsz);
	if(b->buf==NULL){
		perror("malloc");
		free(b);
		return NULL;
	}
	b->pos=0;
	b->n=0;
	b->eof=0;
	/* pour éviter les warnings de variable non utilisée */
	return b;
}

int buff_getc(buffer *b)
{
	if(b==NULL){
		return EOF;
	}
	if(b->pos >= (size_t)b->n ){
		b->n=read(b->fd, b->buf, b->taille);
		if(b->n <0){
			return EOF;
		}
		if (b->n==0){
			b->eof=1;
			return EOF;
		}
		b->pos=0;
	}
	return (unsigned char)b->buf[b->pos++];
}

int buff_ungetc(buffer *b, int c)
{
	if(b==NULL){
		return EOF;
	}
	if(b->pos==0){
		return EOF;
	}
	b->pos=b->pos-1;
	b->buf[b->pos]=c;
	return c;
}

void buff_free(buffer *b)
{
	if (b==NULL){
		return;
	}
	free(b->buf);
	free(b);
}

int buff_eof(const buffer *buff)
{
	return buff->eof;
}

int buff_ready(const buffer *buff)
{
	if(buff->pos < (size_t)buff->n){
		return 1;
	}
	return 0;
}

char *buff_fgets(buffer *b, char *dest, size_t size)
{
	if (b==NULL || dest==NULL || size==0){
		return NULL;
	}
	int i=0;
	int c;
	while (i<size-1){
		c=buff_getc(b);
		if(c==EOF){
			if(i==0){
				return NULL;
			}
			else{
				break;
			}
		}
		dest[i]=(char)c;
		if(dest[i]=='\n'){
			i++;
			break;
		}
		i=i+1;
	}
	dest[i]='\0';
	return dest;
}

char *buff_fgets_crlf(buffer *b, char *dest, size_t size)
{
	if (b==NULL || dest==NULL || size==0){
		return NULL;
	}
	int i=0;
	int c;
	while (i<size-1){
		c=buff_getc(b);
		if(c==EOF){
			if(i==0){
				return NULL;
			}
			else{
				break;
			}
		}
		dest[i]=(char)c;
		i++;
		if(i>=2 && dest[i-2]=='\r' && dest[i-1]=='\n'){
			break;
		}
	}
	dest[i]='\0';
	return dest;
}
