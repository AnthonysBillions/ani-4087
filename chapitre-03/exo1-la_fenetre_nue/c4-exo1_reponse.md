# La fenêtre nue

Le programme minimal est dans [nue.cpp](nue.cpp). [Fenetre.jenga](Fenetre.jenga) construit aussi la sonde qui sert aux autres exercices. Kit R3D 1.1.0, Jenga 2.12, Windows x86-64.

```powershell
$env:RIHEN_R3D = 'D:/Kits/R3D'
jenga build --config Debug
.\Build\Bin\Debug-Windows\FenetreNue\FenetreNue.exe
```

La construction vérifiée de la sonde a pris 15,50 s. Son mode d’ouverture a enregistré :

```text
OUVERTE 800 480 164.266 ms
```

Le temps de création ci-dessus est séparé du temps de développement. Capture visuelle manuelle à joindre.
