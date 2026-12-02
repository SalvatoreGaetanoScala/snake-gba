# Snake per Game Boy Advance

**Autore: Salvatore Gaetano Scala**

Il classico Snake per GBA, scritto in **C++20** con **devkitARM**.
Il serpente giallo mangia le mele rosse su un campo blu scuro.
I bordi non esistono: esci da un lato e rientri da quello opposto.

![screenshot](docs/screenshot.png)

## Come si gioca

| Tasto | Cosa fa |
|---|---|
| **Frecce** | Cambiano direzione |
| **START** | Inizia, mette in pausa, riprende |
| **A** (Game Over) | Rigioca |

Ogni 5 mele sali di livello e il serpente accelera. Il record resta salvato anche a console spenta.

## Compilare (Mac)

```sh
xcode-select --install
sudo dkp-pacman -S gba-dev   # dopo aver installato devkitPro: github.com/devkitPro/pacman/releases
make                         # crea snake.gba
make run                     # apre il gioco con mGBA
```

## Architettura

Il progetto usa un'**architettura a strati guidata da eventi**, con **scene** e **rendering a tile**:

- **A strati (layered):** hardware → engine → gioco. Ogni strato usa solo quello sotto di sé.
- **Eventi (pattern Observer):** la logica annuncia cosa succede e gli altri moduli reagiscono.
- **Scene (pila di stati):** ogni schermata è indipendente; la pausa si appoggia sopra il gioco.
- **Modi di gioco (pattern Strategy):** le regole del campo si cambiano sostituendo una classe.
- **Rendering a griglia di tile (Mode 0):** si ridisegnano solo le caselle che cambiano.

## Le scelte del progetto

- **Griglia di tile.** Il campo è un mosaico di caselle da 8×8 pixel. A ogni passo cambiano solo
  2-4 caselle, quindi il gioco è veloce anche con un serpente lunghissimo.
- **Strati sovrapposti.** Testi in alto, serpente e mele in mezzo, scacchiera blu in basso.
- **Pochi disegni.** Ho disegnato solo i pezzi rivolti a destra: le altre direzioni si ottengono
  ruotandoli e capovolgendoli, così le curve combaciano sempre.
- **Grafica nel codice.** I disegni sono testo in `assets.hpp` e il compilatore li trasforma in grafica.
- **Eventi.** La logica avvisa quando succede qualcosa ("mela mangiata", "morto") e grafica, punteggio,
  suoni ed effetti reagiscono. Si possono aggiungere funzioni nuove senza rompere quelle vecchie.
- **Scene.** Autore → Titolo → Gioco → Pausa → Game Over: ogni schermata è un pezzo separato.
- **Efficiente.** 60 fps, niente memoria dinamica e niente numeri con la virgola.

## Struttura

```
source/hal/     collegamento con l'hardware
source/engine/  strumenti riutilizzabili (video, audio, input, scene, eventi, salvataggio)
source/game/    lo Snake (regole, grafica, schermate)
tools/          test
```

## Aggiungere funzionalità

| Vuoi... | Modifica |
|---|---|
| un nuovo frutto | `game/items.hpp` + il disegno in `game/assets.hpp` |
| un modo con i muri | una nuova classe in `game/modes.hpp` |
| cambiare velocità | `game/modes.cpp` |
| cambiare colori | `game/assets.hpp` |

## Test

```sh
c++ -std=c++20 -Isource tools/boardtest.cpp source/game/board.cpp source/game/modes.cpp -o boardtest
./boardtest
```
