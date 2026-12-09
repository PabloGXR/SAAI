#include <mod/amlmod.h>
#include <stdio.h>
#include <stdarg.h>
#include <string.h>
#include <strings.h>
#include <stdlib.h>
#include <stdint.h>
#include <time.h>
#include <cmath>
#include <vector>
#include <string>
#include <android/log.h>

MYMOD(net.saai.saai64, SAAI64, 0.6, SAAI)

struct CVector { float x, y, z; };
struct CVector2D { float x, y; };
struct CRectF { float left, top, right, bottom; };
struct CRGBA { uint8_t r, g, b, a; };

// ---------- direcciones y campos (libGTASA.so 2.10 de 64 bits) ----------
static const uintptr_t OFF_PED_POOL_PTR     = 0xbc3bb8;  // CPools::ms_pPedPool
static const uintptr_t OFF_GETZONEINFO      = 0x513034;  // CTheZones::GetZoneInfo
static const uintptr_t OFF_REGISTERCRIME    = 0x5057cc;  // CWanted::RegisterCrime
static const uintptr_t OFF_UPDATEEACHFRAME  = 0x506de4;  // CWanted::UpdateEachFrame
static const uintptr_t OFF_FINDPLAYERPED    = 0x4efae0;  // FindPlayerPed
static const uintptr_t OFF_CANSEEENTITY     = 0x595bb8;  // CPed::CanSeeEntity
static const uintptr_t OFF_LINEOFSIGHT      = 0x5075a4;  // CWorld::GetIsLineOfSightClear
static const uintptr_t OFF_TIMER_MS         = 0xbdc558;  // CTimer::m_snTimeInMilliseconds
static const uintptr_t OFF_TASK_NEW         = 0x5d7414;  // CTask::operator new
static const uintptr_t OFF_PHONE_CTOR       = 0x5f83e8;  // CTaskComplexUseMobilePhone ctor
static const uintptr_t OFF_ADDTASK_TEMP     = 0x5bca50;  // CPedIntelligence::AddTaskEventResponseTemp
static const uintptr_t OFF_FLEE_CTOR        = 0x62686c;  // CTaskComplexSmartFleeEntity ctor
static const uintptr_t OFF_RADAR_W2R        = 0x524ad0;  // CRadar::TransformRealWorldPointToRadarSpace
static const uintptr_t OFF_RADAR_R2S        = 0x524a30;  // CRadar::TransformRadarPointToScreenSpace
static const uintptr_t OFF_HUD_DRAW         = 0x51f6f0;  // CHud::Draw
static const uintptr_t OFF_DRAWRECT         = 0x6ee91c;  // CSprite2d::DrawRect
static const uintptr_t OFF_RSGLOBAL         = 0xc9b320;  // RsGlobal
static const uintptr_t OFF_MODELINFOPTRS    = 0xb666e0;  // CModelInfo::ms_modelInfoPtrs
static const uintptr_t OFF_REQUESTMODEL     = 0x3949e0;  // CStreaming::RequestModel
static const uintptr_t OFF_LOADALLMODELS    = 0x396b28;  // CStreaming::LoadAllRequestedModels
static const uintptr_t OFF_ADDWEAPONMODEL   = 0x59b174;  // CPed::AddWeaponModel
static const uintptr_t OFF_REMOVEWEAPONMODEL = 0x59b2b4; // CPed::RemoveWeaponModel
static const uintptr_t OFF_HUD_DRAWRADAR    = 0x51cff0;  // CHud::DrawRadar
static const uintptr_t OFF_HUD_AFTERFADE    = 0x51f9b0;  // CHud::DrawAfterFade
static const uintptr_t OFF_FONT_RENDER      = 0x6ccea0;  // CFont::RenderFontBuffer
static const uintptr_t OFF_RENDER2D         = 0x4d8994;  // Render2dStuff
static const uintptr_t OFF_RENDER2D_AFTER   = 0x4d8b00;  // Render2dStuffAfterFade
static const uintptr_t OFF_GANGOVERLAY      = 0x5291bc;  // CRadar::DrawRadarGangOverlay
static const uintptr_t OFF_DRAWAREA         = 0x528ec4;  // CRadar::DrawAreaOnRadar
static const uintptr_t OFF_VB_EMPTY         = 0x6ed428;  // CSprite2d::IsVertexBufferEmpty
static const uintptr_t OFF_VB_RENDER        = 0x6ed3bc;  // CSprite2d::RenderVertexBuffer
static const uintptr_t OFF_DRAWRECT5        = 0x6eecc0;  // CSprite2d::DrawRect (4 colores)
static const uintptr_t OFF_DRAWRECTXLU      = 0x6eee8c;  // CSprite2d::DrawRectXLU

static const int PED_HEALTH      = 1708;  // float
static const int PED_TYPE        = 1824;  // int
static const int PED_INTEL       = 1336;  // CPedIntelligence*
static const int PED_VEHICLE     = 1800;  // CVehicle*
static const int PED_FLAGS       = 1412;  // banderas (bit 8 = dentro de un vehiculo)
static const int PED_WEAPONCLUMP = 1616;  // modelo del arma/telefono en la mano
static const int PED_CURWEAPON   = 2268;  // ranura del arma actual
static const int PED_WEAPONSLOTS = 1840;  // lista de armas
static const int WEAPON_STRIDE   = 32;
static const int PED_PLAYERDATA  = 1344;  // CPlayerPedData*
static const int PLAYERDATA_WANTED  = 0;  // CWanted*
static const int PLAYERDATA_CLOTHES = 8;  // CPedClothesDesc*
static const int PLACEABLE_POS   = 8;
static const int PLACEABLE_MAT   = 24;
static const int MAT_POS         = 48;
static const int PEDTYPE_COP     = 6;
static const int PHONE_TASK_SIZE = 48;    // sizeof(CTaskComplexUseMobilePhone)
static const int FLEE_TASK_SIZE  = 80;    // sizeof(CTaskComplexSmartFleeEntity)
static const int VEH_CREATEDBY   = 1552;  // CVehicle::VehicleCreatedBy
static const int CRIME_STEAL_CAR = 6;
static const int PHONE_MODEL     = 330;
static const int MODELINFO_RWOBJECT = 64;
static const int RSGLOBAL_WIDTH  = 8;
static const int RSGLOBAL_HEIGHT = 12;

static uintptr_t gBase = 0;
static void* gHandle = nullptr;
static FILE* gLog = nullptr;
static std::string gCfgDir;
static volatile uint32_t* gTimer = nullptr;

static struct {
    int enabled = 1;
    int requireWitness = 1;
    int callDelayMs = 4000;
    int maxCallers = 2;
    int vehicleWitnesses = 0;
    int witnessFlee = 1;
    float fleeSafeDist = 60.0f;
    float callSafeDist = 22.0f;
    int maxFleeMs = 12000;
    int talkMs = 3000;
    int reportCarTheft = 1;
    int searchZone = 1;
    float searchRadius = 180.0f;
    int searchAlpha = 90;
    float radarFit = 1.0f;
    int drawMode = 1;
    int debugBox = 1;
    int drawPoint = 6;
    float witnessRadius = 25.0f;
    float copRadius = 40.0f;
    float sightArc = 2.4f;
    int lineOfSight = 1;
    int logZones = 1;
    int phoneAnim = 1;
    int icons = 1;
    float iconSize = 0.040f;   // diametro, fraccion de la altura de pantalla
    float iconRight = 0.957f;  // borde derecho, fraccion del ancho
    float iconTop = 0.308f;    // borde superior, fraccion del alto
    float iconGap = 0.008f;    // separacion, fraccion del alto
    int maxLogLines = 3000;
} cfg;

// ---------- utilidades ----------
static void Log(const char* fmt, ...) {
    char buf[512];
    va_list ap; va_start(ap, fmt);
    vsnprintf(buf, sizeof(buf), fmt, ap);
    va_end(ap);
    __android_log_print(ANDROID_LOG_INFO, "SAAI64", "%s", buf);
    if (gLog) { fprintf(gLog, "%s\n", buf); fflush(gLog); }
}

static int gCrimeLogLines = 0;
static void LogC(const char* fmt, ...) {
    if (gCrimeLogLines >= cfg.maxLogLines) return;
    gCrimeLogLines++;
    char buf[512];
    va_list ap; va_start(ap, fmt);
    vsnprintf(buf, sizeof(buf), fmt, ap);
    va_end(ap);
    Log("%s", buf);
}

static uint64_t NowMs() {
    timespec ts; clock_gettime(CLOCK_MONOTONIC, &ts);
    return (uint64_t)ts.tv_sec * 1000ULL + ts.tv_nsec / 1000000ULL;
}

// reloj del juego (se detiene cuando pausas); si no esta disponible usa el reloj real
static uint32_t GameNow() {
    return gTimer ? *gTimer : (uint32_t)NowMs();
}

static char* Trim(char* s) {
    while (*s == ' ' || *s == '\t') s++;
    char* e = s + strlen(s);
    while (e > s && (e[-1] == ' ' || e[-1] == '\t' || e[-1] == '\r' || e[-1] == '\n')) *--e = 0;
    return s;
}

