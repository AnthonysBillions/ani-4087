# Le pointeur caché

Dans le projet du [premier exercice](../exo1-la_fenetre_nue), lancer `Fenetre.exe` avec `RIHEN_FENETRE_EXO=7`. Le binaire écrit les événements dans la console.

```cpp
fenetre.ShowMouse(false);
fenetre.ClipMouseToClient(true);
const auto& souris = NkEvents().GetInputState().GetMouse();
std::printf("%d %d %d %d\n", souris.x, souris.y, souris.rawDeltaX, souris.rawDeltaY);
// Restaurer les deux réglages en quittant.
fenetre.ClipMouseToClient(false);
fenetre.ShowMouse(true);
```

Un pointeur atteint le bord de sa zone. Sa position ne donne alors plus le mouvement. Le déplacement brut est relatif au périphérique et peut rester non nul. Les séries de l’essai manuel restent à relever au bord.
