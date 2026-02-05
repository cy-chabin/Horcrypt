# Horcrypt
Safely divide your Bitcoin seed phrase.

## Objectives
The goal of this project is to implement a secret sharing scheme to separate your Bitcoin seed phrase into n parts ("horcruxes"), of which p are necessary to recover the seed phrase.
Possessing less than p parts theoretically leaks no information on the seed phrase.

## State of the project
For now, most algebraic aspects have been implemented.
The frontend and backend parts interfacing with the Raspberry Pi Pico are the biggest remaining chunk.

## Implementation details
To avoid most security issues, the program is made for a Raspberry Pi Pico, with no wireless network capabilities and no operating system.
The screen is a Waveshare LCD HAT with buttons allowing user interaction.
Imported libraries are kept minimal to reduce surface exposure (only necessary Waveshare libraries should remain on the release versions).
