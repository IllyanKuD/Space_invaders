# Space Invaders - Polytech Lille

Bienvenue sur le projet **Space Invaders**, développé en langage C. Ce jeu est une implémentation du célèbre classique d'arcade, conçu pour illustrer la gestion des listes chaînées, la détection de collisions et la manipulation de ressources graphiques.

## Jeu 
* **Objectif :** Éliminer tous les monstres avant qu'ils n'atteignent le bas de l'écran.
* **Contrôles :**
    * **G / D** : Déplacer le vaisseau vers la gauche ou la droite.
    * **Espace** : Tirer un missile.
    * **Q** : Quitter le jeu.
    * **T** : Fonction bonus secrète.
    * **Y** : Activer/Désactiver le "God Mode" (invincibilité).

## Architecture technique
| Module | Rôle |
| :--- | :--- |
| `main.c` | Boucle principale et gestion des événements |
| `collisions.c` | Moteur physique et détection des impacts |
| `bombe.c` | Gestion des tirs ennemis (listes chaînées) |
| `vaisseau.c` | Pilotage et système de tir |
| `monstre.c` | Comportement et animation des ennemis |
| `score.c` | Gestion et affichage du score |

Les entités ont été gérées séparement. Cependant, on reste sur des listes contingues. Je vois uniquement ce jour qu'il était demandé une seule struct entite (29/05).
## Lancer le programme

```bash
cd /tpi_kuderski/Envahisseurs/ListeChainee
make
./SpaceInvaders_kuderski
```

#  TPI Manette USB 

Ce projet permet de transformer un Arduino Uno R3 et un Joystick Shield en une véritable manette de jeu USB, incluant un retour visuel (LED) commandable depuis le PC.


---

## Prérequis 

La chaîne de compilation AVR et les bibliothèques nécessaires doivent être installés sur votre machine.

---

##  Étape 1 : Flasher l'ATmega328p
*Important : Cette étape doit être effectuée pendant que l'Arduino est encore reconnu comme un port série normal (`/dev/ttyACM0`).*

1. Ouvrez un terminal dans le dossier contenant le code de l'ATmega328p (`main.c` et le `Makefile`).
2. Compilez et téléversez le code :
```bash
make
make flash
```

---

##  Étape 2 : Flasher l'ATmega16u2 (Interface LUFA)
C'est ici que le firmware d'origine est remplacé pour transformer l'Arduino en périphérique USB Composite (Manette + Contrôle LED).

1. **Passez en mode DFU :** Court-circuitez brièvement les broches **RESET et GND** du connecteur ICSP (celui le plus proche du port USB).
2. Ouvrez un terminal dans le dossier de votre projet LUFA (`Manette`).
3. Exécutez la séquence de flashage suivante :
```bash
make
sudo dfu-programmer atmega16u2 erase
sudo dfu-programmer atmega16u2 flash Manette.hex
sudo dfu-programmer atmega16u2 reset
```
4. **Débranchez et rebranchez** le câble USB.

---

##  Étape 3 : Tester la Manette (Joystick & Boutons)
Le système Linux reconnaît désormais la manette nativement. Pour tester les axes et les boutons en direct :
```bash
jstest /dev/input/js0
```

---

##  Étape 4 : Tester la LED (libusb)
Le PC doit pouvoir envoyer des commandes à la manette pour allumer la LED intégrée sur la broche PB5.

1. Ouvrez un terminal dans le dossier contenant le code PC (`main_pc.c`).
2. Compilez le programme en liant la bibliothèque `libusb-1.0` :
```bash
gcc -Wall main_pc.c -o test_led -lusb-1.0
```
3. Lancez le programme avec les droits administrateur (nécessaire pour l'accès USB direct) :
```bash
sudo ./test_led
```
*Le programme interactif se lancera. Tapez `1` pour allumer la LED, `0` pour l'éteindre, et `q` pour quitter.*

---

make
make flash
-
```bash
wget https://raw.githubusercontent.com/arduino/ArduinoCore-avr/master/firmwares/atmegaxxu2/arduino-usbserial/Arduino-usbserial-uno.hex

sudo dfu-programmer atmega16u2 erase
sudo dfu-programmer atmega16u2 flash Arduino-usbserial-uno.hex
sudo dfu-programmer atmega16u2 reset
```
-

 make flash
 -
 ```bash
sudo dfu-programmer atmega16u2 erase
sudo dfu-programmer atmega16u2 flash Manette.hex
sudo dfu-programmer atmega16u2 reset
```
-


Dans manette
make
-
```bash
sudo dfu-programmer atmega16u2 erase
sudo dfu-programmer atmega16u2 flash Manette.hex
sudo dfu-programmer atmega16u2 reset
```
-
jstest /dev/input/js0
-
Dans Pcap

gcc -Wall main_pc.c -o test_led -lusb-1.0
sudo ./test_led