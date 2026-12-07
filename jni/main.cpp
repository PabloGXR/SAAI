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

MYMOD(net.saai.saai64, SAAI64, 0.3, SAAI)

struct CVector { float x, y, z; };

// ---------- direcciones y campos (libGTASA.so 2.10 de 64 bits) ----------
static const uintptr_t OFF_PED_POOL_PTR    = 0xbc3bb8;  // CPools::ms_pPedPool
static const uintptr_t OFF_GETZONEINFO     = 0x513034;  // CTheZones::GetZoneInfo
static const uintptr_t OFF_REGISTERCRIME   = 0x5057cc;  // CWanted::RegisterCrime
static const uintptr_t OFF_UPDATEEACHFRAME = 0x506de4;  // CWanted::UpdateEachFrame
static const uintptr_t OFF_FINDPLAYERPED   = 0x4efae0;  // FindPlayerPed
static const uintptr_t OFF_CANSEEENTITY    = 0x595bb8;  // CPed::CanSeeEntity
static const uintptr_t OFF_LINEOFSIGHT     = 0x5075a4;  // CWorld::GetIsLineOfSightClear
static const uintptr_t OFF_TIMER_MS        = 0xbdc558;  // CTimer::m_snTimeInMilliseconds
static const uintptr_t OFF_BIGMESSAGE      = 0x51c574;  // CHud::SetBigMessage
static const uintptr_t OFF_TASK_NEW        = 0x5d7414;  // CTask::operator new
static const uintptr_t OFF_PHONE_CTOR      = 0x5f83e8;  // CTaskComplexUseMobilePhone::CTaskComplexUseMobilePhone(int)
static const uintptr_t OFF_ADDTASK_NONTEMP = 0x5bca60;  // CPedIntelligence::AddTaskEventResponseNonTemp

static const int PED_HEALTH    = 1708;  // float
static const int PED_TYPE      = 1824;  // int
static const int PLACEABLE_POS = 8;     // posicion simple
static const int PLACEABLE_MAT = 24;    // puntero a CMatrix
static const int MAT_POS       = 48;    // tx, ty, tz
static const int PEDTYPE_COP   = 6;
static const int PED_INTEL     = 1336;  // CPedIntelligence*
static const int PED_VEHICLE   = 1800;  // CVehicle*
static const int PHONE_TASK_SIZE = 48;  // sizeof(CTaskComplexUseMobilePhone)

static uintptr_t gBase = 0;
static void* gHandle = nullptr;
static FILE* gLog = nullptr;
static std::string gCfgDir;
static volatile uint32_t* gTimer = nullptr;

