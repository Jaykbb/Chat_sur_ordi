# Desktop Cat

Petit compagnon de bureau qui reste affiché au-dessus de tes fenêtres pour t'accompagner sur l'ordinateur.

## Étapes pour le mettre et le lancer sur le PC

1. **Préparer le dossier** : rassemble `desktop_cat.exe` ainsi que les fichiers optionnels (`cat.png`, `meow.wav`, `purr.wav`) dans un même dossier ou une archive `.zip`.
2. **Copier dans un dossier fixe** : transfère le dossier sur le PC et extrais-le dans un endroit permanent (par exemple `C:\Users\<NomUtilisateur>\Documents\DesktopCat\`), plutôt que dans un dossier temporaire.
3. **Fermer une ancienne version s'il y en a une** : ouvre le Gestionnaire des tâches (`Ctrl + Maj + Échap`) et termine tout ancien processus de chat déjà ouvert.
4. **Lancer l'application** : double-clique sur `desktop_cat.exe`.
5. **Autoriser l'exécution si Windows SmartScreen s'affiche** : clique sur **Informations complémentaires** puis sur **Exécuter quand même**.
6. **Vérifier que le chat est visible** : le chat apparaît près du coin inférieur gauche de l'écran et peut ensuite être déplacé avec la souris.

---

## Comment le garder actif en permanence

Pour que le chat démarre automatiquement à chaque ouverture de session Windows :

1. Appuie sur **`Win + R`**, tape `shell:startup` et appuie sur **Entrée**.
2. Dans le dossier contenant `desktop_cat.exe`, fais un clic droit sur `desktop_cat.exe` → **Envoyer vers** → **Bureau (créer un raccourci)**.
3. Déplace ce **raccourci** dans le dossier `Startup` qui s'est ouvert à l'étape 1 (garde un raccourci plutôt qu'une copie isolée afin que les fichiers placés à côté de l'`.exe` restent trouvés).
4. **Vérifier qu'il est bien activé** : ouvre le Gestionnaire des tâches (`Ctrl + Maj + Échap`), va dans l'onglet **Démarrage** (ou **Applications de démarrage**) et vérifie que l'entrée est active, ou redémarre/déconnecte la session pour confirmer qu'il revient tout seul.

---

## Raccourcis et commandes

* **`Ctrl + Alt + M`** *(ou `Ctrl + Alt + F8` selon la compilation)* : fait miauler le chat et affiche `Miaw ♪` pendant environ 1,5 seconde.
* **`Ctrl + Alt + P`** *(ou `Ctrl + Alt + F7` selon la compilation)* : active ou arrête le ronronnement en boucle avec une légère vibration et l'indicateur `Purr ~`.
* **`Ctrl + Alt + T`** *(ou `Ctrl + Alt + F6` selon la compilation)* : active ou désactive le mode *click-through* pour laisser passer les clics de souris à travers le chat vers ce qui se trouve en dessous.
* **`Ctrl + Alt + H`** *(ou `Ctrl + Alt + F9` selon la compilation)* : masque ou réaffiche le chat à l'écran.
* **Clic gauche maintenu + glisser** : déplace le chat où tu veux sur l'écran (tant que le mode *click-through* n'est pas activé).
* **`Échap`** : ferme l'application lorsque la fenêtre du chat a le focus (tu peux aussi fermer `desktop_cat.exe` depuis le Gestionnaire des tâches avec `Ctrl + Maj + Échap`).
