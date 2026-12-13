// =============================================================================
//  Étape 5 — la salle, en cubes, aux dimensions du chapitre 2.
//
//  Pas encore de casque, pas encore de tête : une caméra fixe, posée à hauteur
//  d'yeux, qui regarde la porte. C'est le décor sur lequel tout le reste du
//  livre se jugera, et c'est pour cela qu'il est bâti maintenant.
//
//  Toutes les dimensions sont en MÈTRES, et viennent du tableau du chapitre 7 :
//      sol 4 x 4, murs 2,5 de haut, porte 0,9 x 2,0,
//      deux fenêtres 1,2 x 1,0, table 1,2 x 0,8 avec le plateau à 0,75.
//
//  Le cube et la sphère de NkMeshSystem sont UNITAIRES, de demi-étendue 0,5 :
//  une échelle S donne donc une taille S, et poser un objet au sol demande de
//  le translater de S/2. Le plan de GetPlane() est unitaire LUI AUSSI, de
//  demi-étendue 0,5 : une échelle S y donne un côté S, et non un demi-côté.
//  Se tromper là-dessus donne un sol deux fois trop petit, qui flotte au
//  milieu de la pièce, et rien ne le signale.
// =============================================================================
#include "NKEvent/NkEventSystem.h"
#include "NKEvent/NkWindowEvent.h"
#include "NKWindow/Core/NkWindow.h"
#include "NKWindow/Core/NkWindowConfig.h"
#include "NKWindow/NKMain.h"

#include "NKRHI/Core/NkDeviceFactory.h"
#include "NKRenderer/Core/NkCamera.h"
#include "NKRenderer/Core/NkRenderGraph.h"
#include "NKRenderer/Core/NkTextureLibrary.h"
#include "NKRenderer/Materials/NkMaterialCollection.h"
#include "NKRenderer/Mesh/NkMeshSystem.h"
#include "NKRenderer/NkRenderer.h"
#include "NKRenderer/Tools/Offscreen/NkOffscreenTarget.h"
#include "NKRenderer/Tools/Render2D/NkRender2D.h"
#include "NKRenderer/Tools/Render3D/NkRender3D.h"

#include "NKEvent/NkMouseEvent.h"
#include "NKMath/NKMath.h"
#include "NKTime/NkChrono.h"
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstdlib>

using namespace nkentseu;
using namespace nkentseu::renderer;
using namespace nkentseu::math;

static void ConfigureAppData(NkAppData &d) { d.appName = "MaSalle"; }
NK_REGISTER_ENTRY_APPDATA_UPDATER(ConfigureAppData)

