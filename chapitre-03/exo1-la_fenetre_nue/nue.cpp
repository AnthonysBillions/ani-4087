#include "NKEvent/NkEventSystem.h"
#include "NKTime/NkChrono.h"
#include "NKWindow/NKMain.h"
#include "NKWindow/NKWindow.h"

using namespace nkentseu;

int nkmain(const NkEntryState&) {
    NkWindowConfig config;
    config.title = "Ma salle";
    config.width = 800;
    config.height = 480;
    NkWindow fenetre(config);
    if (!fenetre.IsValid()) {
        return 1;
    }
    while (fenetre.IsOpen()) {
        NkEvents().PollEvents();
        NkChrono::SleepMilliseconds(16);
    }
    return 0;
}
