#include "NKEvent/NkEventSystem.h"
#include "NKEvent/NkKeyboardEvent.h"
#include "NKEvent/NkMouseEvent.h"
#include "NKEvent/NkWindowEvent.h"
#include "NKTime/NkChrono.h"
#include "NKWindow/NKMain.h"
#include "NKWindow/NKWindow.h"

#include <cstdio>
#include <cstdlib>

using namespace nkentseu;

namespace {

int Option(const char* nom, int defaut) {
    const char* valeur = std::getenv(nom);
    return valeur ? std::atoi(valeur) : defaut;
}

void TesterBlocage(NkWindow& fenetre) {
    const auto debut = NkChrono::Now().nanoseconds;
#if defined(_WIN32)
    const auto hwnd = fenetre.GetSurfaceDesc().hwnd;
    // Un message destiné uniquement à la fenêtre de l'exercice reste en file.
    PostMessageW(hwnd, WM_NULL, 0, 0);
    bool suspendue = false;
#endif
    while (NkChrono::Now().nanoseconds - debut < 12'000'000'000ULL) {
#if defined(_WIN32)
        if (!suspendue && IsHungAppWindow(hwnd)) {
            suspendue = true;
            const auto ecoule = NkChrono::Now().nanoseconds - debut;
            std::printf("GESTIONNAIRE bloque %.3f s\n", ecoule * 1e-9);
        }
#endif
        // Volontairement : aucun appel à PollEvents dans cette boucle.
        NkChrono::SleepMilliseconds(50);
    }
    std::puts("FIN DU BLOCAGE APRES 12 S");
}

void ConfigurationMesuree(NkWindow& fenetre) {
#if defined(_WIN32)
    const auto hwnd = fenetre.GetSurfaceDesc().hwnd;
    const LONG_PTR style = GetWindowLongPtrW(hwnd, GWL_STYLE);
    const auto position = fenetre.GetPosition();
    std::printf("CONFIG x=%d y=%d redimensionnable=%d minimize=%d maximize=%d\n",
                static_cast<int>(position.x), static_cast<int>(position.y),
                (style & WS_THICKFRAME) != 0, (style & WS_MINIMIZEBOX) != 0,
                (style & WS_MAXIMIZEBOX) != 0);
#else
    (void)fenetre;
#endif
}

} // namespace

int nkmain(const NkEntryState& etat) {
    (void)etat;
    const int exercice = Option("RIHEN_FENETRE_EXO", 1);
    const int limite = Option("RIHEN_FENETRE_IMAGES", 0);
    const bool autoRedimensionner = Option("RIHEN_TEST_TAILLE", 0) != 0;
    const bool corrigerFocus = Option("RIHEN_CORRIGER_FOCUS", 1) != 0;
    const auto avantCreation = NkChrono::Now().nanoseconds;
    NkWindowConfig config;
    config.title = "Rihen — NKWindow et NKEvent";
    config.width = 800;
    config.height = 480;
    if (exercice == 3) {
        config.centered = false;
        config.x = 140;
        config.y = 120;
        config.resizable = false;
        config.minimizable = false;
        config.maximizable = false;
    }
    NkWindow fenetre(config);
    if (!fenetre.IsValid()) {
        return 1;
    }
    const auto taille = fenetre.GetSize();
    std::printf("OUVERTE %u %u %.3f ms\n", taille.x, taille.y,
                (NkChrono::Now().nanoseconds - avantCreation) * 1e-6);
    if (exercice == 2) {
        TesterBlocage(fenetre);
        NkEvents().PollEvents();
        return 0;
    }
    if (exercice == 3) {
        ConfigurationMesuree(fenetre);
    }

    bool tourne = true;
    bool focus = true;
    int tenues = 0, appuis = 0;
    int sommeX = 0, sommeY = 0;
    int focusX = 0, focusY = 0;
    auto fermeture = NkEvents().AddEventCallbackGuard<NkWindowCloseEvent>(
        [&](NkWindowCloseEvent*) { tourne = false; });
    auto clavier = NkEvents().AddEventCallbackGuard<NkKeyPressEvent>([&](NkKeyPressEvent* e) {
        if (e->GetKey() == NkKey::NK_ESCAPE) {
            tourne = false;
        } else if (e->GetKey() == NkKey::NK_SPACE) {
            ++appuis;
        }
    });
    auto tailleChangee = NkEvents().AddEventCallbackGuard<NkWindowResizeEvent>(
        [&](NkWindowResizeEvent* e) {
            if (exercice == 5) {
                std::printf("TAILLE %u %u\n", e->GetWidth(), e->GetHeight());
            }
        });
    auto mouvement = NkEvents().AddEventCallbackGuard<NkMouseRawEvent>([&](NkMouseRawEvent* e) {
        sommeX += e->GetDeltaX();
        sommeY += e->GetDeltaY();
        if (!focus) {
            focusX += e->GetDeltaX();
            focusY += e->GetDeltaY();
        }
    });
    auto focusPerdu = NkEvents().AddEventCallbackGuard<NkWindowFocusLostEvent>(
        [&](NkWindowFocusLostEvent*) {
            focus = false;
            if (exercice == 7) {
                fenetre.ClipMouseToClient(false);
            }
        });
    auto focusRepris = NkEvents().AddEventCallbackGuard<NkWindowFocusGainedEvent>(
        [&](NkWindowFocusGainedEvent*) {
            focus = true;
            if (exercice == 7) {
                fenetre.ClipMouseToClient(true);
            }
            if (exercice == 10) {
                std::printf("FOCUS REPRIS accumulation hors focus %d %d\n", focusX, focusY);
            }
            focusX = 0;
            focusY = 0;
        });

    if (exercice == 7) {
        fenetre.ShowMouse(false);
        fenetre.ClipMouseToClient(true);
    }
    int image = 0;
    while (tourne && (limite == 0 || image < limite)) {
        ++image;
        if (exercice == 5 && autoRedimensionner) {
            if (image <= 50 && image % 10 == 0) {
                fenetre.SetSize(800u + 2u * image, 480u + image);
            } else if (image == 65) {
                std::puts("SAUT");
                fenetre.SetSize(720, 430);
            }
        }
        NkEvents().PollEvents();
        if (exercice == 6) {
            tenues += NkInput.IsKeyDown(NkKey::NK_SPACE);
        } else if (exercice == 7 || exercice == 8 || exercice == 9) {
            const auto& souris = NkEvents().GetInputState().GetMouse();
            if (exercice == 7) {
                std::printf("IMAGE %d X %d Y %d BRUT %d %d\n",
                            image, souris.x, souris.y, souris.rawDeltaX, souris.rawDeltaY);
            } else if (exercice == 8) {
                std::printf("IMAGE %d BRUT_X %d\n", image, souris.rawDeltaX);
            } else {
                std::printf("IMAGE %d BRUT_X %d SOMME_X %d\n", image, souris.rawDeltaX, sommeX);
            }
        }
        if (exercice == 10 && !focus && corrigerFocus) {
            focusX = 0;
            focusY = 0;
        }
        // Les deltas de la dernière image sont consommés, même s'ils sont nuls.
        sommeX = 0;
        sommeY = 0;
        NkChrono::SleepMilliseconds(16);
    }
    if (exercice == 6) {
        std::printf("ESPACE ETAT %d EVENEMENTS %d\n", tenues, appuis);
    }
    if (exercice == 7) {
        fenetre.ClipMouseToClient(false);
        fenetre.ShowMouse(true);
    }
    return 0;
}