namespace {

// ── Les dimensions de la salle, en un seul endroit ────────────────────
// Elles sont ici, nommées, et pas semées dans le code : au chapitre 21 on
// les lira depuis un fichier, et ce sont ces noms-là qui deviendront des
// champs.
const float32 kPiece = 4.00f;   // côté intérieur du sol
const float32 kPlafond = 2.50f; // hauteur sous plafond
const float32 kMur = 0.10f;     // épaisseur d'un mur
const float32 kPorteL = 0.90f;  // porte : largeur
const float32 kPorteH = 2.00f;  //         hauteur
const float32 kFenL = 1.20f;    // fenêtre : largeur
const float32 kFenH = 1.00f;    //           hauteur
const float32 kFenY = 1.40f;    //           hauteur de son centre
const float32 kTableL = 1.20f;  // table : longueur
const float32 kTableP = 0.80f;  //         profondeur
const float32 kTableH = 0.75f;  //         hauteur du plateau
const float32 kYeux = 1.70f;    // hauteur des yeux, debout

const float32 kDemi = kPiece * 0.5f;
float32 decalageX = 0.f;

// Un pavé posé dans la salle. `centre` est le centre géométrique, `taille`
// les trois dimensions en mètres : on ne manipule jamais autre chose.
void Pave(NkRender3D *r3d, NkMeshSystem *meshes, const NkVec3f &centreLocal,
          const NkVec3f &taille, const NkVec3f &teinte, float32 rugosite = 1.f) {
    NkDrawCall3D dc;
    dc.mesh = meshes->GetCube();
    const auto centre = centreLocal + NkVec3f(decalageX, 0.f, 0.f);
    dc.transform = NkMat4f::Translate(centre) * NkMat4f::Scale(taille);
    dc.aabb = {
        {centre.x - taille.x * 0.5f, centre.y - taille.y * 0.5f, centre.z - taille.z * 0.5f},
        {centre.x + taille.x * 0.5f, centre.y + taille.y * 0.5f, centre.z + taille.z * 0.5f}};
    dc.tint = teinte;
    dc.metallic = 0.f;
    dc.roughness = rugosite;
    r3d->Submit(dc);
}

void SoumettreLaSalle(NkRender3D *r3d, NkMeshSystem *meshes) {
    const NkVec3f grisMur = {0.72f, 0.70f, 0.66f};
    const NkVec3f grisSol = {0.38f, 0.36f, 0.34f};
    const NkVec3f bois = {0.55f, 0.38f, 0.22f};
    const NkVec3f vitre = {0.75f, 0.85f, 0.92f};

    { // le sol : le plan est unitaire, une échelle S donne un côté S
        NkDrawCall3D dc;
        dc.mesh = meshes->GetPlane();
        dc.transform =
            NkMat4f::Translate({decalageX, 0.f, 0.f}) * NkMat4f::Scale({kPiece, 1.f, kPiece});
        dc.aabb = {{decalageX - kDemi, 0.f, -kDemi}, {decalageX + kDemi, 0.f, kDemi}};
        dc.castShadow = false;
        dc.tint = grisSol;
        dc.metallic = 0.f;
        dc.roughness = 1.f;
        r3d->Submit(dc);
    }

    const float32 yMur = kPlafond * 0.5f;
    const float32 bord = kDemi + kMur * 0.5f;

    // Quatre murs. La porte est dans celui du fond, les fenêtres à gauche.
    Pave(r3d, meshes, {0.f, yMur, -bord}, {kPiece, kPlafond, kMur}, grisMur);
    Pave(r3d, meshes, {0.f, yMur, bord}, {kPiece, kPlafond, kMur}, grisMur);
    Pave(r3d, meshes, {-bord, yMur, 0.f}, {kMur, kPlafond, kPiece}, grisMur);
    Pave(r3d, meshes, {bord, yMur, 0.f}, {kMur, kPlafond, kPiece}, grisMur);

    // Le plafond. On l'oublie toujours, et le trou ne se voit qu'en levant
    // les yeux, c'est-à-dire le jour de la démonstration.
    Pave(r3d, meshes, {0.f, kPlafond + kMur * 0.5f, 0.f}, {kPiece, kMur, kPiece}, grisMur);

    // La porte, fermée jusqu'au chapitre 17 : un panneau plaqué contre le
    // mur du fond, décalé pour ne pas se battre avec lui en profondeur.
    Pave(r3d, meshes, {-0.70f, kPorteH * 0.5f, -kDemi + 0.02f}, {kPorteL, kPorteH, 0.04f}, bois,
         0.6f);

    // Deux fenêtres sur le mur de gauche, pour qu'il y ait un dehors.
    Pave(r3d, meshes, {-kDemi + 0.02f, kFenY, -0.90f}, {0.04f, kFenH, kFenL}, vitre, 0.15f);
    Pave(r3d, meshes, {-kDemi + 0.02f, kFenY, 0.90f}, {0.04f, kFenH, kFenL}, vitre, 0.15f);

    // La table : un plateau et quatre pieds. Le chapitre 12 y posera un
    // objet, le 21 la déplacera.
    const float32 tx = 0.60f, tz = 0.70f;
    const float32 ep = 0.05f;
    Pave(r3d, meshes, {tx, kTableH - ep * 0.5f, tz}, {kTableL, ep, kTableP}, bois, 0.5f);

    const float32 pied = 0.06f;
    const float32 hp = kTableH - ep;
    for (int i = 0; i < 4; ++i) {
        const float32 dx = ((i & 1) ? 1.f : -1.f) * (kTableL * 0.5f - pied);
        const float32 dz = ((i & 2) ? 1.f : -1.f) * (kTableP * 0.5f - pied);
        Pave(r3d, meshes, {tx + dx, hp * 0.5f, tz + dz}, {pied, hp, pied}, bois, 0.6f);
    }

    // Le repère d'un mètre du chapitre 9 : un cube d'un mètre de côté,
    // posé au sol, contre lequel on juge l'échelle de tout le reste.
    Pave(r3d, meshes, {-1.10f, 0.50f, 1.20f}, {1.f, 1.f, 1.f}, {0.85f, 0.80f, 0.30f}, 0.8f);
}

uint64 EnvU64(const char *nom, uint64 defaut) {
    const char *t = getenv(nom);
    if (t == nullptr || *t == '\0') {
        return defaut;
    }
    return (uint64)strtoull(t, nullptr, 10);
}

struct Mesure {
    NkVector<double> intervalles;
    double somme = 0.0, carres = 0.0, maximum = 0.0;
    size_t hors = 0;