static const char* DEFAULT_INI =
    "[General]\n"
    "Version=7\n"
    "Enabled=1\n"
    "\n"
    "[Witness]\n"
    "; 1 = sin testigos no hay denuncia | 0 = comportamiento original del juego\n"
    "RequireWitness=1\n"
    "; tiempo minimo (ms) desde que te ven hasta que la policia se entera\n"
    "CallDelayMs=4000\n"
    "; maximo de peatones que llaman a la vez (1 a 8)\n"
    "MaxCallers=2\n"
    "; distancia maxima (metros) a la que un peaton te ve\n"
    "WitnessRadius=25\n"
    "; distancia maxima (metros) a la que un policia te ve\n"
    "CopRadius=40\n"
    "; campo de vision en radianes\n"
    "SightArc=2.4\n"
    "; 1 = las paredes bloquean la vista\n"
    "LineOfSight=1\n"
    "; 1 = los que van dentro de un vehiculo tambien pueden ser testigos\n"
    "VehicleWitnesses=0\n"
    "; 1 = los testigos huyen de ti\n"
    "WitnessFlee=1\n"
    "; distancia (metros) a la que el que llama deja de huir y se detiene a hablar\n"
    "CallSafeDist=22\n"
    "; tiempo maximo (ms) huyendo antes de detenerse a hablar\n"
    "MaxFleeMs=12000\n"
    "; duracion (ms) de la llamada ya detenido\n"
    "TalkMs=3000\n"
    "LogZones=1\n"
    "\n"
    "[Visual]\n"
    "; 1 = el testigo hace la animacion de hablar por telefono\n"
    "PhoneAnim=1\n"
    "\n"
    "[Crimes]\n"
    "; 1 = los testigos pueden reportar el robo de vehiculos\n"
    "ReportCarTheft=1\n"
    "\n"
    "[Icons]\n"
    "; 1 = iconos de lo que sabe la policia, debajo de las estrellas\n"
    "Enabled=1\n"
    "; tamano del icono (fraccion de la altura de la pantalla)\n"
    "Size=0.040\n"
    "; borde derecho de la fila de iconos (fraccion del ancho de la pantalla)\n"
    "Right=0.957\n"
    "; borde superior de la fila de iconos (fraccion de la altura)\n"
    "Top=0.308\n"
    "; separacion entre iconos (fraccion de la altura)\n"
    "Gap=0.008\n"
    "; modo de dibujo: 1 = normal | 2 = alternativo | 3 = alternativo con transparencia\n"
    "DrawMode=1\n"
    "; 1 = dibuja arriba una cuadricula de cuadros de colores (7 columnas x 3 filas) para probar donde se puede dibujar\n"
    "DebugBox=1\n"
    "; columna (1 a 7) donde se dibujan los iconos reales; cambialo a la columna cuyos cuadros SI se ven\n"
    "DrawPoint=6\n"
    "\n"
    "[SearchZone]\n"
    "; 1 = zona de busqueda en rojo en el radar\n"
    "Enabled=1\n"
    "; radio de la zona (metros)\n"
    "Radius=180\n"
    "; opacidad de la zona (0 a 255)\n"
    "Alpha=90\n"
    "; ajuste del tamano del radar si la zona se sale del circulo (1.0 = normal)\n"
    "RadarFit=1.0\n";

static void LoadConfig() {
    std::string path = gCfgDir + "/SAAI64.ini";
    bool current = false;
    FILE* f = fopen(path.c_str(), "r");
    if (f) {
        char line[256];
        char section[32] = "";
        while (fgets(line, sizeof(line), f)) {
            char* t = Trim(line);
            if (t[0] == '[') { snprintf(section, sizeof(section), "%s", t); continue; }
            char* eq = strchr(t, '=');
            if (!eq || t[0] == ';') continue;
            *eq = 0;
            char* key = Trim(t);
            char* val = Trim(eq + 1);
            bool secIcons = !strcasecmp(section, "[Icons]");
            bool secZone = !strcasecmp(section, "[SearchZone]");
            if (!strcasecmp(key, "Version")) current = (atoi(val) >= 7);
            else if (!strcasecmp(key, "Enabled")) {
                if (secIcons) cfg.icons = atoi(val);
                else if (secZone) cfg.searchZone = atoi(val);
                else cfg.enabled = atoi(val);
            }
            else if (secIcons && !strcasecmp(key, "Size")) cfg.iconSize = (float)atof(val);
            else if (secIcons && !strcasecmp(key, "Right")) cfg.iconRight = (float)atof(val);
            else if (secIcons && !strcasecmp(key, "Top")) cfg.iconTop = (float)atof(val);
            else if (secIcons && !strcasecmp(key, "Gap")) cfg.iconGap = (float)atof(val);
            else if (secIcons && !strcasecmp(key, "DrawMode")) cfg.drawMode = atoi(val);
            else if (secIcons && !strcasecmp(key, "DebugBox")) cfg.debugBox = atoi(val);
            else if (secIcons && !strcasecmp(key, "DrawPoint")) cfg.drawPoint = atoi(val);
            else if (secZone && !strcasecmp(key, "Radius")) cfg.searchRadius = (float)atof(val);
            else if (secZone && !strcasecmp(key, "Alpha")) cfg.searchAlpha = atoi(val);
            else if (secZone && !strcasecmp(key, "RadarFit")) cfg.radarFit = (float)atof(val);
            else if (!strcasecmp(key, "RequireWitness")) cfg.requireWitness = atoi(val);
            else if (!strcasecmp(key, "CallDelayMs")) cfg.callDelayMs = atoi(val);
            else if (!strcasecmp(key, "MaxCallers")) cfg.maxCallers = atoi(val);
            else if (!strcasecmp(key, "WitnessRadius")) cfg.witnessRadius = (float)atof(val);
            else if (!strcasecmp(key, "CopRadius")) cfg.copRadius = (float)atof(val);
            else if (!strcasecmp(key, "SightArc")) cfg.sightArc = (float)atof(val);
            else if (!strcasecmp(key, "LineOfSight")) cfg.lineOfSight = atoi(val);
            else if (!strcasecmp(key, "VehicleWitnesses")) cfg.vehicleWitnesses = atoi(val);
            else if (!strcasecmp(key, "WitnessFlee")) cfg.witnessFlee = atoi(val);
            else if (!strcasecmp(key, "CallSafeDist")) cfg.callSafeDist = (float)atof(val);
            else if (!strcasecmp(key, "MaxFleeMs")) cfg.maxFleeMs = atoi(val);
            else if (!strcasecmp(key, "TalkMs")) cfg.talkMs = atoi(val);
            else if (!strcasecmp(key, "LogZones")) cfg.logZones = atoi(val);
            else if (!strcasecmp(key, "PhoneAnim")) cfg.phoneAnim = atoi(val);
            else if (!strcasecmp(key, "ReportCarTheft")) cfg.reportCarTheft = atoi(val);
        }
        fclose(f);
    }
    if (!current) {
        // ini viejo o inexistente: se reescribe con los valores nuevos
        cfg.requireWitness = 1; cfg.callDelayMs = 4000; cfg.maxCallers = 2;
        cfg.witnessRadius = 25.0f; cfg.copRadius = 40.0f; cfg.sightArc = 2.4f;
        cfg.lineOfSight = 1; cfg.logZones = 1; cfg.phoneAnim = 1; cfg.icons = 1;
        cfg.vehicleWitnesses = 0; cfg.witnessFlee = 1; cfg.callSafeDist = 22.0f;
        cfg.maxFleeMs = 12000; cfg.talkMs = 3000; cfg.reportCarTheft = 1;
        cfg.iconSize = 0.040f; cfg.iconRight = 0.957f; cfg.iconTop = 0.308f; cfg.iconGap = 0.008f;
        cfg.searchZone = 1; cfg.searchRadius = 180.0f; cfg.searchAlpha = 90; cfg.radarFit = 1.0f;
        cfg.drawMode = 1; cfg.debugBox = 1; cfg.drawPoint = 6;
        FILE* w = fopen(path.c_str(), "w");
        if (w) { fputs(DEFAULT_INI, w); fclose(w); }
    }
    if (cfg.maxCallers < 1) cfg.maxCallers = 1;
    if (cfg.maxCallers > 8) cfg.maxCallers = 8;
    if (cfg.searchAlpha < 0) cfg.searchAlpha = 0;
    if (cfg.searchAlpha > 255) cfg.searchAlpha = 255;
}

// Busca la funcion por nombre exportado; si no esta, usa la direccion fija de este APK
static void* FindFn(const char* name, const char* mangled, uintptr_t offset) {
    uintptr_t sym = gHandle ? aml->GetSym(gHandle, mangled) : 0;
    if (sym) { Log("%s: por simbolo 0x%llx", name, (unsigned long long)sym); return (void*)sym; }
    if (gBase && offset) {
        void* p = (void*)(gBase + offset);
        Log("%s: por direccion base+0x%llx", name, (unsigned long long)offset);
        return p;
    }
    Log("%s: NO ENCONTRADA", name);
    return nullptr;
}

