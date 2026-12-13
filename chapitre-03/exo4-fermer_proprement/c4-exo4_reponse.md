# Fermer proprement

Dans le projet du [premier exercice](../exo1-la_fenetre_nue), lancer `Fenetre.exe` avec `RIHEN_FENETRE_EXO=4`. Le binaire écrit les événements dans la console.

```cpp
bool tourne = true;
auto fermeture = NkEvents().AddEventCallbackGuard<NkWindowCloseEvent>(
    [&](NkWindowCloseEvent*) { tourne = false; });
auto clavier = NkEvents().AddEventCallbackGuard<NkKeyPressEvent>(
    [&](NkKeyPressEvent* e) {
        if (e->GetKey() == NkKey::NK_ESCAPE) {
            tourne = false;
        }
    });
while (tourne) {
    NkEvents().PollEvents();
}
```

Les deux rappels demandent la même sortie. Une seule fin de fonction détruit la fenêtre et les gardes, dans l’ordre normal. Fermer le moteur depuis un rappel alors qu’un autre événement est encore en cours peut utiliser un objet déjà détruit. Les gardes restent vivantes pendant toute la boucle.