static struct {
    int enabled = 1;
    int requireWitness = 1;
    int callDelayMs = 4000;
    float witnessRadius = 25.0f;
    float copRadius = 40.0f;
    float sightArc = 2.4f;
    int lineOfSight = 1;
    int logZones = 1;
    int phoneAnim = 1;
    int screenMessages = 1;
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
    "Version=3\n"
    "Enabled=1\n"
    "\n"
    "[Witness]\n"
    "; 1 = sin testigos no hay denuncia | 0 = comportamiento original del juego\n"
    "RequireWitness=1\n"
    "; milisegundos que tarda el testigo en llamar a la policia\n"
    "CallDelayMs=4000\n"
    "; distancia maxima (metros) a la que un peaton te ve\n"
    "WitnessRadius=25\n"
    "; distancia maxima (metros) a la que un policia te ve\n"
    "CopRadius=40\n"
    "; campo de vision en radianes\n"
    "SightArc=2.4\n"
    "; 1 = las paredes bloquean la vista\n"
    "LineOfSight=1\n"
    "LogZones=1\n"
    "\n"
    "[Visual]\n"
    "; 1 = el testigo hace la animacion de hablar por telefono\n"
    "PhoneAnim=1\n"
    "; 1 = avisos en pantalla (testigo llamando, llamada completada, etc.)\n"
    "ScreenMessages=1\n";

static void LoadConfig() {
    std::string path = gCfgDir + "/SAAI64.ini";
    bool hasV2 = false;
    FILE* f = fopen(path.c_str(), "r");
    if (f) {
        char line[256];
        while (fgets(line, sizeof(line), f)) {
            char* eq = strchr(line, '=');
            if (!eq || line[0] == ';' || line[0] == '[') continue;
            *eq = 0;
            char* key = Trim(line);
            char* val = Trim(eq + 1);
            if (!strcasecmp(key, "Version")) hasV2 = (atoi(val) >= 3);
            else if (!strcasecmp(key, "Enabled")) cfg.enabled = atoi(val);
            else if (!strcasecmp(key, "RequireWitness")) cfg.requireWitness = atoi(val);
            else if (!strcasecmp(key, "CallDelayMs")) cfg.callDelayMs = atoi(val);
            else if (!strcasecmp(key, "WitnessRadius")) cfg.witnessRadius = (float)atof(val);
            else if (!strcasecmp(key, "CopRadius")) cfg.copRadius = (float)atof(val);
            else if (!strcasecmp(key, "SightArc")) cfg.sightArc = (float)atof(val);
            else if (!strcasecmp(key, "LineOfSight")) cfg.lineOfSight = atoi(val);
            else if (!strcasecmp(key, "LogZones")) cfg.logZones = atoi(val);
            else if (!strcasecmp(key, "PhoneAnim")) cfg.phoneAnim = atoi(val);
            else if (!strcasecmp(key, "ScreenMessages")) cfg.screenMessages = atoi(val);
        }
        fclose(f);
    }
    if (!hasV2) {
        // ini viejo o inexistente: se reescribe con los valores nuevos
        cfg.requireWitness = 1; cfg.callDelayMs = 4000; cfg.witnessRadius = 25.0f;
        cfg.copRadius = 40.0f; cfg.sightArc = 2.4f; cfg.lineOfSight = 1; cfg.logZones = 1;
        cfg.phoneAnim = 1; cfg.screenMessages = 1;
        FILE* w = fopen(path.c_str(), "w");
        if (w) { fputs(DEFAULT_INI, w); fclose(w); }
    }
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
static GetZoneInfo_t GetZoneInfo_fn = nullptr;
static FindPlayerPed_t FindPlayerPed_fn = nullptr;
static CanSeeEntity_t CanSeeEntity_fn = nullptr;
static LineOfSight_t LineOfSight_fn = nullptr;

typedef void (*BigMessage_t)(uint16_t*, uint16_t);
typedef void* (*TaskNew_t)(size_t);
typedef void (*PhoneCtor_t)(void*, int);
typedef void (*AddTask_t)(void*, void*, bool);
static BigMessage_t BigMessage_fn = nullptr;
static TaskNew_t TaskNew_fn = nullptr;
static PhoneCtor_t PhoneCtor_fn = nullptr;
static AddTask_t AddTaskNonTemp_fn = nullptr;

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

// ---------- avisos en pantalla ----------
static uint16_t gToastText[96];
static uint16_t gToastStyle = 5;
static uint32_t gToastUntil = 0;
static bool gToastActive = false;
static uint32_t gLastNoWitnessToast = 0;

// Texto sin acentos (la fuente del juego no los trae). style: 3 = centro, 5 = centro blanco
static void Toast(const char* msg, int ms, uint16_t style) {
    if (!cfg.screenMessages || !BigMessage_fn) return;
    size_t n = strlen(msg);
    if (n > 94) n = 94;
    for (size_t i = 0; i < n; i++) gToastText[i] = (uint8_t)msg[i];
    gToastText[n] = 0;
    gToastStyle = style;
    gToastUntil = GameNow() + (uint32_t)ms;
    gToastActive = true;
}

static void ToastTick() {
    if (!gToastActive) return;
    if ((int32_t)(GameNow() - gToastUntil) >= 0) { gToastActive = false; return; }
    BigMessage_fn(gToastText, gToastStyle);
}

// ---------- animacion de telefono del testigo ----------
static bool GivePhoneTask(uint8_t* ped, int durationMs) {
    if (!TaskNew_fn || !PhoneCtor_fn || !AddTaskNonTemp_fn) return false;
    uint8_t* intel = *(uint8_t**)(ped + PED_INTEL);
    if (!intel || *(uint8_t**)(intel + 0) != ped) return false;  // comprobacion de seguridad
    if (*(void**)(ped + PED_VEHICLE)) return false;               // no dentro de un vehiculo
    void* task = TaskNew_fn(PHONE_TASK_SIZE);
    if (!task) return false;
    PhoneCtor_fn(task, durationMs);
    AddTaskNonTemp_fn(intel, task, false);
    return true;
}

// ---------- llamadas de testigos y crimenes pendientes ----------
struct Call {
    uint32_t id;
    int idx;
    uint8_t flag;
    uint32_t due;
    bool dead;
};
static std::vector<Call> gCalls;
static uint32_t gNextCallId = 1;

struct Pending {
    void* self; int type; CVector pos; uint64_t ped; bool flag;
    uint32_t created;
    uint32_t calls[8];
    int nCalls;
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

static void RegisterCrime_hook(void* self, int type, const CVector& pos, uint64_t ped, bool flag) {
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

    if (copSees) {
        LogC("[crimen] tipo=%d zona=%s -> lo vio un POLICIA, aviso inmediato", type, zone);
        Toast("UN POLICIA TE VIO", 2500, 3);
        RegisterCrime_orig(self, type, pos, ped, flag);
        return;
    }
    if (nFound == 0) {
        if (cfg.requireWitness) {
            LogC("[crimen] tipo=%d zona=%s -> sin testigos, no se reporta", type, zone);
            if ((int32_t)(GameNow() - gLastNoWitnessToast) > 8000) {
                gLastNoWitnessToast = GameNow();
                Toast("NADIE TE VIO", 2000, 5);
            }
        } else {
            RegisterCrime_orig(self, type, pos, ped, flag);
        }
        return;
    }

    if (gPending.size() >= 32) gPending.erase(gPending.begin());
    Pending pd;
    pd.self = self; pd.type = type; pd.pos = pos; pd.ped = ped; pd.flag = flag;
    pd.created = GameNow(); pd.nCalls = 0;
    uint32_t now = GameNow();
    bool newCall = false;
    for (int k = 0; k < nFound; k++) {
        Call* c = nullptr;
        for (auto& e : gCalls)
            if (!e.dead && e.idx == found[k] && e.flag == foundFlag[k]) { c = &e; break; }
        if (!c) {
            Call nc; nc.id = gNextCallId++; nc.idx = found[k]; nc.flag = foundFlag[k];
            nc.due = now + (uint32_t)cfg.callDelayMs; nc.dead = false;
            gCalls.push_back(nc);
            c = &gCalls.back();
            LogC("[testigo] peaton #%d a %.1f m empieza a llamar (en %d ms)", found[k], foundDist[k], cfg.callDelayMs);
            bool ph = cfg.phoneAnim && GivePhoneTask(storage + (size_t)found[k] * gElemSize, cfg.callDelayMs);
            LogC("[testigo] animacion de telefono: %s", ph ? "si" : "no");
            newCall = true;
        }
        pd.calls[pd.nCalls++] = c->id;
    }
    if (newCall) Toast("UN TESTIGO LLAMA A LA POLICIA", 3000, 5);
    LogC("[crimen] tipo=%d zona=%s -> %d testigo(s)", type, zone, nFound);
    gPending.push_back(pd);
}

typedef void (*UpdateEachFrame_t)(void*);
static UpdateEachFrame_t UpdateEachFrame_orig = nullptr;

static void UpdateEachFrame_hook(void* self) {
    UpdateEachFrame_orig(self);
    ToastTick();
    if (gPending.empty()) { if (!gCalls.empty()) gCalls.clear(); return; }

    uint8_t *storage = nullptr, *flags = nullptr; int size = 0;
    bool poolOk = gElemSize && GetPedPool(&storage, &flags, &size);
    uint32_t now = GameNow();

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
            if (!poolOk || !CallValid(*c, storage, flags, size)) {
                c->dead = true;
                LogC("[testigo] peaton #%d ya no puede llamar (muerto o desaparecido)", c->idx);
                continue;
            }
            alive++;
            if ((int32_t)(now - c->due) >= 0) deliver = true;
        }
        if (deliver) {
            gPending.erase(gPending.begin() + i);
            LogC("[crimen] tipo=%d -> la llamada llego a la policia", p.type);
            Toast("LLAMADA COMPLETADA - LA POLICIA TE BUSCA", 3500, 3);
            RegisterCrime_orig(p.self, p.type, p.pos, p.ped, p.flag);
        } else if (alive == 0) {
            gPending.erase(gPending.begin() + i);
            LogC("[crimen] tipo=%d -> todos los testigos eliminados, no se reporta", p.type);
            Toast("TESTIGO ELIMINADO - NO HAY DENUNCIA", 3000, 5);
        } else {
            ++i;
        }
    }

    // limpiar llamadas que ya no usa ningun crimen pendiente
    for (size_t c = 0; c < gCalls.size();) {
        bool used = false;
        for (auto& p : gPending)
            for (int k = 0; k < p.nCalls; k++)
                if (p.calls[k] == gCalls[c].id) used = true;
        if (!used) gCalls.erase(gCalls.begin() + c); else ++c;
    }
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
    Log("SAAI64 v0.3 (testigos con telefono y avisos en pantalla)");

    LoadConfig();
    Log("config: Enabled=%d RequireWitness=%d CallDelayMs=%d WitnessRadius=%.1f CopRadius=%.1f SightArc=%.2f LineOfSight=%d PhoneAnim=%d ScreenMessages=%d",
        cfg.enabled, cfg.requireWitness, cfg.callDelayMs, cfg.witnessRadius, cfg.copRadius, cfg.sightArc, cfg.lineOfSight,
        cfg.phoneAnim, cfg.screenMessages);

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

    BigMessage_fn = (BigMessage_t)FindFn("CHud::SetBigMessage",
        "_ZN4CHud13SetBigMessageEPtt", OFF_BIGMESSAGE);
    TaskNew_fn = (TaskNew_t)FindFn("CTask::operator new",
        "_ZN5CTasknwEm", OFF_TASK_NEW);
    PhoneCtor_fn = (PhoneCtor_t)FindFn("CTaskComplexUseMobilePhone::ctor",
        "_ZN28CTaskComplexUseMobilePhoneC2Ei", OFF_PHONE_CTOR);
    AddTaskNonTemp_fn = (AddTask_t)FindFn("CPedIntelligence::AddTaskEventResponseNonTemp",
        "_ZN16CPedIntelligence26AddTaskEventResponseNonTempEP5CTaskb", OFF_ADDTASK_NONTEMP);

    void* rc = FindFn("CWanted::RegisterCrime",
        "_ZN7CWanted13RegisterCrimeE10eCrimeTypeRK7CVectoryb", OFF_REGISTERCRIME);
    void* uf = FindFn("CWanted::UpdateEachFrame",
        "_ZN7CWanted15UpdateEachFrameEv", OFF_UPDATEEACHFRAME);

    HookFn("RegisterCrime", rc, (void*)RegisterCrime_hook, (void**)&RegisterCrime_orig);
    HookFn("UpdateEachFrame", uf, (void*)UpdateEachFrame_hook, (void**)&UpdateEachFrame_orig);
    Log("listo");
}