// ---------- funciones del juego ----------
typedef void* (*GetZoneInfo_t)(const CVector*, void**);
typedef void* (*FindPlayerPed_t)(int);
typedef bool (*CanSeeEntity_t)(void*, void*, float);
typedef bool (*LineOfSight_t)(const CVector&, const CVector&, bool, bool, bool, bool, bool, bool, bool);
typedef void* (*TaskNew_t)(size_t);
typedef void (*PhoneCtor_t)(void*, int);
typedef void (*AddTask_t)(void*, void*, bool);
typedef void (*FleeCtor_t)(void*, void*, bool, float, int, int, float);
typedef void (*RadarXform_t)(CVector2D&, const CVector2D&);
typedef void (*DrawRect_t)(const CRectF&, const CRGBA&);
typedef void (*DrawArea_t)(const CRectF&, const CRGBA&, bool);
typedef void (*DrawRect5_t)(const CRectF&, const CRGBA&, const CRGBA&, const CRGBA&, const CRGBA&);
typedef bool (*VoidBool_t)();
typedef void (*VoidVoid_t)();
typedef void (*RequestModel_t)(int, int);
typedef void (*LoadAllModels_t)(bool);
typedef void (*WeaponModel_t)(void*, int);
static GetZoneInfo_t GetZoneInfo_fn = nullptr;
static FindPlayerPed_t FindPlayerPed_fn = nullptr;
static CanSeeEntity_t CanSeeEntity_fn = nullptr;
static LineOfSight_t LineOfSight_fn = nullptr;
static TaskNew_t TaskNew_fn = nullptr;
static PhoneCtor_t PhoneCtor_fn = nullptr;
static AddTask_t AddTaskTemp_fn = nullptr;
static FleeCtor_t FleeCtor_fn = nullptr;
static RadarXform_t RadarW2R_fn = nullptr;
static RadarXform_t RadarR2S_fn = nullptr;
static DrawRect_t DrawRect_fn = nullptr;
static DrawRect5_t DrawRect5_fn = nullptr;
static DrawArea_t DrawAreaOnRadar_fn = nullptr;
static DrawRect5_t DrawRectXLU_fn = nullptr;
static VoidBool_t VBEmpty_fn = nullptr;
static VoidVoid_t VBRender_fn = nullptr;
static RequestModel_t RequestModel_fn = nullptr;
static LoadAllModels_t LoadAllModels_fn = nullptr;
static WeaponModel_t AddWeaponModel_fn = nullptr;
static WeaponModel_t RemoveWeaponModel_fn = nullptr;

static void GetZoneLabel(const CVector& pos, char out[9]) {
    out[0] = 0;
    if (!GetZoneInfo_fn) return;
    void* zone = nullptr;
    GetZoneInfo_fn(&pos, &zone);
    if (!zone) return;
    memcpy(out, zone, 8);
    out[8] = 0;
    for (int i = 0; i < 8 && out[i]; i++)
        if (out[i] < 32 || out[i] > 126) { out[i] = '?'; }
}

// ---------- lista de peatones del juego ----------
static int gElemSize = 0;
static bool gElemVerified = false;

static bool GetPedPool(uint8_t** storage, uint8_t** flags, int* size) {
    if (!gBase) return false;
    uint8_t* pool = *(uint8_t**)(gBase + OFF_PED_POOL_PTR);
    if (!pool) return false;
    *storage = *(uint8_t**)(pool + 0);
    *flags   = *(uint8_t**)(pool + 8);
    *size    = *(int*)(pool + 16);
    return *storage && *flags && *size > 0 && *size < 100000;
}

static bool PedLooksSane(const uint8_t* p) {
    float h = *(const float*)(p + PED_HEALTH);
    int t = *(const int*)(p + PED_TYPE);
    return std::isfinite(h) && h > -500.0f && h < 2000.0f && t >= 0 && t <= 45;
}

// El tamano de cada peaton en la lista se deduce probando candidatos
static bool CheckElemSize(uint8_t* storage, uint8_t* flags, int size, void* player) {
    if (gElemVerified) return true;
    static const int cands[] = { 2504, 2456, 2440 };
    intptr_t off = (uint8_t*)player - storage;
    if (off < 0) return false;
    int best = 0, bestScore = -1, bestLive = 0;
    for (int es : cands) {
        if (off % es != 0 || off / es >= size) continue;
        int live = 0, ok = 0;
        for (int i = 0; i < size; i++) {
            if (flags[i] & 0x80) continue;
            live++;
            if (PedLooksSane(storage + (size_t)i * es)) ok++;
        }
        int score = (ok == live) ? ok : -1;
        if (score > bestScore) { bestScore = score; best = es; bestLive = live; }
    }
    if (!best) return false;
    if (gElemSize != best) Log("lista de peatones: tamano=%d vivos=%d", best, bestLive);
    gElemSize = best;
    if (bestLive >= 4 && bestScore == bestLive) {
        gElemVerified = true;
        Log("lista de peatones verificada (tamano=%d)", best);
    }
    return true;
}

static void GetPos(const void* ent, CVector& out) {
    const uint8_t* e = (const uint8_t*)ent;
    const uint8_t* mat = *(const uint8_t* const*)(e + PLACEABLE_MAT);
    const float* p = mat ? (const float*)(mat + MAT_POS) : (const float*)(e + PLACEABLE_POS);
    out.x = p[0]; out.y = p[1]; out.z = p[2];
}

static bool PedInVehicle(const uint8_t* ped) {
    return ((*(const uint32_t*)(ped + PED_FLAGS)) >> 8) & 1;
}

// ---------- lo que sabe la policia sobre ti ----------
struct Snap {
    float x, y, z;
    bool weapon;
    bool inVeh;
    void* veh;
    bool clothesOk;
    uint32_t attireKey;
    uint32_t appKey;
};

struct Knowledge {
    bool weapon = false;
    bool vehicle = false;  void* vehPtr = nullptr;
    bool attire = false;   uint32_t attireKey = 0;
    bool appearance = false; uint32_t appKey = 0;
};
static Knowledge gKnow;
static uint32_t gLastLearn = 0;
static void* gWantedPtr = nullptr;

// zonas de busqueda: el rectangulo del barrio donde te vieron (se guardan los ultimos 3)
struct ZoneRect { float x1, y1, x2, y2; char label[9]; };
static std::vector<ZoneRect> gZones;

static void AddZoneAt(float x, float y, float z) {
    float x1 = 0, y1 = 0, x2 = 0, y2 = 0;
    char label[9] = "";
    bool ok = false;
    if (GetZoneInfo_fn) {
        CVector p = { x, y, z };
        void* zone = nullptr;
        GetZoneInfo_fn(&p, &zone);
        if (zone) {
            const uint8_t* zb = (const uint8_t*)zone;
            float a = (float)*(const int16_t*)(zb + 16), b = (float)*(const int16_t*)(zb + 18);
            float c = (float)*(const int16_t*)(zb + 22), d = (float)*(const int16_t*)(zb + 24);
            x1 = fminf(a, c); x2 = fmaxf(a, c); y1 = fminf(b, d); y2 = fmaxf(b, d);
            float w = x2 - x1, h = y2 - y1;
            ok = (w >= 60.0f && h >= 60.0f && w <= 1500.0f && h <= 1500.0f &&
                  x >= x1 - 2.0f && x <= x2 + 2.0f && y >= y1 - 2.0f && y <= y2 + 2.0f);
            memcpy(label, zb, 8);
            label[8] = 0;
            for (int i = 0; i < 8 && label[i]; i++) if (label[i] < 32 || label[i] > 126) label[i] = '?';
        }
    }
    if (!ok) {
        // sin datos del barrio: cuadrado alrededor del ultimo lugar donde te vieron
        x1 = x - cfg.searchRadius; x2 = x + cfg.searchRadius;
        y1 = y - cfg.searchRadius; y2 = y + cfg.searchRadius;
    }
    for (size_t i = 0; i < gZones.size(); i++) {
        if (fabsf(gZones[i].x1 - x1) < 1.0f && fabsf(gZones[i].y1 - y1) < 1.0f &&
            fabsf(gZones[i].x2 - x2) < 1.0f && fabsf(gZones[i].y2 - y2) < 1.0f) {
            ZoneRect zr = gZones[i];
            gZones.erase(gZones.begin() + i);
            gZones.insert(gZones.begin(), zr);
            return;
        }
    }
    ZoneRect nz; nz.x1 = x1; nz.y1 = y1; nz.x2 = x2; nz.y2 = y2;
    memcpy(nz.label, label, 9);
    gZones.insert(gZones.begin(), nz);
    if (gZones.size() > 3) gZones.pop_back();
    LogC("[zona] zona de busqueda en %s: (%.0f,%.0f)-(%.0f,%.0f)%s", label[0] ? label : "?", x1, y1, x2, y2, ok ? "" : " (cuadrado)");
}

static uint32_t Fnv(uint32_t h, uint32_t v) { h ^= v; h *= 16777619u; return h; }

