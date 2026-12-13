# Le défaut, corrigé

Dans le projet du [premier exercice](../exo1-la_fenetre_nue), lancer `Fenetre.exe` avec `RIHEN_FENETRE_EXO=9`. Le binaire écrit les événements dans la console.

```cpp
int x = 0, y = 0;
auto mouvement = NkEvents().AddEventCallbackGuard<NkMouseRawEvent>(
    [&](NkMouseRawEvent* e) {
        x += e->GetDeltaX();
        y += e->GetDeltaY();
    });

// Une fois par image, après avoir pompé les événements.
const int dx = x;
const int dy = y;
x = 0;
y = 0;
AppliquerRotation(dx, dy);
```

Le mode 9 écrit le delta brut de l’état et la somme des événements sur la même ligne. Dès qu’une image ne reçoit aucun mouvement neuf, la somme retombe à zéro. Les vingt lignes à la souris des deux colonnes restent à joindre.
