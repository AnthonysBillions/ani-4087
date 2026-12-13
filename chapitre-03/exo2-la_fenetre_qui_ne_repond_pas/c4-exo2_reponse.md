# La fenêtre qui ne répond pas

Dans le projet du [premier exercice](../exo1-la_fenetre_nue), lancer `Fenetre.exe` avec `RIHEN_FENETRE_EXO=2`. Le binaire écrit les événements dans la console.

La boucle d’essai n’appelle pas `PollEvents` pendant 12 s. Elle laisse un message en attente et interroge Windows sur l’état de sa propre fenêtre. Puis elle relance la pompe et termine. Le journal situe le premier état bloqué :

```text
OUVERTE 800 480 92.939 ms
GESTIONNAIRE bloque 4.525 s
FIN DU BLOCAGE APRES 12 S
```

Le programme continue à tourner pendant le blocage. La fenêtre paraît figée parce que sa file de messages n’est plus traitée. Capture visuelle du blocage à joindre.