// atuendo = torso, piernas y zapatos | apariencia = pelo y accesorios (gorra, lentes, etc.)
static bool ClothesKeys(const uint8_t* ped, uint32_t& attire, uint32_t& app) {
    const uint8_t* pd = *(const uint8_t* const*)(ped + PED_PLAYERDATA);
    if (!pd) return false;
    const uint8_t* cd = *(const uint8_t* const*)(pd + PLAYERDATA_CLOTHES);
    if (!cd) return false;
    const uint32_t* mk = (const uint32_t*)(cd + 0);   // 10 modelos
    const uint32_t* tk = (const uint32_t*)(cd + 40);  // 18 texturas
    uint32_t a = 2166136261u, b = 2166136261u;
    a = Fnv(a, mk[0]); a = Fnv(a, mk[2]); a = Fnv(a, mk[3]);
    a = Fnv(a, tk[0]); a = Fnv(a, tk[2]); a = Fnv(a, tk[3]);
    b = Fnv(b, mk[1]);
    for (int i = 4; i < 10; i++) b = Fnv(b, mk[i]);
    b = Fnv(b, tk[1]);
    for (int i = 13; i < 18; i++) b = Fnv(b, tk[i]);
    attire = a; app = b;
    return true;
}

static bool PlayerHasWeapon(const uint8_t* ped) {
    unsigned v = *(const uint8_t*)(ped + PED_CURWEAPON);
    if (v <= 12) {
        if (v == 0) return false;
        int type = *(const int*)(ped + PED_WEAPONSLOTS + WEAPON_STRIDE * (int)v);
        return type != 0 && !(type >= 40 && type <= 46);
    }
    return v <= 39;
}

static Snap TakeSnapshot(const uint8_t* player) {
    Snap s;
    CVector pp; GetPos(player, pp);
    s.x = pp.x; s.y = pp.y; s.z = pp.z;
    s.weapon = PlayerHasWeapon(player);
    s.inVeh = PedInVehicle(player);
    s.veh = s.inVeh ? *(void* const*)(player + PED_VEHICLE) : nullptr;
    s.attireKey = 0; s.appKey = 0;
    s.clothesOk = ClothesKeys(player, s.attireKey, s.appKey);
    return s;
}

static void Learn(const Snap& s) {
    gLastLearn = GameNow();
    AddZoneAt(s.x, s.y, s.z);
    if (s.weapon) gKnow.weapon = true;
    if (s.inVeh && s.veh) { gKnow.vehicle = true; gKnow.vehPtr = s.veh; }
    if (s.clothesOk) {
        gKnow.attire = true;     gKnow.attireKey = s.attireKey;
        gKnow.appearance = true; gKnow.appKey = s.appKey;
    }
    LogC("[policia] sabe: arma=%d vehiculo=%d atuendo=%d apariencia=%d",
         gKnow.weapon, gKnow.vehicle, gKnow.attire, gKnow.appearance);
}

// ---------- telefono del testigo ----------
static bool PhoneModelLoaded() {
    if (!gBase) return false;
    uint8_t* const* ptrs = (uint8_t* const*)(gBase + OFF_MODELINFOPTRS);
    const uint8_t* mi = ptrs[PHONE_MODEL];
    return mi && *(void* const*)(mi + MODELINFO_RWOBJECT);
}

static bool EnsurePhoneModel() {
    static int tries = 0;
    if (PhoneModelLoaded()) return true;
    if (tries < 6 && RequestModel_fn && LoadAllModels_fn) {
        tries++;
        RequestModel_fn(PHONE_MODEL, 2);
        LoadAllModels_fn(false);
        Log("modelo del telefono solicitado (intento %d): %s", tries, PhoneModelLoaded() ? "cargado" : "no cargado");
    }
    return PhoneModelLoaded();
}

// 0 = ok | 1 faltan funciones | 2 peaton no valido | 3 va en vehiculo | 4 sin memoria
static int GivePhoneTask(uint8_t* ped, int durationMs) {
    if (!TaskNew_fn || !PhoneCtor_fn || !AddTaskTemp_fn) return 1;
    uint8_t* intel = *(uint8_t**)(ped + PED_INTEL);
    if (!intel || *(uint8_t**)(intel + 0) != ped) return 2;
    if (PedInVehicle(ped)) return 3;
    EnsurePhoneModel();
    void* task = TaskNew_fn(PHONE_TASK_SIZE);
    if (!task) return 4;
    PhoneCtor_fn(task, durationMs);
    AddTaskTemp_fn(intel, task, false);
    return 0;
}

static int GiveFleeTask(uint8_t* ped, void* player) {
    if (!TaskNew_fn || !FleeCtor_fn || !AddTaskTemp_fn) return 1;
    uint8_t* intel = *(uint8_t**)(ped + PED_INTEL);
    if (!intel || *(uint8_t**)(intel + 0) != ped) return 2;
    if (PedInVehicle(ped)) return 3;
    void* task = TaskNew_fn(FLEE_TASK_SIZE);
    if (!task) return 4;
    FleeCtor_fn(task, player, true, cfg.fleeSafeDist, 0, 1000, 1.0f);
    AddTaskTemp_fn(intel, task, false);
    return 0;
}

// peatones a los que ya se les mando huir (para no repetirlo en cada disparo)
struct FleeRec { int idx; uint8_t flag; uint32_t until; };
static std::vector<FleeRec> gFlee;

static bool FleeCooling(int idx, uint8_t flag, uint32_t now) {
    for (auto& f : gFlee)
        if (f.idx == idx && f.flag == flag && (int32_t)(now - f.until) < 0) return true;
    return false;
}

static void FleeMark(int idx, uint8_t flag, uint32_t now) {
    for (size_t i = 0; i < gFlee.size();) {
        if ((int32_t)(now - gFlee[i].until) >= 0) gFlee.erase(gFlee.begin() + i); else ++i;
    }
    if (gFlee.size() > 64) gFlee.erase(gFlee.begin());
    gFlee.push_back({ idx, flag, now + 8000 });
}

// ---------- llamadas de testigos y crimenes pendientes ----------
struct Call {
    uint32_t id;
    int idx;
    uint8_t flag;
    uint32_t due;
    bool dueSet;
    bool dead;
    uint32_t phoneCheckAt;
    bool modelByUs;
    bool phoneStarted;
    int phase;          // 0 = huyendo mientras marca | 1 = detenido hablando
    uint32_t start;
};
static std::vector<Call> gCalls;
static uint32_t gNextCallId = 1;

struct Pending {
    void* self; int type; CVector pos; uint64_t ped; bool flag;
    uint32_t created;
    uint32_t calls[8];
    int nCalls;
    Snap snap;
};
static std::vector<Pending> gPending;

static Call* FindCallById(uint32_t id) {
    for (auto& c : gCalls) if (c.id == id) return &c;
    return nullptr;
}

static bool CallValid(const Call& c, uint8_t* storage, uint8_t* flags, int size) {
    if (c.idx < 0 || c.idx >= size) return false;
    if (flags[c.idx] != c.flag || (flags[c.idx] & 0x80)) return false;
    float h = *(float*)(storage + (size_t)c.idx * gElemSize + PED_HEALTH);
    return h > 0.0f;
}

typedef void (*RegisterCrime_t)(void*, int, const CVector&, uint64_t, bool);
static RegisterCrime_t RegisterCrime_orig = nullptr;

static bool SlotSame(const Call& c, uint8_t* flags, int size) {
    return c.idx >= 0 && c.idx < size && flags[c.idx] == c.flag;
}

// quita el telefono de la mano (tambien si el peaton murio) para que no quede con el celular puesto
static void DropPhone(Call& c, uint8_t* storage, uint8_t* flags, int size, bool poolOk) {
    if (!c.phoneStarted && !c.modelByUs) return;
    c.phoneStarted = false;
    c.modelByUs = false;
    if (!poolOk || !RemoveWeaponModel_fn || !SlotSame(c, flags, size)) return;
    uint8_t* ped = storage + (size_t)c.idx * gElemSize;
    if (*(void**)(ped + PED_WEAPONCLUMP)) RemoveWeaponModel_fn(ped, PHONE_MODEL);
}

// el testigo deja de huir, se detiene y habla por telefono; al terminar la llamada la policia se entera
static void StartTalk(Call& c, uint8_t* ped, uint32_t now) {
    int code = cfg.phoneAnim ? GivePhoneTask(ped, cfg.talkMs) : -1;
    c.phase = 1;
    c.phoneStarted = (code == 0);
    uint32_t minEnd = c.start + (uint32_t)cfg.callDelayMs;
    if (cfg.phoneAnim) {
        uint32_t talkEnd = now + (uint32_t)cfg.talkMs;
        c.due = ((int32_t)(talkEnd - minEnd) >= 0) ? talkEnd : minEnd;
    } else {
        c.due = minEnd;
    }
    c.dueSet = true;
    c.phoneCheckAt = (code == 0) ? now + 900 : 0;
    LogC("[testigo] peaton #%d se detiene a hablar | telefono: %s", c.idx, code == 0 ? "si" : "no");
}

static uint32_t gLastCarCrime = 0;
static bool gSynthetic = false;

