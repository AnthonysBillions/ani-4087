# Le retour de focus

Dans le projet du [premier exercice](../exo1-la_fenetre_nue), lancer `Fenetre.exe` avec `RIHEN_FENETRE_EXO=10`. Le binaire écrit les événements dans la console.

Faire deux passages, l’un avec `RIHEN_CORRIGER_FOCUS=0`, l’autre avec `RIHEN_CORRIGER_FOCUS=1`. Dans chaque cas, cliquer hors de la fenêtre, bouger la souris dix secondes et revenir. Reporter la ligne `FOCUS REPRIS`, qui indique la somme reçue pendant l’absence de focus.

Sans remise à zéro, une somme acquise pendant que la fenêtre était inactive peut être traitée au retour. Avec le vidage à chaque image inactive, aucune somme ancienne ne peut provoquer un saut. Cela protège aussi quand le backend continue d’envoyer des deltas en arrière-plan. Si le backend n’en envoie aucun, les deux résultats peuvent être identiques. Les deux observations manuelles restent à relever.
