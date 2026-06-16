# SAE 203

## Pong Réseau (ESPong32)

### Build

Ceci est un projet **PlatformIO**, il n'est pas compatible avec Arduino IDE.
Pour le faire fonctionner il faut utiliser *Visual Studio Code* avec l'extension [PlatformIO](https://marketplace.visualstudio.com/items?itemName=platformio.platformio-ide), et ouvrir le dossier du repo (là où se trouve le fichier `platformio.ini`) en tant que projet.

### Fonctionnalités

- **Joystick**: Gestion des inputs *([Joystick](./src/interface/Joystick.h))*
- **Menus**: Création et affichage de menus dynamiquement *([Menu](./src/interface/Menu.h))*
- **Gestion du jeu**: Mouvements du joueur et de la balle *([Jeu](./src/game/Game.h), [Ball](./src/game/Ball.h))*
  - Mode infini (solo/multi)
  - Mode duel (multi)
- **Connexion Bluetooth**: Héberger ou rejoindre une partie entre ESPong32 *([Network](./src/network/Network.h), [JeuNetwork](./src/network/GameNetwork.h))*, transfert de données

Bonus:

- **Splashscreen**: Logo personnalisé au lancement
- **Vitesse**: Augmentation de la vitesse et la difficulté en cours de partie
- **Power-ups**: Option apparition power-ups/malus en jeu

### Diagrammes

#### [Gantt](./gantt.xlsx)

#### [Trello](https://trello.com/invite/b/6a2bba3cc6b8b598a498382e/ATTI718398037938fed458ba2877b91cdcf1B7063014/pong)

#### Menus

```mermaid
flowchart TB
    main{Menu principal} -->|Mode infini solo| play[Jeu mode selectionné]
    main --> networkMain{Jouer réseau}
    networkMain -->|Héberger| pairing[Recherche de joueur]
    networkMain -->|Rejoindre| pairing
    pairing -->|Hébergeur| masterMenu{Choix du mode}
    pairing -->|Joueur| waitingHost[Attente du choix]
    masterMenu --> play
    waitingHost --> masterMenu
```

#### Logique réseau

```mermaid
sequenceDiagram
    participant M@{ "type" : "collections" } as Master (Host)
    participant S as Slave (Player)
    loop While no player or returned
        M->>S: Search if a player is available
        S-->>+M: Connection
        activate S
    end

    loop While connected
    
      note over M: Mode choice

      loop While in game
          S->>M: Gives its position (and objects usage)
          M->>M: Calculate ball, scores and others position
          M->>S: Sends positions
          note over M, S: Displays its part of screen
      end

    end

    deactivate M
    deactivate S
```