    void Ajouter(double ms) {
        intervalles.PushBack(ms);
        somme += ms;
        carres += ms * ms;
        maximum = std::max(maximum, ms);
        hors += ms > 1000.0 / 90.0;
    }

    double Moyenne() const { return intervalles.Empty() ? 0 : somme / intervalles.Size(); }

    double EcartType() const {
        if (intervalles.Empty()) {
            return 0;
        }
        return std::sqrt(std::max(0.0, carres / intervalles.Size() - Moyenne() * Moyenne()));
    }

    double Mediane() {
        if (intervalles.Empty()) {
            return 0;
        }
        std::sort(intervalles.Data(), intervalles.Data() + intervalles.Size());
        const auto milieu = intervalles.Size() / 2;
        if (intervalles.Size() % 2 == 0) {
            return (intervalles[milieu - 1] + intervalles[milieu]) * 0.5;
        }
        return intervalles[milieu];
    }
};

NkQuatf Orientation(float yaw, float pitch) {
    const auto rotation =
        NkMat4f::RotationY(NkAngle::FromRad(yaw)) * NkMat4f::RotationX(NkAngle::FromRad(pitch));
    return NkQuatf(rotation).Normalized();
}

NkVec3f VitesseAngulaire(NkQuatf avant, NkQuatf apres, double dt) {
    if (dt <= 0.0) {
        return {};
    }
    auto delta = (apres * avant.Conjugate()).Normalized();
    if (delta.w < 0.f) {
        delta = NkQuatf(-delta.x, -delta.y, -delta.z, -delta.w);
    }
    const NkVec3f vecteur{delta.x, delta.y, delta.z};
    const float norme = vecteur.Len();
    if (norme <= 1e-7f) {
        return {};
    }
    const auto angle = 2 * std::atan2(norme, delta.w);
    return vecteur * static_cast<float>(angle / (norme * dt));
}

NkQuatf Extrapoler(NkQuatf orientation, NkVec3f vitesse, double dt) {
    const float norme = vitesse.Len();
    if (norme <= 1e-6f) {
        return orientation;
    }
    const NkQuatf delta(NkAngle::FromRad(static_cast<float>(norme * dt)), vitesse / norme);
    return (delta * orientation).Normalized();
}

double Erreur(NkQuatf estime, NkQuatf reel) {
    const auto d = (reel * estime.Conjugate()).Normalized();
    const NkVec3f vecteur{d.x, d.y, d.z};
    return (360.0 / 3.141592653589793) * std::atan2(vecteur.Len(), std::abs(d.w));
}

} // namespace

