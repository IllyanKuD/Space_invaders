#  TPI Manette USB - Documentation Complète

Ce projet permet de transformer un Arduino Uno R3 et un Joystick Shield en une véritable manette de jeu USB, incluant un retour visuel (LED) commandable depuis le PC.


---

## ⚙️ Prérequis (Linux)
Installez la chaîne de compilation AVR, les outils de flashage et les bibliothèques nécessaires sur votre machine de TP :
```bash
sudo apt update
sudo apt install avr-gcc avr-libc avrdude dfu-programmer libusb-1.0-0-dev joystick
```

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
   *(L'Arduino est maintenant une manette ! Vous pouvez le vérifier en tapant `lsusb`, l'ID `03eb:2044` doit apparaître).*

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

##  Annexe : Restauration de l'Arduino (Mode Usine)
Si vous devez modifier et reflasher le code de l'ATmega328p plus tard, vous devrez d'abord remettre l'ATmega16u2 dans son état d'origine (port série standard).

1. Téléchargez le firmware d'origine de l'Arduino Uno :
```bash
wget [https://raw.githubusercontent.com/arduino/ArduinoCore-avr/master/firmwares/atmegaxxu2/arduino-usbserial/Arduino-usbserial-uno.hex](https://raw.githubusercontent.com/arduino/ArduinoCore-avr/master/firmwares/atmegaxxu2/arduino-usbserial/Arduino-usbserial-uno.hex)
```
2. Passez en mode DFU (court-circuit RESET/GND) et flashez :
```bash
sudo dfu-programmer atmega16u2 erase
sudo dfu-programmer atmega16u2 flash Arduino-usbserial-uno.hex
sudo dfu-programmer atmega16u2 reset
```
3. Débranchez et rebranchez l'USB. Le port `/dev/ttyACM0` sera de retour.
