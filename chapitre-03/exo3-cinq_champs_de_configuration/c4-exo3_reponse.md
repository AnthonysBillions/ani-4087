# Cinq champs de configuration

Dans le projet du [premier exercice](../exo1-la_fenetre_nue), lancer `Fenetre.exe` avec `RIHEN_FENETRE_EXO=3`. Le binaire écrit les événements dans la console.

`config.centered = false` est le préalable du test de placement. Les cinq réglages suivants sont lus après création de la fenêtre.

| Ligne | Attendu | Relevé |
| --- | --- | --- |
| `config.x = 140;` | Bord gauche à 140 px | 140 px |
| `config.y = 120;` | Bord supérieur à 120 px | 120 px |
| `config.resizable = false;` | Pas de cadre de redimensionnement Win32 | `WS_THICKFRAME` absent |
| `config.minimizable = false;` | Pas de bouton de réduction actif | `WS_MINIMIZEBOX` absent |
| `config.maximizable = false;` | Pas de bouton d’agrandissement actif | `WS_MAXIMIZEBOX` absent |

```text
CONFIG x=140 y=120 redimensionnable=0 minimize=0 maximize=0
```