static void RegisterCrime_hook(void* self, int type, const CVector& pos, uint64_t ped, bool flag) {
    if (self) gWantedPtr = self;
    if (type == CRIME_STEAL_CAR && !gSynthetic) gLastCarCrime = GameNow();
    if (!cfg.enabled) { RegisterCrime_orig(self, type, pos, ped, flag); return; }

    uint8_t *storage = nullptr, *flags = nullptr; int size = 0;
    void* player = FindPlayerPed_fn ? FindPlayerPed_fn(0) : nullptr;
    if (!player || !GetPedPool(&storage, &flags, &size) || !CheckElemSize(storage, flags, size, player)) {
        // sin datos fiables: comportamiento original
        RegisterCrime_orig(self, type, pos, ped, flag);
        return;
    }

    CVector pp; GetPos(player, pp);
    char zone[9] = "";
    if (cfg.logZones) GetZoneLabel(pos, zone);

    int found[8]; uint8_t foundFlag[8]; float foundDist[8]; int nFound = 0;
    bool copSees = false;

    for (int i = 0; i < size && !copSees; i++) {
        uint8_t fl = flags[i];
        if (fl & 0x80) continue;
        uint8_t* p = storage + (size_t)i * gElemSize;
        if (p == (uint8_t*)player) continue;
        if (!(*(float*)(p + PED_HEALTH) > 0.0f)) continue;
        int t = *(int*)(p + PED_TYPE);
        bool isCop = (t == PEDTYPE_COP);
        bool isCiv = (t == 4 || t == 5);
        if (!isCop && !isCiv) continue;
        if (!isCop && nFound >= 8) continue;
        if (isCiv && !cfg.vehicleWitnesses && PedInVehicle(p)) continue;

        CVector wp; GetPos(p, wp);
        float dx = wp.x - pp.x, dy = wp.y - pp.y, dz = wp.z - pp.z;
        float d2 = dx * dx + dy * dy + dz * dz;
        float r = isCop ? cfg.copRadius : cfg.witnessRadius;
        if (d2 > r * r) continue;
        if (CanSeeEntity_fn && !CanSeeEntity_fn(p, player, cfg.sightArc)) continue;
        if (cfg.lineOfSight && LineOfSight_fn) {
            CVector a = { wp.x, wp.y, wp.z + 0.6f };
            CVector b = { pp.x, pp.y, pp.z + 0.6f };
            if (!LineOfSight_fn(a, b, true, false, false, false, false, false, false)) continue;
        }
        if (isCop) { copSees = true; break; }
        found[nFound] = i; foundFlag[nFound] = fl; foundDist[nFound] = sqrtf(d2); nFound++;
    }

    Snap snap = TakeSnapshot((const uint8_t*)player);

    if (copSees) {
        LogC("[crimen] tipo=%d zona=%s -> lo vio un POLICIA, aviso inmediato", type, zone);
        Learn(snap);
        RegisterCrime_orig(self, type, pos, ped, flag);
        return;
    }
    if (nFound == 0) {
        if (cfg.requireWitness) {
            LogC("[crimen] tipo=%d zona=%s -> sin testigos a pie, no se reporta", type, zone);
        } else {
            RegisterCrime_orig(self, type, pos, ped, flag);
        }
        return;
    }

    // ordenar testigos del mas cercano al mas lejano
    for (int a = 1; a < nFound; a++) {
        int fi = found[a]; uint8_t ff = foundFlag[a]; float fd = foundDist[a];
        int b = a - 1;
        while (b >= 0 && foundDist[b] > fd) {
            found[b + 1] = found[b]; foundFlag[b + 1] = foundFlag[b]; foundDist[b + 1] = foundDist[b];
            b--;
        }
        found[b + 1] = fi; foundFlag[b + 1] = ff; foundDist[b + 1] = fd;
    }

    if (gPending.size() >= 32) gPending.erase(gPending.begin());
    Pending pd;
    pd.self = self; pd.type = type; pd.pos = pos; pd.ped = ped; pd.flag = flag;
    pd.created = GameNow(); pd.nCalls = 0; pd.snap = snap;
    uint32_t now = GameNow();
    int maxC = cfg.maxCallers;

    // 1) testigos que ya estan llamando
    bool used[8] = { false, false, false, false, false, false, false, false };
    for (int k = 0; k < nFound && pd.nCalls < maxC; k++) {
        for (auto& e : gCalls) {
            if (!e.dead && e.idx == found[k] && e.flag == foundFlag[k]) {
                pd.calls[pd.nCalls++] = e.id; used[k] = true; break;
            }
        }
    }
    // 2) nuevos testigos que llaman (sin pasar del maximo de llamadas a la vez)
    int active = 0;
    for (auto& e : gCalls) if (!e.dead) active++;
    for (int k = 0; k < nFound && pd.nCalls < maxC && active < maxC; k++) {
        if (used[k]) continue;
        uint8_t* wped = storage + (size_t)found[k] * gElemSize;
        Call nc;
        nc.id = gNextCallId++; nc.idx = found[k]; nc.flag = foundFlag[k];
        nc.due = 0; nc.dueSet = false; nc.dead = false;
        nc.phoneCheckAt = 0; nc.modelByUs = false; nc.phoneStarted = false;
        nc.phase = 0; nc.start = now;
        gCalls.push_back(nc);
        Call& ref = gCalls.back();
        const char* mode;
        if (cfg.phoneAnim && cfg.witnessFlee) {
            // empieza huyendo mientras marca; se detiene a hablar cuando ya esta lejos
            int code = GiveFleeTask(wped, player);
            if (code != 0) { StartTalk(ref, wped, now); mode = "no pudo huir, habla ahi mismo"; }
            else { FleeMark(found[k], foundFlag[k], now); mode = "huye mientras marca"; }
        } else {
            StartTalk(ref, wped, now);
            mode = "habla ahi mismo";
        }
        pd.calls[pd.nCalls++] = ref.id;
        used[k] = true;
        active++;
        LogC("[testigo] peaton #%d a %.1f m empieza a llamar: %s", found[k], foundDist[k], mode);
    }
    // 3) si ya hay el maximo de llamadas y ninguna es de estos testigos, el crimen se suma a las llamadas en curso
    if (pd.nCalls == 0) {
        for (auto& e : gCalls) {
            if (!e.dead && pd.nCalls < 8) pd.calls[pd.nCalls++] = e.id;
        }
    }
    // 4) el resto de testigos huye (sin llamar)
    if (cfg.witnessFlee) {
        for (int k = 0; k < nFound; k++) {
            if (used[k] || FleeCooling(found[k], foundFlag[k], now)) continue;
            GiveFleeTask(storage + (size_t)found[k] * gElemSize, player);
            FleeMark(found[k], foundFlag[k], now);
        }
    }
    if (pd.nCalls == 0) {
        LogC("[crimen] tipo=%d zona=%s -> sin llamadas posibles, no se reporta", type, zone);
        return;
    }
    LogC("[crimen] tipo=%d zona=%s -> %d testigo(s) vieron, %d llaman", type, zone, nFound, pd.nCalls);
    gPending.push_back(pd);
}

// ---------- robo de vehiculos ----------
static void* gPrevVeh = nullptr;
static bool gTheftInit = false;
static std::vector<void*> gOwnedVeh;

static bool IsOwnedVeh(void* v) {
    for (void* o : gOwnedVeh) if (o == v) return true;
    return false;
}
static void AddOwnedVeh(void* v) {
    if (IsOwnedVeh(v)) return;
    if (gOwnedVeh.size() >= 64) gOwnedVeh.erase(gOwnedVeh.begin());
    gOwnedVeh.push_back(v);
}

// Cuando el jugador se sube por primera vez a un vehiculo ajeno (de la calle o estacionado), se registra
// como robo y pasa por el mismo sistema de testigos
static void PollVehicleTheft() {
    if (!cfg.enabled || !cfg.reportCarTheft || !FindPlayerPed_fn) return;
    uint8_t* player = (uint8_t*)FindPlayerPed_fn(0);
    if (!player) { gTheftInit = false; return; }
    void* veh = PedInVehicle(player) ? *(void**)(player + PED_VEHICLE) : nullptr;
    if (!gTheftInit) {
        gTheftInit = true; gPrevVeh = veh;
        if (veh) AddOwnedVeh(veh);
        return;
    }
    if (veh && veh != gPrevVeh) {
        uint8_t cb = *((uint8_t*)veh + VEH_CREATEDBY);
        bool theft = (cb == 1 || cb == 3) && !IsOwnedVeh(veh);
        AddOwnedVeh(veh);
        // si el propio juego ya registro el robo hace un momento, no se duplica
        if (theft && (int32_t)(GameNow() - gLastCarCrime) < 3000) theft = false;
        if (theft) {
            const uint8_t* pdata = *(const uint8_t* const*)(player + PED_PLAYERDATA);
            void* w = pdata ? *(void* const*)(pdata + PLAYERDATA_WANTED) : nullptr;
            if (!w) w = gWantedPtr;
            if (w) {
                CVector pos; GetPos(player, pos);
                LogC("[robo] el jugador se subio a un vehiculo ajeno (origen=%d)", (int)cb);
                gSynthetic = true;
                RegisterCrime_hook(w, CRIME_STEAL_CAR, pos, 0, false);
                gSynthetic = false;
            }
        }
    }
    gPrevVeh = veh;
}

static void PruneCalls(uint8_t* storage, uint8_t* flags, int size, bool poolOk) {
    for (size_t c = 0; c < gCalls.size();) {
        bool usedBy = false;
        for (auto& p : gPending)
            for (int k = 0; k < p.nCalls; k++)
                if (p.calls[k] == gCalls[c].id) usedBy = true;
        if (!usedBy) {
            DropPhone(gCalls[c], storage, flags, size, poolOk);
            gCalls.erase(gCalls.begin() + c);
        } else {
            ++c;
        }
    }
}

