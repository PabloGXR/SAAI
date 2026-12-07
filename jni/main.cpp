#include <mod/amlmod.h>
#include <stdio.h>
#include <stdarg.h>
#include <string.h>
#include <strings.h>
#include <stdlib.h>
#include <stdint.h>
#include <time.h>
#include <vector>
#include <string>
#include <android/log.h>

MYMOD(net.saai.saai64, SAAI64, 0.1, SAAI)

struct CVector { float x, y, z; };

static uintptr_t gBase = 0;
static void* gHandle = nullptr;
static FILE* gLog = nullptr;
static std::string gCfgDir;

static struct {
    int enabled = 1;
    int reportDelayMs = 4000;
    int logZones = 1;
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

static uint64_t NowMs() {
    timespec ts; clock_gettime(CLOCK_MONOTONIC, &ts);
    return (uint64_t)ts.tv_sec * 1000ULL + ts.tv_nsec / 1000000ULL;
}

static char* Trim(char* s) {
    while (*s == ' ' || *s == '\t') s++;
    char* e = s + strlen(s);
    while (e > s && (e[-1] == ' ' || e[-1] == '\t' || e[-1] == '\r' || e[-1] == '\n')) *--e = 0;
    return s;
}

static void LoadConfig() {
    std::string path = gCfgDir + "/SAAI64.ini";
    FILE* f = fopen(path.c_str(), "r");
    if (!f) {
        f = fopen(path.c_str(), "w");
        if (f) {
            fputs("[General]\nEnabled=1\n\n[Witness]\n; milisegundos que tarda el aviso a la policia (0 = comportamiento original)\nReportDelayMs=4000\nLogZones=1\n", f);
            fclose(f);
        }
        return;
    }
    char line[256];
    while (fgets(line, sizeof(line), f)) {
        char* eq = strchr(line, '=');
        if (!eq || line[0] == ';' || line[0] == '[') continue;
        *eq = 0;
        char* key = Trim(line);
        char* val = Trim(eq + 1);
        if (!strcasecmp(key, "Enabled")) cfg.enabled = atoi(val);
        else if (!strcasecmp(key, "ReportDelayMs")) cfg.reportDelayMs = atoi(val);
        else if (!strcasecmp(key, "LogZones")) cfg.logZones = atoi(val);
    }
    fclose(f);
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

// ---------- zonas ----------
typedef void* (*GetZoneInfo_t)(const CVector*, void**);
static GetZoneInfo_t GetZoneInfo_fn = nullptr;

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

// ---------- crimenes con retraso ----------
struct Pending {
    void* self; int type; CVector pos; uint64_t ped; bool flag; uint64_t due;
};
static std::vector<Pending> gPending;

typedef void (*RegisterCrime_t)(void*, int, const CVector&, uint64_t, bool);
static RegisterCrime_t RegisterCrime_orig = nullptr;

static void RegisterCrime_hook(void* self, int type, const CVector& pos, uint64_t ped, bool flag) {
    if (!cfg.enabled || cfg.reportDelayMs <= 0 || gPending.size() >= 32) {
        RegisterCrime_orig(self, type, pos, ped, flag);
        return;
    }
    char zone[9] = "";
    if (cfg.logZones) GetZoneLabel(pos, zone);
    Log("[crimen] tipo=%d pos=(%.1f, %.1f, %.1f) zona=%s ped=0x%llx -> aviso en %d ms",
        type, pos.x, pos.y, pos.z, zone, (unsigned long long)ped, cfg.reportDelayMs);
    gPending.push_back({ self, type, pos, ped, flag, NowMs() + (uint64_t)cfg.reportDelayMs });
}

typedef void (*UpdateEachFrame_t)(void*);
static UpdateEachFrame_t UpdateEachFrame_orig = nullptr;

static void UpdateEachFrame_hook(void* self) {
    UpdateEachFrame_orig(self);
    if (gPending.empty()) return;
    uint64_t now = NowMs();
    for (size_t i = 0; i < gPending.size();) {
        if (now >= gPending[i].due) {
            Pending p = gPending[i];
            gPending.erase(gPending.begin() + i);
            Log("[crimen] entregado a la policia tipo=%d", p.type);
            RegisterCrime_orig(p.self, p.type, p.pos, p.ped, p.flag);
        } else {
            ++i;
        }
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
    Log("SAAI64 v0.1 (diagnostico: crimenes con retraso + zonas)");

    LoadConfig();
    Log("config: Enabled=%d ReportDelayMs=%d LogZones=%d", cfg.enabled, cfg.reportDelayMs, cfg.logZones);

    gBase = aml->GetLib("libGTASA.so");
    gHandle = aml->GetLibHandle("libGTASA.so");
    Log("libGTASA base=0x%llx handle=%p", (unsigned long long)gBase, gHandle);
    if (!gBase) { Log("ERROR: no se encontro libGTASA.so"); return; }

    GetZoneInfo_fn = (GetZoneInfo_t)FindFn("CTheZones::GetZoneInfo",
        "_ZN10CTheZones11GetZoneInfoEPK7CVectorPP5CZone", 0x513034);

    void* rc = FindFn("CWanted::RegisterCrime",
        "_ZN7CWanted13RegisterCrimeE10eCrimeTypeRK7CVectoryb", 0x5057cc);
    void* uf = FindFn("CWanted::UpdateEachFrame",
        "_ZN7CWanted15UpdateEachFrameEv", 0x506de4);

    HookFn("RegisterCrime", rc, (void*)RegisterCrime_hook, (void**)&RegisterCrime_orig);
    HookFn("UpdateEachFrame", uf, (void*)UpdateEachFrame_hook, (void**)&UpdateEachFrame_orig);
    Log("listo");
}
