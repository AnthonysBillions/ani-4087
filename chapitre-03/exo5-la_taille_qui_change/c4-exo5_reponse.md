# La taille qui change

Dans le projet du [premier exercice](../exo1-la_fenetre_nue), lancer `Fenetre.exe` avec `RIHEN_FENETRE_EXO=5`. Le binaire écrit les événements dans la console.

Avec `RIHEN_TEST_TAILLE=1`, la sonde demande cinq petites tailles successives espacées de dix images, puis un seul grand changement. Ce sont des changements réels par `SetSize` et les lignes viennent du rappel `NkWindowResizeEvent`.

```text
OUVERTE 800 480 115.318 ms
TAILLE 820 490
TAILLE 840 500
TAILLE 860 510
TAILLE 880 520
TAILLE 900 530
SAUT
TAILLE 720 430
```

Le premier geste contrôlé produit cinq événements, le second un seul. Le nombre dépend des tailles intermédiaires transmises par le système. Le rendu applique la dernière taille reçue. La série par glissement à la souris peut être refaite avec `RIHEN_TEST_TAILLE=0`.