int nkmain(const NkEntryState &state) {
    (void)state;
    const auto mode = EnvU64("MASALLE_MESURE", 3);
    const auto hz = std::max<uint64>(2, EnvU64("MASALLE_HZ", 72));
    const auto periodeNs = static_cast<int64>(1'000'000'000.0 / hz);
    const auto copies = std::max<uint64>(1, EnvU64("MASALLE_COPIES", 1));
    const auto tour = EnvU64("MASALLE_TOUR", 0);
    const auto debutSouris = EnvU64("MASALLE_DEBUT_SOURIS", 30);
    const bool verrou = EnvU64("MASALLE_VERROU", 0) != 0;
    if (mode == 1) {
        for (int cible : {72, 90, 120}) {
            std::printf("budget %d Hz : %.3f ms\n", cible, 1000.0 / cible);
        }
    }
    const auto debutInitialisation = NkChrono::Now().nanoseconds;

    NkWindowConfig cfg;
    cfg.title = "Ma salle";
    cfg.width = 1280;
    cfg.height = 720;
    cfg.centered = true;
    cfg.vsync = EnvU64("MASALLE_VSYNC", 1) != 0;

    NkWindow fenetre(cfg);
    if (!fenetre.IsValid()) {
        std::printf("[MaSalle] la fenetre n'a pas pu s'ouvrir\n");
        return 1;
    }

    NkDeviceInitInfo devInit{};
    devInit.surface = fenetre.GetSurfaceDesc();
    devInit.width = fenetre.GetSize().x;
    devInit.height = fenetre.GetSize().y;

    NkIDevice *device = nullptr;
    if (EnvU64("MASALLE_DX11", 0) != 0) {
        devInit.api = NkGraphicsApi::NK_GFX_API_DX11;
        device = NkDeviceFactory::Create(devInit);
    } else {
        device = NkDeviceFactory::CreateAutoDetect(devInit);
    }

    if (device == nullptr) {
        std::printf("[MaSalle] aucune API graphique disponible\n");
        return 1;
    }

    // ── Deux renderers, et c'est voulu ─────────────────────────────────────
    //
    // Le premier POSSÈDE l'image : c'est lui qui appelle BeginFrame, Present et
    // EndFrame, et il ne dessine que du 2D.
    //
    // Le second dessine la salle, mais PAS à l'écran : dans une cible hors
    // écran, une texture qu'on peut relire. On affiche ensuite cette texture
    // dans la fenêtre, et on peut l'enregistrer en PNG.
    //
    // Pourquoi ce détour, alors que dessiner directement à l'écran marcherait ?
    // Deux raisons, et la seconde est celle qui compte pour ce livre :
    //   - une chaîne d'échange ne se relit pas, donc on ne peut pas la capturer,
    //     donc on ne peut pas vérifier une image autrement qu'à l'œil ;
    //   - au chapitre 9, il faudra dessiner DEUX fois, dans deux cibles
    //     différentes. Autant monter la machinerie maintenant, avec une seule.
    //
    // Un renderer par cible, et non une cible qu'on change : SetFinalColorTarget
    // reconstruit le graphe de rendu, et le faire à chaque image est banni.
    NkRendererConfig cfgEcran =
        NkRendererConfig::For2D(devInit.api, devInit.width, devInit.height);
    cfgEcran.vsync = cfg.vsync;
    NkRenderer *rEcran = NkRenderer::Create(device, cfgEcran);
    if (rEcran == nullptr || (!rEcran->IsValid() && !rEcran->Initialize())) {
        std::printf("[MaSalle] le renderer d'ecran n'a pas pu s'initialiser\n");
        NkDeviceFactory::Destroy(device);
        return 1;
    }

    NkOffscreenDesc od;
    od.width = devInit.width;
    od.height = devInit.height;
    od.hasDepth = true;
    od.hdr = false;
    od.colorFmt = NkGPUFormat::NK_RGBA8_UNORM;
    od.readable = true;
    od.readback = true; // sans quoi Capture() ne peut rien relire
    od.name = "MaSalle_Cible";

    NkOffscreenTarget *cible = rEcran->CreateOffscreen(od);
    if (cible == nullptr) {
        std::printf("[MaSalle] cible hors ecran refusee\n");
        NkRenderer::Destroy(rEcran);
        NkDeviceFactory::Destroy(device);
        return 1;
    }

    NkRendererConfig cfgSalle =
        NkRendererConfig::ForGame(devInit.api, devInit.width, devInit.height);
    cfgSalle.Disable(NK_SS_RENDER2D);
    cfgSalle.Disable(NK_SS_TEXT);
    cfgSalle.Disable(NK_SS_OVERLAY);
    cfgSalle.Enable(NK_SS_OFFSCREEN);

    // NK_SS_POST_PROCESS porte le tonemap, le bloom, le FXAA et le SSAO.
    // MASALLE_POST=0 le coupe : c'est l'expérience qui dit si un défaut
    // d'image vient de la scène ou d'un effet écran. Voir le journal de bord.
    if (EnvU64("MASALLE_POST", 1) == 0) {
        cfgSalle.Disable(NK_SS_POST_PROCESS);
    }

    if (mode == 11) {
        cfgSalle.subsystems =
            EnvU64("MASALLE_ALL", 0) != 0 ? NK_SS_ALL : (NK_SS_RENDER3D | NK_SS_SHADOW);
    }
    if (EnvU64("MASALLE_DX11", 0) != 0 && !cfg.vsync) {
        rEcran->SetFrameRateCap(0.f);
    }
    NkRenderer *renderer = NkRenderer::Create(device, cfgSalle);

    if (renderer == nullptr || (!renderer->IsValid() && !renderer->Initialize())) {
        std::printf("[MaSalle] le renderer de la salle n'a pas pu s'initialiser\n");
        NkRenderer::Destroy(rEcran);
        NkDeviceFactory::Destroy(device);
        return 1;
    }
    renderer->SetFinalColorTarget(rEcran->GetTextures()->GetRHIHandle(cible->GetColorResult()));

    std::printf("[MaSalle] salle de %.1f m sur %.1f m, plafond a %.2f m\n", (double)kPiece,
                (double)kPiece, (double)kPlafond);

    // Sortie automatique, pour que la construction se vérifie sans main
    // humaine : MASALLE_EXIT=<image> arrête proprement.
    const uint64 imageDeSortie = EnvU64("MASALLE_EXIT", 0);
    const uint64 imageDeCapture = EnvU64("MASALLE_SHOT", 0);

    if (mode == 11) {
        const auto temps =
            static_cast<double>(NkChrono::Now().nanoseconds - debutInitialisation);
        std::printf("DEMARRAGE_MS %.3f\n", temps * 1e-6);
        NkRenderer::Destroy(renderer);
        NkRenderer::Destroy(rEcran);
        NkDeviceFactory::Destroy(device);
        return 0;
    }
    Mesure intervalles, avec, sans;
    int64 avant = 0, preditAvant = 0, origine = 0, debutMesure = 0;
    double reelMoinsPredit = 0;
    float lacet = 0.f, tangage = 0.f;
    NkQuatf precedente, predite;
    uint64 image = 0;
    bool tourne = true;

    while (tourne && fenetre.IsOpen()) {

        const auto maintenant = static_cast<int64>(NkChrono::Now().nanoseconds);
        if (image == 0) {
            origine = maintenant;
        }
        const auto temps = static_cast<double>(maintenant - origine) * 1e-9;
        const auto delta = static_cast<double>(maintenant - avant) * 1e-9;
        const auto instantPredit = maintenant + periodeNs;
        if (mode == 2 && image >= 30 && image < 50) {
            std::printf("maintenant = %.3f ms, predit = %.3f ms, ecart = %.3f ms\n",
                        temps * 1000.0, (instantPredit - origine) * 1e-6, periodeNs * 1e-6);
        }
        if (image == 30) {
            debutMesure = maintenant;
        }
        if (image > 30) {
            intervalles.Ajouter(delta * 1000.0);
            reelMoinsPredit += static_cast<double>(maintenant - preditAvant) * 1e-6;
        }
        avant = maintenant;
        preditAvant = instantPredit;
        int dx = 0, dy = 0;

        NkEvent *ev = nullptr;
        while (NkEvents().PollEvent(ev)) {

            if (const auto *mouvement = ev->As<NkMouseRawEvent>()) {
                dx += mouvement->GetDeltaX();
                dy += mouvement->GetDeltaY();
            }
            if (ev->As<NkWindowCloseEvent>() != nullptr) {
                tourne = false;
            }
        }
        if (!tourne) {
            break;
        }

        if (mode == 3 || mode == 5) {
            if (tour != 0) {
                lacet = static_cast<float>(temps * tour * 3.141592653589793 / 180.0);
            } else {
                lacet -= dx * 0.0022f;
                tangage = std::clamp(tangage - dy * 0.0022f, -1.5f, 1.5f);
            }
            const auto pose = Orientation(lacet, tangage);
            const auto vitesse =
                image == 0 ? NkVec3f{} : VitesseAngulaire(precedente, pose, delta);
            if (mode == 3 && image >= debutSouris && image < debutSouris + 20) {
                constexpr double Deg = 180.0 / 3.141592653589793;
                std::printf("image %llu : dt = %.3f ms, vitesse = (%.3f, %.3f, %.3f) deg/s\n",
                            static_cast<unsigned long long>(image + 1), delta * 1000.0,
                            vitesse.x * Deg, vitesse.y * Deg, vitesse.z * Deg);
            }
            if (mode == 5 && image > debutSouris) {
                avec.Ajouter(Erreur(predite, pose));
                sans.Ajouter(Erreur(precedente, pose));
            }
            precedente = pose;
            predite = Extrapoler(pose, vitesse, periodeNs * 1e-9);
        }

        if (rEcran->BeginFrame()) {
            NkICommandBuffer *cmd = rEcran->GetCmd();

            NkRender3D *r3d = renderer->GetRender3D();

            // Ce que BeginFrame ferait si ce renderer possédait l'image. En
            // mode partagé, on le rejoue à la main. Oublier ResetFrame piétine
            // les tampons uniformes d'une image à l'autre.
            renderer->FlushGraphRebuilds();
            r3d->ResetFrame();
            if (auto *mc = renderer->GetMaterialCollection()) {
                mc->Upload();
            }

            NkCamera3DData cd;
            // À hauteur d'yeux, un mètre en avant du mur du fond, regardant
            // la porte. Une caméra fixe : la tête arrive au chapitre 7.
            cd.position = {0.30f, kYeux, 1.20f};

            cd.target = {-0.70f, 1.10f, -kDemi};
            if (mode == 3 || mode == 5) {
                cd.target = cd.position + precedente * NkVec3f(0.f, 0.f, -1.f);
            }

            cd.up = {0.f, 1.f, 0.f};
            cd.fovY = 70.f;
            cd.aspect = (float32)devInit.width / (float32)devInit.height;
            cd.nearPlane = 0.05f;
            cd.farPlane = 100.f;

            NkSceneContext sctx;
            sctx.camera = NkCamera3D(cd);
            sctx.time = (float32)image / 60.f;
            // La part de lumière qui vient du ciel (0 = aucune, 1 = toute).
            r3d->SetIBLStrength(0.35f);

            NkLightDesc soleil;
            soleil.type = NkLightType::NK_DIRECTIONAL;
            soleil.direction = {-0.5f, -1.f, -0.35f};
            soleil.color = {1.f, 0.96f, 0.88f};
            soleil.intensity = 3.f;

            soleil.castShadow = false;
            if (mode == 12) {
                const auto variante = image / 8;
                soleil.direction =
                    variante == 0 ? NkVec3f{-0.9f, -0.3f, -0.2f} : NkVec3f{-0.5f, -1.f, -0.35f};
                soleil.intensity = variante == 1 ? 6.f : 3.f;
                soleil.castShadow = variante == 2;
            }

            sctx.lights.PushBack(soleil);

            r3d->BeginScene(sctx);

            for (uint64 copie = 0; copie < copies; ++copie) {
                decalageX = static_cast<float32>(copie) * 5.f;
                SoumettreLaSalle(r3d, renderer->GetMeshSystem());
            }

            // Le graphe de la salle s'exécute sur le command buffer de l'écran,
            // AVANT son Present : deux passes imbriquées sont interdites.
            if (auto *graph = renderer->GetRenderGraph()) {
                graph->Execute(cmd);
            }

            // La texture, montrée dans la fenêtre. C'est tout ce que fait le
            // renderer d'écran : recopier une image déjà faite.
            if (auto *r2d = rEcran->GetRender2D()) {
                r2d->DrawImage(cible->GetColorResult(),
                               {0.f, 0.f, (float32)devInit.width, (float32)devInit.height});
            }

            rEcran->Present();
            rEcran->EndFrame();
        }

        ++image;
        if (mode == 12) {
            if (image == 8) {
                std::printf("direction.png %d\n", cible->Capture("direction.png"));
            } else if (image == 16) {
                std::printf("intensite.png %d\n", cible->Capture("intensite.png"));
            } else if (image == 24) {
                std::printf("ombre.png %d\n", cible->Capture("ombre.png"));
                tourne = false;
            }
        }

        if (mode == 9 && verrou) {
            const auto cible = maintenant + 2 * periodeNs;
            for (auto reste = cible - static_cast<int64>(NkChrono::Now().nanoseconds);
                 reste > 0; reste = cible - static_cast<int64>(NkChrono::Now().nanoseconds)) {
                if (reste >= 2'000'000) {
                    // Arrondir vers le bas et garder une marge pour le réveil du système.
                    NkChrono::SleepMilliseconds(reste / 1'000'000 - 1);
                }
            }
        }
        if (mode == 8 && debutMesure != 0 && maintenant - debutMesure >= 60'000'000'000LL) {
            tourne = false;
        }
        if ((mode == 1 || mode == 9) && intervalles.intervalles.Size() >= 1000) {
            tourne = false;
        }
        if (mode == 2 && intervalles.intervalles.Size() >= 600) {
            tourne = false;
        }
        if (mode == 3 && image >= debutSouris + 20) {
            tourne = false;
        }
        if (mode == 5 && avec.intervalles.Size() >= 1000) {
            tourne = false;
        }

        // La capture, à une image nommée : déterministe, reproductible, et
        // c'est elle qui fait les figures du livre.
        if (imageDeCapture != 0 && image == imageDeCapture) {
            const char *chemin = getenv("MASALLE_SHOT_PATH");
            if (chemin == nullptr || *chemin == '\0') {
                chemin = "masalle.png";
            }
            const bool ok = cible->Capture(chemin);
            std::printf("[MaSalle] capture image %llu -> %s (%s)\n", (unsigned long long)image,
                        chemin, ok ? "ok" : "echec");
        }

        if (imageDeSortie != 0 && image >= imageDeSortie) {
            tourne = false;
        }
    }

    const char *attente = EnvU64("NK_VK_MAILBOX", 0) == 1 ? "sans attente" : "ecran";
    if (mode == 1) {
        std::printf("%s : moyenne %.3f ms, mediane %.3f ms, max %.3f ms\n", attente,
                    intervalles.Moyenne(), intervalles.Mediane(), intervalles.maximum);
    } else if (mode == 2 && !intervalles.intervalles.Empty()) {
        std::printf("hz = %llu, periode = %.3f ms, reel - predit = %.3f ms\n",
                    static_cast<unsigned long long>(hz), periodeNs * 1e-6,
                    reelMoinsPredit / intervalles.intervalles.Size());
    } else if (mode == 5) {
        std::printf("avec prediction : moyenne %.4f deg, max %.4f deg, sur %d images\n",
                    avec.Moyenne(), avec.maximum, static_cast<int>(avec.intervalles.Size()));
        std::printf("sans prediction : moyenne %.4f deg, max %.4f deg, sur %d images\n",
                    sans.Moyenne(), sans.maximum, static_cast<int>(sans.intervalles.Size()));
    } else if (mode == 8) {
        std::printf("%s : %llu images, moyenne %.3f ms, ecart type %.3f ms, "
                    "max %.3f ms, hors budget %llu\n",
                    attente, static_cast<unsigned long long>(intervalles.intervalles.Size()),
                    intervalles.Moyenne(), intervalles.EcartType(), intervalles.maximum,
                    static_cast<unsigned long long>(intervalles.hors));
    } else if (mode == 9) {
        std::printf("copies de la salle : %llu\n", static_cast<unsigned long long>(copies));
        std::printf("%s : moyenne %.3f ms, ecart type %.3f ms, max %.3f ms\n",
                    verrou ? "avec verrou" : "sans verrou", intervalles.Moyenne(),
                    intervalles.EcartType(), intervalles.maximum);
    }

    std::printf("[MaSalle] %llu images\n", (unsigned long long)image);

    NkRenderer::Destroy(renderer);
    NkRenderer::Destroy(rEcran);
    NkDeviceFactory::Destroy(device);
    return 0;
}
