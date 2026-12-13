# État contre événement

Dans le projet du [premier exercice](../exo1-la_fenetre_nue), lancer `Fenetre.exe` avec `RIHEN_FENETRE_EXO=6`. Le binaire écrit les événements dans la console.

```cpp
auto appui = NkEvents().AddEventCallbackGuard<NkKeyPressEvent>(
    [&](NkKeyPressEvent* e) {
        if (e->GetKey() == NkKey::NK_SPACE) {
            ++appuis;
        }
    });
// Une fois par image, après PollEvents.
tenues += NkInput.IsKeyDown(NkKey::NK_SPACE);
```

Tenir Espace une seconde, relâcher, puis quitter avec Échap. Le compteur d’état croît à la cadence de la boucle, le compteur d’événements croît à l’appui et lors des répétitions que Windows envoie. Les deux nombres de l’essai manuel restent à relever.