typedef void (*UpdateEachFrame_t)(void*);
static UpdateEachFrame_t UpdateEachFrame_orig = nullptr;

static void UpdateEachFrame_hook(void* self) {
    UpdateEachFrame_orig(self);
    PollVehicleTheft();
    if (gPending.empty() && gCalls.empty()) return;

    uint8_t *storage = nullptr, *flags = nullptr; int size = 0;
    bool poolOk = gElemSize && GetPedPool(&storage, &flags, &size);
    uint32_t now = GameNow();
    uint8_t* player = FindPlayerPed_fn ? (uint8_t*)FindPlayerPed_fn(0) : nullptr;
    CVector pp = { 0.0f, 0.0f, 0.0f };
    if (player) GetPos(player, pp);

    for (auto& c : gCalls) {
        if (c.dead) continue;
        if (!poolOk || !CallValid(c, storage, flags, size)) {
            c.dead = true;
            DropPhone(c, storage, flags, size, poolOk);
            LogC("[testigo] peaton #%d ya no puede llamar (muerto o desaparecido)", c.idx);
            continue;
        }
        uint8_t* ped = storage + (size_t)c.idx * gElemSize;

        // huye mientras marca; cuando esta lejos (o ya paso mucho tiempo) se detiene a hablar
        if (c.phase == 0) {
            bool go = ((int32_t)(now - c.start) >= cfg.maxFleeMs);
            if (!go && player) {
                CVector wp; GetPos(ped, wp);
                float dx = wp.x - pp.x, dy = wp.y - pp.y;
                go = (dx * dx + dy * dy >= cfg.callSafeDist * cfg.callSafeDist);
            }
            if (go) StartTalk(c, ped, now);
        }

        // si la tarea de telefono no puso el telefono en la mano, se lo ponemos
        if (c.phoneCheckAt && (int32_t)(now - c.phoneCheckAt) >= 0) {
            c.phoneCheckAt = 0;
            if (!*(void**)(ped + PED_WEAPONCLUMP) && PhoneModelLoaded() && AddWeaponModel_fn) {
                AddWeaponModel_fn(ped, PHONE_MODEL);
                c.modelByUs = true;
                LogC("[testigo] peaton #%d: telefono puesto en la mano", c.idx);
            }
        }
    }

    for (size_t i = 0; i < gPending.size();) {
        Pending p = gPending[i];
        if ((int32_t)(now - p.created) > 60000) {
            LogC("[crimen] tipo=%d caducado, descartado", p.type);
            gPending.erase(gPending.begin() + i);
            continue;
        }
        bool deliver = false; int alive = 0;
        for (int k = 0; k < p.nCalls; k++) {
            Call* c = FindCallById(p.calls[k]);
            if (!c || c->dead) continue;
            alive++;
            if (c->dueSet && (int32_t)(now - c->due) >= 0) deliver = true;
        }
        if (deliver) {
            gPending.erase(gPending.begin() + i);
            LogC("[crimen] tipo=%d -> la llamada llego a la policia", p.type);
            Learn(p.snap);
            RegisterCrime_orig(p.self, p.type, p.pos, p.ped, p.flag);
        } else if (alive == 0) {
            gPending.erase(gPending.begin() + i);
            LogC("[crimen] tipo=%d -> todos los testigos eliminados, no se reporta", p.type);
        } else {
            ++i;
        }
    }

    PruneCalls(storage, flags, size, poolOk);
}

// ---------- iconos de lo que sabe la policia ----------
static void FillRect(float x1, float y1, float x2, float y2, const CRGBA& c) {
    CRectF r = { x1, y1, x2, y2 };
    if (cfg.drawMode == 2 && DrawRect5_fn) DrawRect5_fn(r, c, c, c, c);
    else if (cfg.drawMode == 3 && DrawRectXLU_fn) DrawRectXLU_fn(r, c, c, c, c);
    else if (DrawRect_fn) DrawRect_fn(r, c);
}

// vacia el buffer de rectangulos/sprites para que lo dibujado salga en pantalla
static void FlushSprites() {
    if (VBEmpty_fn && VBRender_fn && !VBEmpty_fn()) VBRender_fn();
}

static void FillCircle(float cx, float cy, float r, const CRGBA& c) {
    float step = r / 14.0f;
    if (step < 1.0f) step = 1.0f;
    for (float dy = -r; dy < r; dy += step) {
        float mid = dy + step * 0.5f;
        float hw2 = r * r - mid * mid;
        if (hw2 <= 0.0f) continue;
        float hw = sqrtf(hw2);
        FillRect(cx - hw, cy + dy, cx + hw, cy + dy + step + 0.5f, c);
    }
}

static void FillTriangle(float cx, float topY, float botY, float halfBase, const CRGBA& c) {
    float h = botY - topY;
    float step = h / 16.0f;
    if (step < 1.0f) step = 1.0f;
    for (float y = topY; y < botY; y += step) {
        float t = (y + step * 0.5f - topY) / h;
        float hw = halfBase * t;
        FillRect(cx - hw, y, cx + hw, y + step + 0.5f, c);
    }
}

static void GlyphWeapon(float cx, float cy, float R, const CRGBA& w) {
    FillRect(cx - 0.60f * R, cy - 0.30f * R, cx + 0.62f * R, cy - 0.04f * R, w);   // corredera
    FillRect(cx - 0.52f * R, cy - 0.04f * R, cx - 0.20f * R, cy + 0.22f * R, w);   // empunadura
    FillRect(cx - 0.58f * R, cy + 0.22f * R, cx - 0.28f * R, cy + 0.50f * R, w);
    FillRect(cx - 0.20f * R, cy - 0.04f * R, cx + 0.24f * R, cy + 0.06f * R, w);   // guardamonte
    FillRect(cx + 0.16f * R, cy + 0.06f * R, cx + 0.24f * R, cy + 0.20f * R, w);
}

static void GlyphCar(float cx, float cy, float R, const CRGBA& w, const CRGBA& bg) {
    FillRect(cx - 0.66f * R, cy - 0.02f * R, cx + 0.66f * R, cy + 0.30f * R, w);   // carroceria
    FillRect(cx - 0.50f * R, cy - 0.12f * R, cx + 0.42f * R, cy - 0.02f * R, w);
    FillRect(cx - 0.36f * R, cy - 0.30f * R, cx + 0.26f * R, cy - 0.12f * R, w);   // techo
    FillRect(cx - 0.28f * R, cy - 0.24f * R, cx - 0.02f * R, cy - 0.10f * R, bg);  // ventanas
    FillRect(cx + 0.04f * R, cy - 0.24f * R, cx + 0.18f * R, cy - 0.10f * R, bg);
    FillCircle(cx - 0.38f * R, cy + 0.32f * R, 0.17f * R, w);                      // ruedas
    FillCircle(cx - 0.38f * R, cy + 0.32f * R, 0.08f * R, bg);
    FillCircle(cx + 0.38f * R, cy + 0.32f * R, 0.17f * R, w);
    FillCircle(cx + 0.38f * R, cy + 0.32f * R, 0.08f * R, bg);
}

static void GlyphHanger(float cx, float cy, float R, const CRGBA& w, const CRGBA& bg) {
    FillCircle(cx, cy - 0.42f * R, 0.15f * R, w);                                   // gancho
    FillCircle(cx, cy - 0.42f * R, 0.07f * R, bg);
    FillRect(cx - 0.04f * R, cy - 0.30f * R, cx + 0.04f * R, cy - 0.16f * R, w);   // cuello
    FillTriangle(cx, cy - 0.18f * R, cy + 0.34f * R, 0.64f * R, w);                 // percha
    FillTriangle(cx, cy - 0.04f * R, cy + 0.26f * R, 0.46f * R, bg);
    FillRect(cx - 0.64f * R, cy + 0.28f * R, cx + 0.64f * R, cy + 0.36f * R, w);   // barra
}

static void GlyphHead(float cx, float cy, float R, const CRGBA& w) {
    FillCircle(cx, cy - 0.20f * R, 0.26f * R, w);                                   // cabeza
    float y0 = cy + 0.14f * R, y1 = cy + 0.56f * R;
    float step = (y1 - y0) / 12.0f;
    if (step < 1.0f) step = 1.0f;
    for (float y = y0; y < y1; y += step) {
        float t = 1.0f - (y + step * 0.5f - y0) / (y1 - y0);
        float hw = 0.58f * R * sqrtf(fmaxf(0.0f, 1.0f - t * t));                    // hombros
        FillRect(cx - hw, y, cx + hw, y + step + 0.5f, w);
    }
}

enum { ICON_APPEARANCE = 0, ICON_ATTIRE = 1, ICON_VEHICLE = 2, ICON_WEAPON = 3 };

static void DrawIcon(int kind, float cx, float cy, float R) {
    const CRGBA ring = { 205, 55, 48, 255 };
    const CRGBA fill = { 118, 16, 20, 240 };
    const CRGBA white = { 255, 255, 255, 255 };
    FillCircle(cx, cy, R, ring);
    FillCircle(cx, cy, R * 0.86f, fill);
    switch (kind) {
        case ICON_APPEARANCE: GlyphHead(cx, cy, R, white); break;
        case ICON_ATTIRE:     GlyphHanger(cx, cy, R, white, fill); break;
        case ICON_VEHICLE:    GlyphCar(cx, cy, R, white, fill); break;
        case ICON_WEAPON:     GlyphWeapon(cx, cy, R, white); break;
    }
}

