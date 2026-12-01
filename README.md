# Desktop Cat (C++ / Win32 / GDI+)

Compagnon de bureau léger codé en C++ (Win32 API, GDI+ et `winmm`) qui affiche un petit chat animé flottant en bas à gauche de l'écran au-dessus des fenêtres, avec déplacement à la souris, mode *click-through*, ronronnement et miaulement.

## Structure du projet

* `main.cpp` : point d'entrée `WinMain`, création de la fenêtre superposée (`WS_EX_TOPMOST | WS_EX_LAYERED | WS_EX_TOOLWINDOW`), déplacement au glisser-déposer, raccourcis globaux et arrêt propre (`WM_DESTROY`).
* `pet_types.h` : constantes de dimensions/marges, identifiants des raccourcis et structure `PetState`.
* `pet_audio.h` & `pet_audio.cpp` : lecture de `meow.wav` et `purr.wav` s'ils sont présents à côté de l'exécutable, ou génération synthétique en mémoire (PCM 16 bits mono) sinon.
* `pet_render.h` & `pet_render.cpp` : chargement de `cat.png` (PNG transparent via GDI+), dessin de secours si `cat.png` est absent, animation de respiration/vibration, bulles visuelles (`Miaw ♪` / `Purr ~`) et rendu alpha via `UpdateLayeredWindow`.
* `cat.png` *(optionnel)* : image détourée du chat avec fond transparent (canal alpha) placée dans le même dossier que `desktop_cat.exe`.
* `meow.wav` & `purr.wav` *(optionnels)* : fichiers audio `.wav` placés dans le même dossier que `desktop_cat.exe` pour remplacer les sons synthétisés.

---

## Compilation (Windows / MinGW `g++`)

Depuis PowerShell dans le dossier du projet :

```powershell
g++ -std=c++17 -O2 -static -Wall -Wextra main.cpp pet_audio.cpp pet_render.cpp -o desktop_cat.exe -lgdiplus -lwinmm -luser32 -lgdi32 -mwindows
