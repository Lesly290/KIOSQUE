# MESURES

## Mesure 1 : temps d'image de l'écran (EVEZO'O DANNE JUNIOR)

- **Date** : 21 décembre 2026
- **Machine** : , Windows [version],
  carte graphique Intel (identifiant 0x8086), Direct3D 11, 112 Mo de mémoire vidéo
- **Méthode** : programme `ecran` construit en Debug avec Jenga, fenêtre de
  1000 x 640 pixels, environ 75 secondes d'utilisation avec quelques opérations ;
  mesure faite dans le programme (temps entre deux images, première image exclue),
  lue dans `logs/app.log`
- **Résultat** : 4446 images, moyenne 16,80 ms (60 images/s), pire cas 288,50 ms
- **Remarque** : la moyenne correspond à la synchronisation verticale à 60 Hz.
  La cause du pire cas n'est pas identifiée ; une nouvelle mesure sans toucher à
  la fenêtre est prévue.