typedef void (*HudDraw_t)();
static HudDraw_t HudDraw_orig = nullptr;
static bool gIconsLogged = false;
static bool gZoneLogged = false;
static int gDiagLines = 0;
static uint32_t gDiagLast = 0;
static int gPrevLevel = 0;

static uint32_t ReadWantedLevel(const uint8_t* player) {
    const uint8_t* pdata = *(const uint8_t* const*)(player + PED_PLAYERDATA);
    const uint8_t* w = pdata ? *(const uint8_t* const*)(pdata + PLAYERDATA_WANTED) : nullptr;
    if (!w) w = (const uint8_t*)gWantedPtr;
    if (!w) return 0;
    uint32_t level = *(const uint32_t*)w;
    return level > 6 ? 0 : level;
}

// zona de busqueda: el propio juego pinta el area (rectangulo del barrio) en el radar y en el mapa grande
static void DrawSearchZones(bool inMenu) {
    if (!cfg.searchZone || gZones.empty() || !DrawAreaOnRadar_fn || gPrevLevel <= 0) return;
    float pulse = 0.8f + 0.2f * sinf((float)GameNow() * 0.004f);
    for (size_t i = 0; i < gZones.size(); i++) {
        float fade = (i == 0) ? 1.0f : 0.55f;
        float al = (float)cfg.searchAlpha * pulse * fade;
        if (al > 255.0f) al = 255.0f;
        CRGBA col = { 230, 20, 20, (uint8_t)al };
        CRectF r = { gZones[i].x1, gZones[i].y2, gZones[i].x2, gZones[i].y1 };
        DrawAreaOnRadar_fn(r, col, inMenu);
    }
    if (!gZoneLogged) { gZoneLogged = true; Log("zona de busqueda dibujada (%u zona(s), mapa=%d)", (unsigned)gZones.size(), (int)inMenu); }
}

static void DrawPoliceIcons(const uint8_t* player, float W, float H, uint32_t level) {
    if (!cfg.icons || !DrawRect_fn) return;

    // que iconos se muestran ahora (se apagan si cambias de ropa, guardas el arma o bajas del vehiculo)
    int icons[4]; int n = 0;
    uint32_t curAttire = 0, curApp = 0;
    bool clothes = ClothesKeys(player, curAttire, curApp);
    bool okApp = gKnow.appearance && clothes && curApp == gKnow.appKey;
    bool okAtt = gKnow.attire && clothes && curAttire == gKnow.attireKey;
    bool inVeh = PedInVehicle(player);
    bool okVeh = gKnow.vehicle && inVeh && *(void* const*)(player + PED_VEHICLE) == gKnow.vehPtr;
    bool hasW = PlayerHasWeapon(player);
    bool okWea = gKnow.weapon && hasW;
    if (okApp) icons[n++] = ICON_APPEARANCE;
    if (okAtt) icons[n++] = ICON_ATTIRE;
    if (okVeh) icons[n++] = ICON_VEHICLE;
    if (okWea) icons[n++] = ICON_WEAPON;

    if (n == 0) {
        uint32_t now = GameNow();
        if (gDiagLines < 25 && (int32_t)(now - gDiagLast) > 4000) {
            gDiagLast = now; gDiagLines++;
            Log("iconos: ninguno visible (nivel=%u) | sabe arma=%d atuendo=%d apariencia=%d vehiculo=%d | ahora arma=%d ropa=%d/%d vehiculo=%d",
                level, gKnow.weapon, gKnow.attire, gKnow.appearance, gKnow.vehicle,
                hasW, okAtt, okApp, inVeh);
        }
        return;
    }

    float R = cfg.iconSize * H * 0.5f;
    float gap = cfg.iconGap * H;
    float right = cfg.iconRight * W;
    float cy = cfg.iconTop * H + R;
    if (!gIconsLogged) {
        gIconsLogged = true;
        Log("iconos: pantalla %.0fx%.0f radio=%.1f (nivel=%u)", W, H, R, level);
    }
    for (int i = 0; i < n; i++) {
        float cx = right - R - (float)(n - 1 - i) * (2.0f * R + gap);
        DrawIcon(icons[i], cx, cy, R);
    }
}

// estado del cuadro actual (se calcula antes de que el juego dibuje el HUD)
static uint32_t gHudLevel = 0;
static float gHudW = 0.0f, gHudH = 0.0f;
static const uint8_t* gHudPlayer = nullptr;
static int gPointCalls[8] = { 0, 0, 0, 0, 0, 0, 0, 0 };

// prueba de dibujo: 7 columnas (puntos del juego) x 3 filas (funciones de dibujo)
static void DrawDebugMatrix(int point) {
    static const CRGBA colors[7] = {
        { 255, 0, 255, 255 }, { 0, 255, 255, 255 }, { 255, 255, 0, 255 }, { 0, 255, 0, 255 },
        { 255, 255, 255, 255 }, { 255, 140, 0, 255 }, { 60, 90, 255, 255 }
    };
    if (point < 1 || point > 7) return;
    const CRGBA& c = colors[point - 1];
    float x = gHudW * (0.40f + 0.055f * (float)(point - 1));
    float w = gHudW * 0.04f, h = gHudH * 0.025f;
    for (int row = 0; row < 3; row++) {
        float y = gHudH * (0.015f + 0.035f * (float)row);
        CRectF r = { x, y, x + w, y + h };
        if (row == 0 && DrawRect_fn) DrawRect_fn(r, c);
        else if (row == 1 && DrawRect5_fn) DrawRect5_fn(r, c, c, c, c);
        else if (row == 2 && DrawRectXLU_fn) DrawRectXLU_fn(r, c, c, c, c);
    }
}

// se llama desde cada punto del juego donde se prueba el dibujo
static void AtPoint(int n) {
    if (n < 1 || n > 7) return;
    gPointCalls[n]++;
    if (gPointCalls[n] == 1 || gPointCalls[n] == 300 || gPointCalls[n] == 3000)
        Log("punto %d: %d llamadas", n, gPointCalls[n]);
    if (gHudW <= 0.0f || !DrawRect_fn) return;
    if (cfg.debugBox) DrawDebugMatrix(n);
    if (cfg.drawPoint == n && gHudLevel > 0 && gHudPlayer) DrawPoliceIcons(gHudPlayer, gHudW, gHudH, gHudLevel);
    FlushSprites();
}

// punto 1: despues de CHud::Draw
static void HudDraw_hook() {
    gHudLevel = 0; gHudPlayer = nullptr; gHudW = 0.0f; gHudH = 0.0f;
    if (FindPlayerPed_fn && gBase) {
        const uint8_t* player = (const uint8_t*)FindPlayerPed_fn(0);
        if (player) {
            uint32_t level = ReadWantedLevel(player);
            uint32_t now = GameNow();
            if (level == 0) {
                // lo que sabe la policia se borra al perder las estrellas (o si nunca llegaron a subir)
                bool any = gKnow.weapon || gKnow.vehicle || gKnow.attire || gKnow.appearance || !gZones.empty();
                if (any && (gPrevLevel > 0 || (int32_t)(now - gLastLearn) > 8000)) {
                    gKnow = Knowledge();
                    gZones.clear();
                }
            }
            gPrevLevel = (int)level;
            const int* rs = (const int*)(gBase + OFF_RSGLOBAL);
            float W = (float)rs[RSGLOBAL_WIDTH / 4];
            float H = (float)rs[RSGLOBAL_HEIGHT / 4];
            if (W >= 100.0f && H >= 100.0f && W <= 10000.0f && H <= 10000.0f) {
                gHudW = W; gHudH = H; gHudLevel = level; gHudPlayer = player;
            }
        }
    }
    HudDraw_orig();
    AtPoint(1);
}

#define POINT_HOOK(NAME, N) \
    static VoidVoid_t NAME##_orig = nullptr; \
    static void NAME##_hook() { NAME##_orig(); AtPoint(N); }
POINT_HOOK(HudRadar, 2)        // despues de CHud::DrawRadar
POINT_HOOK(HudAfterFade, 3)    // despues de CHud::DrawAfterFade
POINT_HOOK(FontBuffer, 4)      // despues de CFont::RenderFontBuffer
POINT_HOOK(Render2d, 5)        // despues de Render2dStuff
POINT_HOOK(Render2dAfter, 7)   // despues de Render2dStuffAfterFade

// punto 6: dentro del radar; aqui tambien se pinta la zona de busqueda (radar y mapa grande)
typedef void (*GangOverlay_t)(bool);
static GangOverlay_t GangOverlay_orig = nullptr;
static void GangOverlay_hook(bool inMenu) {
    GangOverlay_orig(inMenu);
    DrawSearchZones(inMenu);
    if (!inMenu) AtPoint(6);
}

// ---------- carga ----------
static void HookFn(const char* name, void* target, void* repl, void** orig) {
    if (!target) return;
    bool ok = aml->Hook(target, repl, orig);
    Log("hook %s %s", name, ok ? "aplicado" : "FALLO");
}

