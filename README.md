<img src="./ESPong32.png" alt="Logo ESPong32" width="400"></img>

# Pong Réseau (ESPong32)

## [Vidéo de présentation/démo *(EN)*](hhttps://youtu.be/aXgg2W8xsws)

## Build

### Hardware

Composants utilisés:

- [Adafruit HUZZAH32 ESP32 Feather (+ stacking headers)](https://www.adafruit.com/product/3619?srsltid=AfmBOopL7vQcOdN2avwU2AJTsAVn2sWJLjm4105VyA7kymbcn5aL8EN7)
- [Grove Shield for Particle Mesh v1.0](https://www.seeedstudio.com/Grove-Shield-for-Particle-Mesh-p-4080.html?srsltid=AfmBOoq6fRYM-uVsNPEtypN7OboXuRt54pIh2sslskjklKCccd3RHLQa)
- [Adafruit 128x64 Monochrome OLED FeatherWing SH1107 feather (+ pins)](https://www.adafruit.com/product/6313)
- [Grove-Thumb Joystick](https://www.seeedstudio.com/Grove-Thumb-Joystick.html)
- [SmartiPi cover](https://www.adafruit.com/product/2447)

Le Joystick doit être connecté sur le port A2 pour les pins A2 & A3.

![Pins Connection](PinsConnection.png)

### Software

Ceci est un projet **PlatformIO**, il n'est pas compatible avec Arduino IDE.
Pour le faire fonctionner il faut utiliser *Visual Studio Code* avec l'extension [PlatformIO](https://marketplace.visualstudio.com/items?itemName=platformio.platformio-ide), et ouvrir le dossier du repo (là où se trouve le fichier `platformio.ini`) en tant que projet.

Librairies utilisées:

- Adafruit SH110X
- ArduinoJson

PlatformIO les téléchargera automatiquement à l'initialisation.

Pour compiler et envoyer le code sur l'ESP32, Dans les menus de l'extension PlatformIO, sélectionner `Upload` *ou* `Upload and Monitor` (pour la console).

![PlatformIO Extension](PIO.png)

## Fonctionnalités

- **Joystick**: Gestion des inputs *([Joystick](./src/interface/Joystick.h))*
- **Menus**: Création et affichage de menus dynamiquement *([Menu](./src/interface/Menu.h))*
- **Gestion du jeu**: Mouvements du joueur et de la balle *([Jeu](./src/game/Game.h), [Ball](./src/game/Ball.h))*, [Hitbox](./src/game/Hitbox.h)
  - Mode infini (solo/multi)
  - Mode duel (multi)
- **Connexion Bluetooth**: Héberger ou rejoindre une partie entre ESPong32 *([Network](./src/network/Network.h), [GameNetwork](./src/network/GameNetwork.h))*, transfert de données par Json

Bonus:

- **Splashscreen**: Logo personnalisé au lancement
- **Vitesse**: Augmentation de la vitesse et la difficulté en cours de partie
- *~~**Power-ups**: Option apparition power-ups/malus en jeu~~ (Non réalisé)*

## Diagrammes

### [Gantt](./gantt.xlsx)

### [Trello](https://trello.com/invite/b/6a2bba3cc6b8b598a498382e/ATTI718398037938fed458ba2877b91cdcf1B7063014/pong)

### Menus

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

### Logique réseau

```mermaid
sequenceDiagram
    participant M@{ "type" : "collections" } as Master (Hébergeur)
    participant S as Slave (Joueur)
    loop Tant que pas de joueur ou retourné
        M->>S: Cherche si un joueur est disponible
        S-->>+M: Connexion
        activate S
    end

    loop Tant que connecté
    
      note over M: Choix du mode

      loop Tant que jeu lancé
          S->>M: Envoie sa position
          M->>M: Calcule les position (balle, hitbox) et les scores
          M->>S: Envoie les positions
          note over M, S: Affiche sa partie de l'écran
      end

    end

    deactivate M
    deactivate S
```
