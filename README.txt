Projet Freescord
================

1. Description:
---------------
Ce projet implémente un mini système de chat client/serveur en langage c.
Le serveur peut accepter plusieurs clients simultanément.
chaque client choisit son pseudonyme unique puis peut commencer à envoyer des messages.
Le serveur renvoie le message au client et à tous les autres clients connectés.
Les messages sont diffusés sous la forme:
Nickname: message


2. Compilation:
---------------

compiler avec la commande make 

cela génère:

clt: client
srv: serveur


3. Exécution:
--------------

Lancer le serveur:

./srv

Lancer le client:

./clt adresse ip

ouvrir plusieurs terminaux pour plusieurs clients 

4. Hiérarchie des fichiers:
----------------------------

Freescord
|--- README            : description de projet
|--- Makefile          : Compilation
|--- serveur.c         : Programme serveur
|--- client.c          : Programme client
|--- user.h            : Structure user
|--- user.c            : Gestion des utilisateurs
|--- utils.h           : Prototypes utils
|--- utils.c           : Fonctions CRLF/ LF
|--- buffer/
     |--- buffer.c     : Lecture bufferisée
     |--- buffer.h     : Prototypes buffer
     |--- test_buffer.c: tests de buffer
|--- list/
     |--- list.h       : Structure list 
     |--- list.c       : Programme liste chainée pour les clients 
     |--- test_list.c  : tests de la liste
     

5. Fonctionnalités:
-------------------


Le projet Freescord implémente plusieurs fonctionnalités permettant
la communication entre plusieurs utilisateurs connectés au serveur.

- Message de bienvenue :
  Lorsqu’un client se connecte, le serveur envoie automatiquement
  un message de bienvenue composé de plusieurs lignes. Une ligne vide
  termine ce message.

- Choix obligatoire du pseudonyme :
  Avant de pouvoir utiliser le chat, chaque client doit obligatoirement
  choisir un pseudonyme valide.

- Vérification du pseudonyme :
  Le serveur contrôle la validité du pseudonyme proposé.

- Pseudonyme unique :
  Deux clients connectés simultanément ne peuvent pas utiliser
  le même pseudonyme.

- Taille maximale :
  Le pseudonyme est limité à 16 caractères maximum.

- Caractères interdits :
  Le caractère ':' est interdit dans le pseudonyme afin d’éviter
  toute confusion avec le format des messages diffusés.

- Nouvelle demande en cas d’erreur :
  Si le pseudonyme est refusé (déjà pris, trop long, invalide),
  le client doit en proposer un autre jusqu’à validation.

- Communication multi-clients :
  Le serveur peut accepter plusieurs connexions clientes en même temps
  grâce à l’utilisation de threads.

- Envoi de messages :
  Chaque client connecté peut envoyer des messages texte au serveur.

- Diffusion des messages :
  Les messages reçus sont retransmis à tous les clients connectés.

- Préfixe du pseudonyme :
  Chaque message diffusé est précédé du pseudonyme de son auteur
  sous la forme :

      pseudonyme: message

- Réception en temps réel :
  Les clients reçoivent immédiatement les messages envoyés
  par les autres utilisateurs.

- Gestion des déconnexions :
  Lorsqu’un client quitte le serveur, sa connexion est fermée
  proprement et son pseudonyme redevient disponible.

- Respect du protocole Freescord :
  Les échanges réseau utilisent des lignes terminées par CRLF
  (\r\n) conformément au protocole demandé.
  

7. Description détaillée 
-------------------------


A) Gestion de la connexion client
---------------------------------

Lorsqu’un client se connecte au serveur :

- la fonction user_accept() accepte la connexion TCP,
- crée une structure user associée au client,
- initialise la socket du client,
- prépare les informations nécessaires à sa gestion.

Ensuite, le serveur envoie automatiquement un message de bienvenue
composé de plusieurs lignes, terminé par une ligne vide.


B) Gestion du pseudonyme (nickname)
-----------------------------------

Après réception du message de bienvenue, le client doit obligatoirement
envoyer une commande de la forme :

nickname pseudo

Le serveur vérifie alors :

- que la commande commence bien par "nickname "
- que le pseudonyme ne dépasse pas 16 caractères
- qu’il ne contient pas le caractère ':'
- qu’il n’est pas déjà utilisé par un autre client connecté

Le serveur répond avec :

0 : pseudonyme valide
1 : pseudonyme déjà pris par un autre client
2 : pseudonyme interdit
3 : commande invalide

Le client redemande un pseudonyme tant qu’il n’a pas reçu la réponse 0.


C) Gestion multi-clients avec threads
-------------------------------------

Le serveur peut gérer plusieurs clients simultanément grâce aux threads.

Pour chaque nouveau client accepté :

- création d’un thread dédié avec pthread_create()
- ce thread exécute handle_client()

Le thread principal continue pendant ce temps à accepter
de nouveaux clients.


D) Fonction handle_client()
---------------------------

Cette fonction gère un client connecté.

Elle :

- lit les messages envoyés par le client
- détecte la déconnexion du client
- retire le client de la liste des utilisateurs
- libère la mémoire associée
- transmet les messages au système de diffusion

Chaque message reçu est associé au pseudonyme du client.


E) Diffusion des messages : thread repeteur()
---------------------------------------------

Un thread supplémentaire nommé repeteur() a été ajouté.

Son rôle :

- lire les messages arrivant dans un pipe interne
- retransmettre ces messages à tous les clients connectés

Avant diffusion, les messages sont envoyés sous la forme :

pseudo: message

Exemple :

Nour: Bonjour à tous


F) Protection des accès concurrents
-----------------------------------

Comme plusieurs threads accèdent à la liste des clients,
un mutex pthread_mutex_t est utilisé pour protéger :

- ajout d’un client
- suppression d’un client
- parcours de la liste
- diffusion des messages


G) Améliorations du client
--------------------------

Le client utilise poll() pour surveiller simultanément :

- le clavier (stdin)
- la socket TCP

Cela permet :

- d’écrire des messages
- de recevoir des messages


H) Lecture bufferisée
---------------------

Des fonctions ont été implémentées dans buffer.c pour faciliter
la lecture sur socket :

- buff_create()
- buff_getc()
- buff_ungetc()
- buff_ready()
- buff_eof()
- buff_fgets()
- buff_fgets_crlf()
- buff_free()

Ces fonctions permettent de lire efficacement ligne par ligne,
notamment avec terminaison CRLF utilisée par Freescord.


I) Fonctions utils
------------------

Dans utils.c, des fonctions de conversion ont été utilisées :

- lf_to_crlf()   : transforme \n en \r\n
- crlf_to_lf()   : transforme \r\n en \n


8. Auteur
-----------
Nour BEN MADHI 