ON_MOD_PRELOAD() {
    gCfgDir = aml->GetConfigPath();
    std::string logPath = gCfgDir + "/SAAI64.log";
    gLog = fopen(logPath.c_str(), "w");
    Log("SAAI64 v0.6 (zona por barrios con el dibujo del juego + prueba de dibujo en 7 puntos)");

    LoadConfig();
    Log("config: Enabled=%d RequireWitness=%d CallDelayMs=%d MaxCallers=%d WitnessRadius=%.1f CopRadius=%.1f SightArc=%.2f LineOfSight=%d",
        cfg.enabled, cfg.requireWitness, cfg.callDelayMs, cfg.maxCallers, cfg.witnessRadius, cfg.copRadius,
        cfg.sightArc, cfg.lineOfSight);
    Log("config: VehicleWitnesses=%d WitnessFlee=%d CallSafeDist=%.1f MaxFleeMs=%d TalkMs=%d PhoneAnim=%d ReportCarTheft=%d",
        cfg.vehicleWitnesses, cfg.witnessFlee, cfg.callSafeDist, cfg.maxFleeMs, cfg.talkMs, cfg.phoneAnim, cfg.reportCarTheft);
    Log("config: iconos=%d Size=%.3f Right=%.3f Top=%.3f Gap=%.3f | zona=%d Radius=%.0f Alpha=%d RadarFit=%.2f",
        cfg.icons, cfg.iconSize, cfg.iconRight, cfg.iconTop, cfg.iconGap,
        cfg.searchZone, cfg.searchRadius, cfg.searchAlpha, cfg.radarFit);
    Log("config: DrawMode=%d DebugBox=%d DrawPoint=%d", cfg.drawMode, cfg.debugBox, cfg.drawPoint);

    gBase = aml->GetLib("libGTASA.so");
    gHandle = aml->GetLibHandle("libGTASA.so");
    Log("libGTASA base=0x%llx handle=%p", (unsigned long long)gBase, gHandle);
    if (!gBase) { Log("ERROR: no se encontro libGTASA.so"); return; }

    uintptr_t t = gHandle ? aml->GetSym(gHandle, "_ZN6CTimer22m_snTimeInMillisecondsE") : 0;
    gTimer = (volatile uint32_t*)(t ? t : gBase + OFF_TIMER_MS);

    GetZoneInfo_fn = (GetZoneInfo_t)FindFn("CTheZones::GetZoneInfo",
        "_ZN10CTheZones11GetZoneInfoEPK7CVectorPP5CZone", OFF_GETZONEINFO);
    FindPlayerPed_fn = (FindPlayerPed_t)FindFn("FindPlayerPed",
        "_Z13FindPlayerPedi", OFF_FINDPLAYERPED);
    CanSeeEntity_fn = (CanSeeEntity_t)FindFn("CPed::CanSeeEntity",
        "_ZN4CPed12CanSeeEntityEP7CEntityf", OFF_CANSEEENTITY);
    LineOfSight_fn = (LineOfSight_t)FindFn("CWorld::GetIsLineOfSightClear",
        "_ZN6CWorld21GetIsLineOfSightClearERK7CVectorS2_bbbbbbb", OFF_LINEOFSIGHT);
    TaskNew_fn = (TaskNew_t)FindFn("CTask::operator new",
        "_ZN5CTasknwEm", OFF_TASK_NEW);
    PhoneCtor_fn = (PhoneCtor_t)FindFn("CTaskComplexUseMobilePhone::ctor",
        "_ZN26CTaskComplexUseMobilePhoneC2Ei", OFF_PHONE_CTOR);
    FleeCtor_fn = (FleeCtor_t)FindFn("CTaskComplexSmartFleeEntity::ctor",
        "_ZN27CTaskComplexSmartFleeEntityC2EP7CEntitybfiif", OFF_FLEE_CTOR);
    AddTaskTemp_fn = (AddTask_t)FindFn("CPedIntelligence::AddTaskEventResponseTemp",
        "_ZN16CPedIntelligence24AddTaskEventResponseTempEP5CTaskb", OFF_ADDTASK_TEMP);
    DrawRect_fn = (DrawRect_t)FindFn("CSprite2d::DrawRect",
        "_ZN9CSprite28DrawRectERK5CRectRK5CRGBA", OFF_DRAWRECT);
    DrawRect5_fn = (DrawRect5_t)FindFn("CSprite2d::DrawRect(4 colores)",
        "_ZN9CSprite28DrawRectERK5CRectRK5CRGBAS5_S5_S5_", OFF_DRAWRECT5);
    DrawRectXLU_fn = (DrawRect5_t)FindFn("CSprite2d::DrawRectXLU",
        "_ZN9CSprite211DrawRectXLUERK5CRectRK5CRGBAS5_S5_S5_", OFF_DRAWRECTXLU);
    VBEmpty_fn = (VoidBool_t)FindFn("CSprite2d::IsVertexBufferEmpty",
        "_ZN9CSprite220IsVertexBufferEmptyEv", OFF_VB_EMPTY);
    VBRender_fn = (VoidVoid_t)FindFn("CSprite2d::RenderVertexBuffer",
        "_ZN9CSprite218RenderVertexBufferEv", OFF_VB_RENDER);
    DrawAreaOnRadar_fn = (DrawArea_t)FindFn("CRadar::DrawAreaOnRadar",
        "_ZN6CRadar15DrawAreaOnRadarERK5CRectRK5CRGBAb", OFF_DRAWAREA);
    RadarW2R_fn = (RadarXform_t)FindFn("CRadar::TransformRealWorldPointToRadarSpace",
        "_ZN6CRadar35TransformRealWorldPointToRadarSpaceER9CVector2DRKS0_", OFF_RADAR_W2R);
    RadarR2S_fn = (RadarXform_t)FindFn("CRadar::TransformRadarPointToScreenSpace",
        "_ZN6CRadar32TransformRadarPointToScreenSpaceER9CVector2DRKS0_", OFF_RADAR_R2S);
    RequestModel_fn = (RequestModel_t)FindFn("CStreaming::RequestModel",
        "_ZN10CStreaming12RequestModelEii", OFF_REQUESTMODEL);
    LoadAllModels_fn = (LoadAllModels_t)FindFn("CStreaming::LoadAllRequestedModels",
        "_ZN10CStreaming22LoadAllRequestedModelsEb", OFF_LOADALLMODELS);
    AddWeaponModel_fn = (WeaponModel_t)FindFn("CPed::AddWeaponModel",
        "_ZN4CPed14AddWeaponModelEi", OFF_ADDWEAPONMODEL);
    RemoveWeaponModel_fn = (WeaponModel_t)FindFn("CPed::RemoveWeaponModel",
        "_ZN4CPed17RemoveWeaponModelEi", OFF_REMOVEWEAPONMODEL);

    void* rc = FindFn("CWanted::RegisterCrime",
        "_ZN7CWanted13RegisterCrimeE10eCrimeTypeRK7CVectoryb", OFF_REGISTERCRIME);
    void* uf = FindFn("CWanted::UpdateEachFrame",
        "_ZN7CWanted15UpdateEachFrameEv", OFF_UPDATEEACHFRAME);
    void* hd = FindFn("CHud::Draw", "_ZN4CHud4DrawEv", OFF_HUD_DRAW);
    void* hr = FindFn("CHud::DrawRadar", "_ZN4CHud9DrawRadarEv", OFF_HUD_DRAWRADAR);
    void* haf = FindFn("CHud::DrawAfterFade", "_ZN4CHud13DrawAfterFadeEv", OFF_HUD_AFTERFADE);
    void* hfb = FindFn("CFont::RenderFontBuffer", "_ZN5CFont16RenderFontBufferEv", OFF_FONT_RENDER);
    void* hr2d = FindFn("Render2dStuff", "_Z12Render2dStuffv", OFF_RENDER2D);
    void* hr2da = FindFn("Render2dStuffAfterFade", "_Z22Render2dStuffAfterFadev", OFF_RENDER2D_AFTER);
    void* hgo = FindFn("CRadar::DrawRadarGangOverlay", "_ZN6CRadar20DrawRadarGangOverlayEb", OFF_GANGOVERLAY);

    HookFn("RegisterCrime", rc, (void*)RegisterCrime_hook, (void**)&RegisterCrime_orig);
    HookFn("UpdateEachFrame", uf, (void*)UpdateEachFrame_hook, (void**)&UpdateEachFrame_orig);
    HookFn("CHud::Draw", hd, (void*)HudDraw_hook, (void**)&HudDraw_orig);
    HookFn("CHud::DrawRadar", hr, (void*)HudRadar_hook, (void**)&HudRadar_orig);
    HookFn("CHud::DrawAfterFade", haf, (void*)HudAfterFade_hook, (void**)&HudAfterFade_orig);
    HookFn("CFont::RenderFontBuffer", hfb, (void*)FontBuffer_hook, (void**)&FontBuffer_orig);
    HookFn("Render2dStuff", hr2d, (void*)Render2d_hook, (void**)&Render2d_orig);
    HookFn("Render2dStuffAfterFade", hr2da, (void*)Render2dAfter_hook, (void**)&Render2dAfter_orig);
    HookFn("CRadar::DrawRadarGangOverlay", hgo, (void*)GangOverlay_hook, (void**)&GangOverlay_orig);
    Log("listo");
}
