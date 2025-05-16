# 🧠 Corewar

## 🔍 Qu'est-ce que Corewar ?

Corewar est un projet où plusieurs programmes appelés **champions** s'affrontent dans une **machine virtuelle**.  
Le but est d’être le dernier champion en vie en exécutant des instructions codées en assembleur (Redcode).  
Chaque champion est compilé en un fichier `.cor` qui est ensuite chargé par la machine virtuelle.  

Le projet consiste à coder cette machine virtuelle capable de faire tourner les champions en respectant les règles du jeu.

## 📁 Structure du Projet

- `include/` : Contient les fichiers d'en-tête (`op.h`, `corewar.h`, etc.)  
- `src/` : Contient le code source principal de la VM  
- `Makefile` : Pour compiler le projet  
- `README.md` : Ce fichier  

## ⚙️ Compilation
make


## 🛠️ Compilation
make

## Lancement de la vm
./corewar [-dump nbr_cycle] [[-n prog_number] [-a load_address] prog_name] ...

- prog_name est un fichier .cor
- Jusqu'à 4 champions maximum
Exemples : 
  ./corewar -dump 1000 champ1.cor champ2.cor
  ./corewar -n 2 -a 500 champ1.cor champ2.cor

## Options disponibles
Flag	Description
- `-dump <nbr>`	Affiche l'état de la mémoire après <nbr> cycles, puis quitte.
- `-n <id>`	Attribue un identifiant spécifique à un champion.
- `-a <addr>`	Spécifie l'adresse mémoire à laquelle charger le champion.

## Fonctionnement de la VM
Chaque processus possède :

- Un PC (program counter)
- Un ensemble de registres (16 total)
- Un carry (indique si le dernier résultat valait 0)
- Un compteur de cycles à attendre
- Tous les CYCLE_TO_DIE cycles, les processus inactifs meurent
- Chaque appel à live met à jour le joueur "vivant"

## Instructions disponibles

- `live (0x01)` : Indique que le processus est toujours en vie  
- `ld (0x02)` : Charge une valeur (directe ou indirecte) dans un registre  
- `st (0x03)` : Stocke le contenu d’un registre dans un autre ou en mémoire  
- `add (0x04)` : Additionne deux registres et stocke le résultat dans un troisième  
- `sub (0x05)` : Soustrait deux registres et stocke le résultat dans un troisième  
- `and (0x06)` : Applique un ET logique sur deux valeurs et stocke le résultat  
- `or (0x07)` : Applique un OU logique sur deux valeurs et stocke le résultat  
- `xor (0x08)` : Applique un XOR logique sur deux valeurs et stocke le résultat  
- `zjmp (0x09)` : Saut conditionnel si carry == 1  
- `ldi (0x0A)` : Charge depuis une adresse calculée  
- `sti (0x0B)` : Stocke à une adresse calculée  
- `fork (0x0C)` : Crée un nouveau processus à une adresse relative  
- `lld (0x0D)` : Comme ld, sans appliquer IDX_MOD  
- `lldi (0x0E)` : Comme ldi, sans appliquer IDX_MOD  
- `lfork (0x0F)` : Comme fork, mais sans IDX_MOD  
- `aff (0x10)` : Affiche un caractère correspondant à un registre  

