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

MYMOD(net.saai.saai64, SAAI64, 1.0, SAAI)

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
static const uintptr_t OFF_SETWANTED        = 0x505d2c;  // CWanted::SetWantedLevel
static const uintptr_t OFF_SETWANTED_NODROP = 0x505eb4;  // CWanted::SetWantedLevelNoDrop
static const uintptr_t OFF_CALCSCREEN       = 0x6e9df8;  // CSprite::CalcScreenCoors
static const uintptr_t OFF_SETLOOKFLAG      = 0x597310;  // CPed::SetLookFlag(CEntity*, bool, bool)
static const uintptr_t OFF_SETLOOKTIMER     = 0x59dc80;  // CPed::SetLookTimer
static const uintptr_t OFF_REGISTERCRIME_IMM = 0x505b90; // CWanted::RegisterCrime_Immediately
static const uintptr_t OFF_GENCAR           = 0x3bf388;  // CCarCtrl::GenerateOneEmergencyServicesCar
static const uintptr_t OFF_AIMTASK          = 0x632e5c;  // CTaskComplexGoToPointAiming ctor
static const uintptr_t OFF_STANDTASK        = 0x5ef660;  // CTaskSimpleStandStill ctor
static const uintptr_t OFF_LIGHTS           = 0x6d5cf8;  // CPointLights::GenerateLightsAffectingObject
static const uintptr_t OFF_CLOCK_HOURS      = 0xbbbc1a;  // CClock::ms_nGameClockHours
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
static const int PED_LOCKON = 2272;        // CPed::m_pEntLockOnTarget (a quien apunta)
static const int WANTED_BACKOFF = 30;     // CWanted: byte con banderas (bit 0 = la policia se retira)
static const int WANTED_STARS = 44;       // CWanted::m_WantedLevel (estrellas); en +0 estan los puntos de caos
static const int PLACEABLE_POS   = 8;
static const int PLACEABLE_MAT   = 24;
static const int MAT_POS         = 48;
static const int PEDTYPE_COP     = 6;
static const int PHONE_TASK_SIZE = 48;    // sizeof(CTaskComplexUseMobilePhone)
static const int ENT_MODEL       = 50;    // CEntity::m_nModelIndex
static const int VEH_DRIVER      = 1440;  // CVehicle::pDriver
static const int VEH_LASTDAMAGE  = 1688;  // CVehicle::pLastDamageEntity
static const int AIM_TASK_SIZE   = 80;    // sizeof(CTaskComplexGoToPointAiming)
static const int STAND_TASK_SIZE = 40;    // sizeof(CTaskSimpleStandStill)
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
    int debugBox = 0;
    int drawPoint = 1;
    int suspicion = 1;
    int arrows = 1;
    int search = 1;
    int escalateMs = 4000;
    int hideMs = 10000;
    int loseMs = 20000;
    int memoryMs = 120000;
    float arrowRadius = 70.0f;
    float hearRadius = 10.0f;
    int searchWalk = 1;
    int reportMinMs = 2000;
    int reportMaxMs = 3000;
    int vehChance = 20;
    int footChance = 50;
    int investigate = 1;
    int investMs = 90000;
    int patrols = 2;
    int response = 1;
    float zoneGrow = 70.0f;
    int extraPatrols = 1;
    int extraPatrolMs = 30000;
    int night = 1;
    float darkThreshold = 0.15f;
    float darkFactor = 0.45f;
    int darkMissPercent = 10;
    int zoneMinMs = 600000;
    int zonePerStarMs = 300000;
    int call1Percent = 20;
    int call2Percent = 10;
    int callRollMs = 4000;
    int discover = 1;
    float discoverRadius = 30.0f;
    int sceneCandMs = 60000;
    int hitCar = 1;
    int hitCarMin = 30;
    int hitCarMax = 45;
    int stayStarMs = 120000;
    int shots = 1;
    float shotHearRadius = 45.0f;
    float shotCopRadius = 90.0f;
    int saveState = 1;
    int hookImm = 1;
    int scene = 1;
    int sceneHoldMs = 40000;
    int arrowLOS = 1;
    int panicFlee = 1;
    float panicRadius = 40.0f;
    int fleeTimeMs = 20000;
    float witnessRadius = 25.0f;
    float copRadius = 60.0f;
    float sightArc = 2.4f;
    int lineOfSight = 1;
    int logZones = 1;
    int phoneAnim = 1;
    int icons = 1;
    float iconSize = 0.040f;   // diametro, fraccion de la altura de pantalla
    float iconRight = 0.957f;  // borde derecho, fraccion del ancho
    float iconTop = 0.335f;    // borde superior, fraccion del alto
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
    "Version=12\n"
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
    "CopRadius=60\n"
    "; campo de vision en radianes\n"
    "SightArc=2.4\n"
    "; 1 = las paredes bloquean la vista\n"
    "LineOfSight=1\n"
    "; 1 = los que van dentro de un vehiculo tambien pueden ser testigos\n"
    "VehicleWitnesses=0\n"
    "; 1 = los testigos huyen de ti\n"
    "WitnessFlee=1\n"
    "; 1 = todos los civiles cerca de un crimen salen corriendo, hayan visto o no\n"
    "PanicFlee=1\n"
    "; distancia (metros) a la que los civiles entran en panico\n"
    "PanicRadius=40\n"
    "; milisegundos que corren huyendo\n"
    "FleeTimeMs=20000\n"
    "; probabilidad (%) de que llame UNA persona cuando hay testigos\n"
    "CallOnePercent=20\n"
    "; probabilidad (%) de que llamen DOS personas\n"
    "CallTwoPercent=10\n"
    "; milisegundos entre una tirada y otra\n"
    "CallRollMs=4000\n"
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
    "Top=0.335\n"
    "; separacion entre iconos (fraccion de la altura)\n"
    "Gap=0.008\n"
    "; modo de dibujo: 1 = normal | 2 = alternativo | 3 = alternativo con transparencia\n"
    "DrawMode=1\n"
    "; 1 = dibuja arriba cuadros de colores de prueba (columnas 1, 2 y 6)\n"
    "DebugBox=0\n"
    "; punto donde se dibujan los iconos: 1 = despues del HUD (recomendado) | 2 = junto al radar | 6 = dentro del radar\n"
    "DrawPoint=1\n"
    "\n"
    "[Police]\n"
    "; 1 = la policia reacciona a lo sospechoso (arma larga, apuntar, etc.) y te mira\n"
    "Suspicion=1\n"
    "; milisegundos apuntando a alguien delante de un policia antes de que te busquen\n"
    "EscalateMs=4000\n"
    "; 1 = flechas sobre la cabeza de policias alertas y de testigos que llaman\n"
    "Arrows=1\n"
    "; distancia (metros) a la que se ven las flechas de los policias que te buscan\n"
    "ArrowRadius=70\n"
    "; 1 = la policia no sabe donde estas mientras ningun policia te vea\n"
    "Search=1\n"
    "; milisegundos sin que te vea un policia para que pierdan tu ubicacion\n"
    "HideMs=10000\n"
    "; milisegundos fuera de la zona de busqueda (sin ser visto) para que te quiten las estrellas\n"
    "LoseMs=20000\n"
    "; milisegundos que se recuerda tu descripcion despues de escapar (si vuelves a la zona te pueden reconocer)\n"
    "MemoryMs=120000\n"
    "; distancia (metros) a la que un policia te nota aunque haya una pared\n"
    "HearRadius=10\n"
    "; 1 = las flechas no se ven a traves de las paredes\n"
    "ArrowLOS=1\n"
    "; 1 = al perderte los policias a pie buscan caminando y apuntando\n"
    "SearchWalk=1\n"
    "; tiempo (ms) que tarda un policia en reportar tu ubicacion por radio (minimo y maximo)\n"
    "ReportMinMs=2000\n"
    "ReportMaxMs=3000\n"
    "; probabilidad (%) de que te reconozcan solo por la cara si vas en un vehiculo que no conocen\n"
    "VehicleChance=20\n"
    "; probabilidad (%) de que te reconozca si cambiaste de ropa\n"
    "FootChance=50\n"
    "; 1 = tras una llamada primero investigan (zona azul) y solo te buscan si te ven\n"
    "Investigate=1\n"
    "; milisegundos que dura la investigacion\n"
    "InvestMs=90000\n"
    "; patrullas que llegan a verificar la llamada\n"
    "Patrols=2\n"
    "; 1 = la central envia patrullas (si te da problemas ponlo en 0)\n"
    "Response=1\n"
    "; metros que crece la zona por cada estrella\n"
    "ZoneGrow=70\n"
    "; 1 = mas patrullas en la zona mientras te buscan\n"
    "ExtraPatrols=1\n"
    "; cada cuantos milisegundos llega otra patrulla\n"
    "ExtraPatrolMs=30000\n"
    "; 1 = de noche los policias ven menos en zonas sin luz\n"
    "NightMode=1\n"
    "; luz por debajo de la cual se considera oscuro\n"
    "DarkThreshold=0.15\n"
    "; probabilidad (%) de que un policia NO te vea de noche en zonas sin luz\n"
    "DarkMissPercent=10\n"
    "; 1 = la policia se queda un rato en la escena del crimen\n"
    "Scene=1\n"
    "SceneHoldMs=40000\n"
    "; 1 = un civil que llega y ve un muerto o una explosion (o escucha disparos) llama a la policia sin darte estrellas\n"
    "Discover=1\n"
    "; distancia (metros) a la que un civil encuentra la escena\n"
    "DiscoverRadius=30\n"
    "; milisegundos que una escena espera a que llegue alguien\n"
    "SceneCandMs=60000\n"
    "; 1 = al chocar con vehiculos de civiles pueden llamar a la policia\n"
    "HitCar=1\n"
    "; probabilidad (%) minima y maxima de que el conductor llame\n"
    "HitCarMin=30\n"
    "HitCarMax=45\n"
    "; milisegundos en la escena del crimen para que te den una estrella con tus caracteristicas\n"
    "StayStarMs=120000\n"
    "; 1 = los disparos se escuchan (policias y civiles)\n"
    "Shots=1\n"
    "; distancia (metros) a la que los civiles escuchan un disparo\n"
    "ShotHearRadius=45\n"
    "; distancia (metros) a la que los policias escuchan un disparo\n"
    "ShotCopRadius=90\n"
    "; 1 = se guarda lo que la policia sabe de ti al salir del juego\n"
    "SaveState=1\n"
    "; 1 = los crimenes inmediatos (como matar a un policia) tambien pasan por los testigos\n"
    "HookImmediate=1\n"    "\n"
    "[SearchZone]\n"
    "; 1 = zona de busqueda en rojo en el radar\n"
    "Enabled=1\n"
    "; radio de la zona (metros)\n"
    "Radius=180\n"
    "; opacidad de la zona (0 a 255)\n"
    "Alpha=90\n"
    "; minutos minimos (en milisegundos) que la zona sigue en rojo buscandote (aunque te vayas lejos)\n"
    "ZoneMinMs=600000\n"
    "; milisegundos extra por cada estrella por encima de la primera\n"
    "ZonePerStarMs=300000\n"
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
            if (!strcasecmp(key, "Version")) current = (atoi(val) >= 12);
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
            else if (!strcasecmp(key, "Suspicion")) cfg.suspicion = atoi(val);
            else if (!strcasecmp(key, "EscalateMs")) cfg.escalateMs = atoi(val);
            else if (!strcasecmp(key, "Arrows")) cfg.arrows = atoi(val);
            else if (!strcasecmp(key, "ArrowRadius")) cfg.arrowRadius = (float)atof(val);
            else if (!strcasecmp(key, "Search")) cfg.search = atoi(val);
            else if (!strcasecmp(key, "HideMs")) cfg.hideMs = atoi(val);
            else if (!strcasecmp(key, "LoseMs")) cfg.loseMs = atoi(val);
            else if (!strcasecmp(key, "MemoryMs")) cfg.memoryMs = atoi(val);
            else if (!strcasecmp(key, "HearRadius")) cfg.hearRadius = (float)atof(val);
            else if (!strcasecmp(key, "ArrowLOS")) cfg.arrowLOS = atoi(val);
            else if (!strcasecmp(key, "SearchWalk")) cfg.searchWalk = atoi(val);
            else if (!strcasecmp(key, "ReportMinMs")) cfg.reportMinMs = atoi(val);
            else if (!strcasecmp(key, "ReportMaxMs")) cfg.reportMaxMs = atoi(val);
            else if (!strcasecmp(key, "VehicleChance")) cfg.vehChance = atoi(val);
            else if (!strcasecmp(key, "FootChance")) cfg.footChance = atoi(val);
            else if (!strcasecmp(key, "Investigate")) cfg.investigate = atoi(val);
            else if (!strcasecmp(key, "InvestMs")) cfg.investMs = atoi(val);
            else if (!strcasecmp(key, "Patrols")) cfg.patrols = atoi(val);
            else if (!strcasecmp(key, "Response")) cfg.response = atoi(val);
            else if (!strcasecmp(key, "ZoneGrow")) cfg.zoneGrow = (float)atof(val);
            else if (!strcasecmp(key, "ExtraPatrols")) cfg.extraPatrols = atoi(val);
            else if (!strcasecmp(key, "ExtraPatrolMs")) cfg.extraPatrolMs = atoi(val);
            else if (!strcasecmp(key, "NightMode")) cfg.night = atoi(val);
            else if (!strcasecmp(key, "DarkThreshold")) cfg.darkThreshold = (float)atof(val);
            else if (!strcasecmp(key, "DarkMissPercent")) cfg.darkMissPercent = atoi(val);
            else if (!strcasecmp(key, "ZoneMinMs")) cfg.zoneMinMs = atoi(val);
            else if (!strcasecmp(key, "ZonePerStarMs")) cfg.zonePerStarMs = atoi(val);
            else if (!strcasecmp(key, "CallOnePercent")) cfg.call1Percent = atoi(val);
            else if (!strcasecmp(key, "CallTwoPercent")) cfg.call2Percent = atoi(val);
            else if (!strcasecmp(key, "CallRollMs")) cfg.callRollMs = atoi(val);
            else if (!strcasecmp(key, "Discover")) cfg.discover = atoi(val);
            else if (!strcasecmp(key, "DiscoverRadius")) cfg.discoverRadius = (float)atof(val);
            else if (!strcasecmp(key, "SceneCandMs")) cfg.sceneCandMs = atoi(val);
            else if (!strcasecmp(key, "HitCar")) cfg.hitCar = atoi(val);
            else if (!strcasecmp(key, "HitCarMin")) cfg.hitCarMin = atoi(val);
            else if (!strcasecmp(key, "HitCarMax")) cfg.hitCarMax = atoi(val);
            else if (!strcasecmp(key, "StayStarMs")) cfg.stayStarMs = atoi(val);
            else if (!strcasecmp(key, "Shots")) cfg.shots = atoi(val);
            else if (!strcasecmp(key, "ShotHearRadius")) cfg.shotHearRadius = (float)atof(val);
            else if (!strcasecmp(key, "ShotCopRadius")) cfg.shotCopRadius = (float)atof(val);
            else if (!strcasecmp(key, "SaveState")) cfg.saveState = atoi(val);
            else if (!strcasecmp(key, "HookImmediate")) cfg.hookImm = atoi(val);
            else if (!strcasecmp(key, "Scene")) cfg.scene = atoi(val);
            else if (!strcasecmp(key, "SceneHoldMs")) cfg.sceneHoldMs = atoi(val);
            else if (!strcasecmp(key, "PanicFlee")) cfg.panicFlee = atoi(val);
            else if (!strcasecmp(key, "PanicRadius")) cfg.panicRadius = (float)atof(val);
            else if (!strcasecmp(key, "FleeTimeMs")) cfg.fleeTimeMs = atoi(val);
        }
        fclose(f);
    }
    if (!current) {
        // ini viejo o inexistente: se reescribe con los valores nuevos
        cfg.requireWitness = 1; cfg.callDelayMs = 4000; cfg.maxCallers = 2;
        cfg.witnessRadius = 25.0f; cfg.copRadius = 60.0f; cfg.sightArc = 2.4f;
        cfg.lineOfSight = 1; cfg.logZones = 1; cfg.phoneAnim = 1; cfg.icons = 1;
        cfg.vehicleWitnesses = 0; cfg.witnessFlee = 1; cfg.callSafeDist = 22.0f;
        cfg.maxFleeMs = 12000; cfg.talkMs = 3000; cfg.reportCarTheft = 1;
        cfg.iconSize = 0.040f; cfg.iconRight = 0.957f; cfg.iconTop = 0.335f; cfg.iconGap = 0.008f;
        cfg.searchZone = 1; cfg.searchRadius = 180.0f; cfg.searchAlpha = 90; cfg.radarFit = 1.0f;
        cfg.drawMode = 1; cfg.debugBox = 0; cfg.drawPoint = 1;
        cfg.suspicion = 1; cfg.arrows = 1; cfg.search = 1; cfg.escalateMs = 4000;
        cfg.hideMs = 10000; cfg.loseMs = 20000; cfg.memoryMs = 120000; cfg.arrowRadius = 70.0f;
        cfg.hearRadius = 10.0f; cfg.searchWalk = 1; cfg.reportMinMs = 2000; cfg.reportMaxMs = 3000;
        cfg.vehChance = 20; cfg.footChance = 50; cfg.investigate = 1; cfg.investMs = 90000; cfg.patrols = 2;
        cfg.response = 1; cfg.zoneGrow = 70.0f; cfg.extraPatrols = 1; cfg.extraPatrolMs = 30000;
        cfg.night = 1; cfg.darkThreshold = 0.15f; cfg.darkMissPercent = 10; cfg.zoneMinMs = 600000; cfg.zonePerStarMs = 300000; cfg.scene = 1; cfg.sceneHoldMs = 40000;
        cfg.arrowLOS = 1; cfg.panicFlee = 1; cfg.panicRadius = 40.0f; cfg.fleeTimeMs = 20000;
        cfg.call1Percent = 20; cfg.call2Percent = 10; cfg.callRollMs = 4000; cfg.discover = 1; cfg.discoverRadius = 30.0f;
        cfg.sceneCandMs = 60000; cfg.hitCar = 1; cfg.hitCarMin = 30; cfg.hitCarMax = 45; cfg.stayStarMs = 120000;
        cfg.shots = 1; cfg.shotHearRadius = 45.0f; cfg.shotCopRadius = 90.0f; cfg.saveState = 1; cfg.hookImm = 1;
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
typedef void (*SetWanted_t)(void*, int);
typedef bool (*CalcScreen_t)(const CVector&, CVector*, float*, float*, bool, bool);
typedef void (*SetLookFlag_t)(void*, void*, bool, bool);
typedef void (*SetLookTimer_t)(void*, uint32_t);
typedef void (*GenCar_t)(unsigned, CVector);
typedef void (*AimCtor_t)(void*, int, const CVector&, void*, CVector, float, float);
typedef void (*StandCtor_t)(void*, int, bool, bool, float);
typedef float (*Lights_t)(const CVector*, float*, void*);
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
static SetWanted_t SetWanted_fn = nullptr;
static SetWanted_t SetWantedNoDrop_fn = nullptr;
static CalcScreen_t CalcScreen_fn = nullptr;
static SetLookFlag_t SetLookFlag_fn = nullptr;
static SetLookTimer_t SetLookTimer_fn = nullptr;
static GenCar_t GenCar_fn = nullptr;
static AimCtor_t AimCtor_fn = nullptr;
static StandCtor_t StandCtor_fn = nullptr;
static Lights_t Lights_fn = nullptr;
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
    uint16_t vehModel;
    bool clothesOk;
    uint32_t attireKey;
    uint32_t appKey;
};

struct Knowledge {
    bool weapon = false;
    bool vehicle = false;  void* vehPtr = nullptr;  uint16_t vehModel = 0;
    bool attire = false;   uint32_t attireKey = 0;
    bool appearance = false; uint32_t appKey = 0;
};
static Knowledge gKnow;

static bool gStateDirty = false;
static void MarkState() { gStateDirty = true; }

// el vehiculo actual es el que la policia conoce (por puntero, o por modelo si se recupero de una sesion anterior)
static bool VehMatchesKnown(const Knowledge& k, const uint8_t* player) {
    if (!PedInVehicle(player) || !k.vehicle) return false;
    const uint8_t* v = *(const uint8_t* const*)(player + PED_VEHICLE);
    if (k.vehPtr) return (const void*)v == k.vehPtr;
    uint16_t m = v ? *(const uint16_t*)(v + ENT_MODEL) : 0;
    return k.vehModel && m == k.vehModel;
}
static uint32_t gLastLearn = 0;
static void* gWantedPtr = nullptr;
static CVector gLastKnown = { 0, 0, 0 };   // ultima posicion que la policia sabe de ti

// zonas de busqueda: el rectangulo del barrio donde te vieron (se guardan los ultimos 3)
struct ZoneRect { float x1, y1, x2, y2; char label[9]; };
static std::vector<ZoneRect> gZones;
static uint32_t gZoneUntil = 0;   // hasta cuando sigue la zona de busqueda (aunque ya no tengas estrellas)
static uint32_t gZoneLevel = 1;   // mayor nivel alcanzado en esta busqueda

// minimo 10 minutos; cuanto mas grave el delito, mas dura
static uint32_t ZoneDurationMs(uint32_t level) {
    return (uint32_t)cfg.zoneMinMs + (level > 1 ? (level - 1) * (uint32_t)cfg.zonePerStarMs : 0u);
}

// rectangulo del barrio donde esta el punto (o un cuadrado si el juego no lo da)
static bool MakeZoneRect(float x, float y, float z, ZoneRect& out) {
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
    out.x1 = x1; out.y1 = y1; out.x2 = x2; out.y2 = y2;
    memcpy(out.label, label, 9);
    return ok;
}

static void AddZoneTo(std::vector<ZoneRect>& zs, float x, float y, float z, const char* tag) {
    ZoneRect nz;
    bool ok = MakeZoneRect(x, y, z, nz);
    for (size_t i = 0; i < zs.size(); i++) {
        if (fabsf(zs[i].x1 - nz.x1) < 1.0f && fabsf(zs[i].y1 - nz.y1) < 1.0f &&
            fabsf(zs[i].x2 - nz.x2) < 1.0f && fabsf(zs[i].y2 - nz.y2) < 1.0f) {
            ZoneRect zr = zs[i];
            zs.erase(zs.begin() + i);
            zs.insert(zs.begin(), zr);
            return;
        }
    }
    zs.insert(zs.begin(), nz);
    if (zs.size() > 3) zs.pop_back();
    LogC("[zona] %s en %s: (%.0f,%.0f)-(%.0f,%.0f)%s", tag, nz.label[0] ? nz.label : "?", nz.x1, nz.y1, nz.x2, nz.y2, ok ? "" : " (cuadrado)");
}

static void AddZoneAt(float x, float y, float z) { AddZoneTo(gZones, x, y, z, "zona de busqueda"); }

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
    s.vehModel = s.veh ? *(const uint16_t*)((const uint8_t*)s.veh + ENT_MODEL) : 0;
    s.attireKey = 0; s.appKey = 0;
    s.clothesOk = ClothesKeys(player, s.attireKey, s.appKey);
    return s;
}

static void Learn(const Snap& s) {
    gLastLearn = GameNow();
    gLastKnown = CVector{ s.x, s.y, s.z };
    AddZoneAt(s.x, s.y, s.z);
    MarkState();
    {
        uint32_t until = GameNow() + ZoneDurationMs(1);
        if ((int32_t)(until - gZoneUntil) > 0) gZoneUntil = until;
    }
    if (s.weapon) gKnow.weapon = true;
    if (s.inVeh && s.veh) { gKnow.vehicle = true; gKnow.vehPtr = s.veh; gKnow.vehModel = s.vehModel; }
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
    FleeCtor_fn(task, player, true, cfg.fleeSafeDist, cfg.fleeTimeMs, 1000, 1.0f);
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
    void* self; int type; CVector pos; uint64_t ped; bool flag; bool direct;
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

// ---------- policia: sospecha, investigacion, busqueda y memoria ----------
static uint32_t ReadWantedLevel(const uint8_t* player);
static void ResolveInvestigation(const uint8_t* player);

static uint8_t* WantedPtr(const uint8_t* player) {
    const uint8_t* pdata = *(const uint8_t* const*)(player + PED_PLAYERDATA);
    uint8_t* w = pdata ? *(uint8_t* const*)(pdata + PLAYERDATA_WANTED) : nullptr;
    if (!w) w = (uint8_t*)gWantedPtr;
    return w;
}

static bool gBackOffByUs = false;   // la policia "se retira" (no sabe donde estas) por orden nuestra
static uint32_t gLastSeen = 0;      // ultima vez que un policia te reconocio
static int gSuspicion = 0;          // 0 a 3

static void SetBackOff(const uint8_t* player, bool on) {
    uint8_t* w = WantedPtr(player);
    if (!w) return;
    if (on) { w[WANTED_BACKOFF] |= 1; gBackOffByUs = true; }
    else if (gBackOffByUs) { w[WANTED_BACKOFF] &= (uint8_t)~1; gBackOffByUs = false; }
}

// la zona de busqueda crece con el nivel del delito (estrellas)
static float ZoneMargin(uint32_t level) { return level > 1 ? cfg.zoneGrow * (float)(level - 1) : 0.0f; }

static bool PointInZones(const std::vector<ZoneRect>& zs, float x, float y, float margin) {
    if (zs.empty()) return true;
    for (const auto& z : zs)
        if (x >= z.x1 - margin && x <= z.x2 + margin && y >= z.y1 - margin && y <= z.y2 + margin) return true;
    return false;
}

// memoria de la descripcion despues de escapar: si vuelves a la zona te vuelven a buscar
struct ColdMemory {
    bool valid = false;
    bool exited = false;      // ya saliste de la zona desde que te perdieron
    std::vector<ZoneRect> zones;
    Knowledge know;
    uint32_t level = 0;
    uint32_t until = 0;
};
static ColdMemory gCold;

static void SaveColdMemory(uint32_t level) {
    if (gZones.empty()) return;
    uint32_t now = GameNow();
    gCold.valid = true;
    gCold.zones = gZones;
    gCold.know = gKnow;
    gCold.level = level > gZoneLevel ? level : gZoneLevel;
    gCold.until = ((int32_t)(gZoneUntil - now) > 0) ? gZoneUntil : now + (uint32_t)cfg.memoryMs;
    bool outside = true;
    if (FindPlayerPed_fn) {
        void* pl = FindPlayerPed_fn(0);
        if (pl) {
            CVector pp; GetPos(pl, pp);
            outside = !PointInZones(gZones, pp.x, pp.y, ZoneMargin(gCold.level));
        }
    }
    gCold.exited = outside;
    MarkState();
    LogC("[policia] te perdieron; la zona sigue buscandote %d s mas", (int)((int32_t)(gCold.until - now) / 1000));
}

// tiradas de "te reconocen o no" por policia y por apariencia
struct RollRec { int idx; uint8_t flag; uint32_t state; bool result; uint32_t until; };
static std::vector<RollRec> gRolls;

static bool RollFor(int idx, uint8_t flag, uint32_t state, uint32_t now, int percent) {
    for (auto& r : gRolls)
        if (r.idx == idx && r.flag == flag && r.state == state && (int32_t)(now - r.until) < 0) return r.result;
    bool res = (rand() % 100) < percent;
    if (gRolls.size() > 48) gRolls.erase(gRolls.begin());
    gRolls.push_back({ idx, flag, state, res, now + 30000 });
    return res;
}

static bool IsLongWeapon(int t) {
    return t == 25 || t == 26 || t == 27 || t == 30 || t == 31 || t == 33 || t == 34 ||
           t == 35 || t == 36 || t == 37 || t == 38 || t == 39;
}

static int PlayerWeaponType(const uint8_t* ped) {
    unsigned v = *(const uint8_t*)(ped + PED_CURWEAPON);
    if (v <= 12) return *(const int*)(ped + PED_WEAPONSLOTS + WEAPON_STRIDE * (int)v);
    return (int)v;
}

// 0 = nada | 1 = arma larga a la vista | 2 = apuntando un arma | 3 = apuntando a alguien o con arma larga apuntando
static int CalcSuspicion(const uint8_t* player) {
    if (!cfg.suspicion || PedInVehicle(player) || !PlayerHasWeapon(player)) return 0;
    int wt = PlayerWeaponType(player);
    bool aiming = ((*(const uint32_t*)(player + PED_FLAGS)) >> 4) & 1;
    bool lock = *(void* const*)(player + PED_LOCKON) != nullptr;
    int s = IsLongWeapon(wt) ? 1 : 0;
    if (aiming) s = 2;
    if (aiming && (lock || IsLongWeapon(wt))) s = 3;
    return s;
}

static bool PedSeesPlayer(uint8_t* p, void* player, const CVector& pp);
static bool gDarkNow = false;

static bool CanSeeFrom(uint8_t* p, void* player, const CVector& pp, float radius) {
    CVector wp; GetPos(p, wp);
    float dx = wp.x - pp.x, dy = wp.y - pp.y, dz = wp.z - pp.z;
    if (dx * dx + dy * dy + dz * dz > radius * radius) return false;
    if (!PedSeesPlayer(p, player, pp)) return false;
    if (cfg.lineOfSight && LineOfSight_fn) {
        CVector a = { wp.x, wp.y, wp.z + 0.6f };
        CVector b = { pp.x, pp.y, pp.z + 0.6f };
        if (!LineOfSight_fn(a, b, true, false, false, false, false, false, false)) return false;
    }
    return true;
}

// ---- noche: en zonas sin luz los policias ven menos ----
static bool IsNightTime() {
    if (!gBase) return false;
    unsigned h = *(const uint8_t*)(gBase + OFF_CLOCK_HOURS);
    return h >= 21 || h < 5;
}

// vista propia (de noche el juego casi nunca deja que te vean): el jugador esta dentro del angulo de vision del peaton
static bool OwnArcSees(uint8_t* p, const CVector& pp, float arc) {
    const uint8_t* mat = *(const uint8_t* const*)(p + PLACEABLE_MAT);
    if (!mat) return false;
    const float* f = (const float*)(mat + 16);   // vector "adelante" de la matriz
    CVector wp; GetPos(p, wp);
    float dx = pp.x - wp.x, dy = pp.y - wp.y;
    float d = sqrtf(dx * dx + dy * dy);
    if (d < 0.5f) return true;
    float fl = sqrtf(f[0] * f[0] + f[1] * f[1]);
    if (fl < 0.1f) return false;
    return (f[0] * dx + f[1] * dy) / (fl * d) > cosf(arc * 0.5f);
}

static bool PedSeesPlayer(uint8_t* p, void* player, const CVector& pp) {
    if (CanSeeEntity_fn && CanSeeEntity_fn(p, player, cfg.sightArc)) return true;
    return IsNightTime() && OwnArcSees(p, pp, cfg.sightArc);
}

static float PlayerLight(const CVector& pp) {
    if (!Lights_fn) return 1.0f;
    CVector p = pp;
    float total = 0.0f;
    float v = Lights_fn(&p, &total, nullptr);
    return std::isfinite(v) ? v : 1.0f;   // si el dato no es valido se considera iluminado
}

// probabilidad (%) de que un policia te identifique segun lo que sabe de ti y lo que llevas ahora:
//   sin arma conocida: 50 % ropa + 50 % cabeza | con arma conocida: 40 % ropa + 40 % cabeza + 20 % arma
//   en un vehiculo que no conocen solo se ve la cara (VehicleChance, 20 %)
static int RecognitionPercent(const Knowledge& k, const uint8_t* player, bool& vehicleUnknown) {
    uint32_t a = 0, b = 0;
    bool ok = ClothesKeys(player, a, b);
    bool inV = PedInVehicle(player);
    vehicleUnknown = false;
    if (inV) {
        if (VehMatchesKnown(k, player)) return 100;
        vehicleUnknown = true;
        return (k.appearance && ok && b == k.appKey) ? cfg.vehChance : 0;
    }
    int wC = 50, wH = 50, wW = 0;
    if (k.weapon) { wC = 40; wH = 40; wW = 20; }
    int p = 0;
    if (k.attire && ok && a == k.attireKey) p += wC;
    if (k.appearance && ok && b == k.appKey) p += wH;
    if (k.weapon && PlayerHasWeapon(player)) p += wW;
    return p > 100 ? 100 : p;
}

static bool CopRecognizes(const Knowledge& k, int idx, uint8_t flag, const uint8_t* player, uint32_t now, bool& vehicleChanged) {
    int p = RecognitionPercent(k, player, vehicleChanged);
    if (p >= 100) return true;
    if (p <= 0) return false;
    uint32_t a = 0, b = 0;
    ClothesKeys(player, a, b);
    void* v = PedInVehicle(player) ? *(void* const*)(player + PED_VEHICLE) : nullptr;
    uint32_t state = Fnv(Fnv(Fnv(2166136261u, a), b), (uint32_t)(uintptr_t)v);
    return RollFor(idx, flag, state, now, p);
}

// ---- patrullas que envia la central ----
static bool ModelLoadedId(int id) {
    if (!gBase || id < 0 || id >= 20000) return false;
    uint8_t* const* ptrs = (uint8_t* const*)(gBase + OFF_MODELINFOPTRS);
    const uint8_t* mi = ptrs[id];
    return mi && *(void* const*)(mi + MODELINFO_RWOBJECT);
}

static bool EnsureModelId(int id) {
    static uint8_t tries[1024];
    if (ModelLoadedId(id)) return true;
    if (id >= 0 && id < 1024 && tries[id] < 4 && RequestModel_fn && LoadAllModels_fn) {
        tries[id]++;
        RequestModel_fn(id, 2);
        LoadAllModels_fn(false);
        Log("modelo %d solicitado (intento %d): %s", id, (int)tries[id], ModelLoadedId(id) ? "cargado" : "no cargado");
    }
    return ModelLoadedId(id);
}

static int PoliceModelAt(float x, float y) {
    if (x > 800.0f && y > 500.0f) return 598;   // Las Venturas
    if (x < -1000.0f) return 597;               // San Fierro
    return 596;                                 // Los Santos
}

struct PatrolOrder { uint32_t due; CVector pos; int model; };
static std::vector<PatrolOrder> gPatrolQueue;
static int gPatrolsSent = 0;
static uint32_t gLastExtraPatrol = 0;

static void QueuePatrols(int n, const CVector& pos, uint32_t now) {
    if (!cfg.response || !GenCar_fn) return;
    for (int i = 0; i < n; i++) {
        PatrolOrder o; o.due = now + (uint32_t)(i * 2500); o.pos = pos; o.model = PoliceModelAt(pos.x, pos.y);
        gPatrolQueue.push_back(o);
    }
}

static void ProcessPatrolQueue(uint32_t now) {
    for (size_t i = 0; i < gPatrolQueue.size();) {
        if ((int32_t)(now - gPatrolQueue[i].due) < 0) { ++i; continue; }
        PatrolOrder o = gPatrolQueue[i];
        gPatrolQueue.erase(gPatrolQueue.begin() + i);
        if (!EnsureModelId(o.model)) { LogC("[respuesta] modelo %d no disponible", o.model); continue; }
        GenCar_fn((unsigned)o.model, o.pos);
        gPatrolsSent++;
        LogC("[respuesta] patrulla enviada (modelo %d) a (%.0f,%.0f)", o.model, o.pos.x, o.pos.y);
    }
}

// ---- investigacion: te buscan pero aun no te han visto (zona azul) ----
struct StoredCrime { void* self; int type; CVector pos; uint64_t ped; bool flag; Snap snap; };
struct Investigation {
    bool active = false;
    bool hasCrime = false;
    CVector center = { 0, 0, 0 };
    uint32_t start = 0;
    std::vector<StoredCrime> crimes;
    std::vector<ZoneRect> zones;
    Knowledge know;
};
static Investigation gInvest;

struct SceneState { bool active = false; bool extended = false; CVector pos = { 0, 0, 0 }; uint32_t until = 0; uint32_t lastAssign = 0; };
static SceneState gScene;

struct ReportState { bool active = false; int idx = -1; uint8_t flag = 0; uint32_t due = 0; CVector pos = { 0, 0, 0 }; };
static ReportState gReport;

static void MergeSnap(Knowledge& k, const Snap& s) {
    if (s.weapon) k.weapon = true;
    if (s.inVeh && s.veh) { k.vehicle = true; k.vehPtr = s.veh; k.vehModel = s.vehModel; }
    if (s.clothesOk) {
        k.attire = true;     k.attireKey = s.attireKey;
        k.appearance = true; k.appKey = s.appKey;
    }
}

static void AddToInvestigation(void* self, int type, const CVector& pos, uint64_t ped, bool flag, const Snap& snap, uint32_t now, bool real) {
    if (!gInvest.active) {
        gInvest = Investigation();
        gInvest.active = true;
        gInvest.start = now;
        gInvest.center = CVector{ snap.x, snap.y, snap.z };
        LogC("[investigacion] la policia recibio el aviso: zona azul y patrullas en camino");
        QueuePatrols(cfg.patrols, gInvest.center, now);
    }
    if (real) {
        gInvest.hasCrime = true;
        if (gInvest.crimes.size() < 24) {
            StoredCrime c; c.self = self; c.type = type; c.pos = pos; c.ped = ped; c.flag = flag; c.snap = snap;
            gInvest.crimes.push_back(c);
        }
        MergeSnap(gInvest.know, snap);
    }
    gLastKnown = CVector{ snap.x, snap.y, snap.z };
    AddZoneTo(gInvest.zones, snap.x, snap.y, snap.z, "zona de investigacion");
}

static void EndInvestigation(uint32_t now) {
    // no te encontraron: la policia se queda un rato en la escena
    if (cfg.scene) {
        gScene.active = true; gScene.extended = false;
        gScene.pos = gInvest.center;
        gScene.until = now + (uint32_t)cfg.sceneHoldMs;
        gScene.lastAssign = 0;
    }
    gInvest = Investigation();
    LogC("[investigacion] cerrada: no te encontraron");
}

// ---- ordenes a policias a pie ----
static bool GiveAimWalkTask(uint8_t* ped, const CVector& target) {
    if (!TaskNew_fn || !AimCtor_fn || !AddTaskTemp_fn) return false;
    uint8_t* intel = *(uint8_t**)(ped + PED_INTEL);
    if (!intel || *(uint8_t**)(intel + 0) != ped) return false;
    if (PedInVehicle(ped)) return false;
    void* task = TaskNew_fn(AIM_TASK_SIZE);
    if (!task) return false;
    AimCtor_fn(task, 4, target, nullptr, target, 0.8f, 2.5f);   // 4 = caminar
    AddTaskTemp_fn(intel, task, false);
    return true;
}

static bool GiveStandTask(uint8_t* ped, int ms) {
    if (!TaskNew_fn || !StandCtor_fn || !AddTaskTemp_fn) return false;
    uint8_t* intel = *(uint8_t**)(ped + PED_INTEL);
    if (!intel || *(uint8_t**)(intel + 0) != ped) return false;
    if (PedInVehicle(ped)) return false;
    void* task = TaskNew_fn(STAND_TASK_SIZE);
    if (!task) return false;
    StandCtor_fn(task, ms, true, false, 8.0f);
    AddTaskTemp_fn(intel, task, false);
    return true;
}

// los civiles cercanos a un crimen salen corriendo, hayan visto o no
static void PanicFlee(uint8_t* storage, uint8_t* flags, int size, void* player, const CVector& at, uint32_t now) {
    if (!cfg.panicFlee) return;
    int n = 0;
    float r2 = cfg.panicRadius * cfg.panicRadius;
    for (int i = 0; i < size && n < 10; i++) {
        uint8_t fl = flags[i];
        if (fl & 0x80) continue;
        uint8_t* p = storage + (size_t)i * gElemSize;
        if (p == (uint8_t*)player) continue;
        if (!(*(float*)(p + PED_HEALTH) > 0.0f)) continue;
        int t = *(int*)(p + PED_TYPE);
        if (t != 4 && t != 5) continue;
        if (PedInVehicle(p)) continue;
        CVector wp; GetPos(p, wp);
        float dx = wp.x - at.x, dy = wp.y - at.y;
        if (dx * dx + dy * dy > r2) continue;
        if (FleeCooling(i, fl, now)) continue;
        if (GiveFleeTask(p, player) == 0) { FleeMark(i, fl, now); n++; }
    }
    if (n > 0) LogC("[panico] %d peatones huyen del lugar", n);
}

// cuando no saben donde estas, los policias a pie buscan caminando y apuntando: primero van a donde te vieron por ultima vez
// y despues recorren un radio de ~28 m a su alrededor
static bool gForceSearch = false;

static void AssignSearchers(uint8_t* storage, uint8_t* flags, int size, uint8_t* player, uint32_t level, uint32_t now) {
    static uint32_t last = 0;
    if (!cfg.searchWalk) return;
    if (!gForceSearch && (int32_t)(now - last) < 5000) return;
    gForceSearch = false;
    last = now;
    int assigned = 0, maxA = 3 + (int)level;
    for (int i = 0; i < size && assigned < maxA; i++) {
        if (flags[i] & 0x80) continue;
        uint8_t* p = storage + (size_t)i * gElemSize;
        if (p == player) continue;
        if (!(*(float*)(p + PED_HEALTH) > 0.0f)) continue;
        if (*(int*)(p + PED_TYPE) != PEDTYPE_COP) continue;
        if (PedInVehicle(p)) continue;
        CVector cp; GetPos(p, cp);
        float dx = gLastKnown.x - cp.x, dy = gLastKnown.y - cp.y;
        float d = sqrtf(dx * dx + dy * dy);
        if (d > 200.0f) continue;
        CVector t;
        if (d > 30.0f) {
            // todavia lejos de donde te vieron: avanza hacia ese punto
            float ang = atan2f(dy, dx) + (float)((rand() % 41) - 20) * 0.01745f;
            float step = d < 24.0f ? d : 24.0f;
            t = CVector{ cp.x + cosf(ang) * step, cp.y + sinf(ang) * step, cp.z };
        } else {
            // ya esta cerca: busca con cuidado dentro de ~28 m del ultimo punto conocido
            float ang = (float)(rand() % 628) * 0.01f;
            float rad = 6.0f + (float)(rand() % 23);
            t = CVector{ gLastKnown.x + cosf(ang) * rad, gLastKnown.y + sinf(ang) * rad, cp.z };
        }
        if (LineOfSight_fn) {
            CVector a = { cp.x, cp.y, cp.z + 0.6f }, b = { t.x, t.y, t.z + 0.6f };
            if (!LineOfSight_fn(a, b, true, false, false, false, false, false, false)) continue;   // hay una pared
        }
        if (GiveAimWalkTask(p, t)) assigned++;
    }
    if (assigned > 0) LogC("[busqueda] %d policias buscan caminando y apuntando", assigned);
}

// despues de una investigacion sin resultado: los policias a pie cerca de la escena se quedan parados un rato
static void UpdateScene(uint8_t* storage, uint8_t* flags, int size, uint8_t* player, uint32_t level, uint32_t now) {
    if (!cfg.scene || !gScene.active) return;
    if (level > 0 || gInvest.active) { gScene.active = false; return; }
    if ((int32_t)(now - gScene.until) >= 0) {
        if (!gScene.extended && (rand() & 1)) {
            gScene.extended = true;
            gScene.until = now + (uint32_t)cfg.sceneHoldMs;
            LogC("[escena] la policia se queda en la escena");
        } else {
            gScene.active = false;
            LogC("[escena] la policia se retira de la escena");
            return;
        }
    }
    if ((int32_t)(now - gScene.lastAssign) < 4000) return;
    gScene.lastAssign = now;
    int n = 0;
    for (int i = 0; i < size && n < 4; i++) {
        if (flags[i] & 0x80) continue;
        uint8_t* p = storage + (size_t)i * gElemSize;
        if (p == player) continue;
        if (!(*(float*)(p + PED_HEALTH) > 0.0f)) continue;
        if (*(int*)(p + PED_TYPE) != PEDTYPE_COP) continue;
        CVector cp; GetPos(p, cp);
        float dx = cp.x - gScene.pos.x, dy = cp.y - gScene.pos.y;
        if (dx * dx + dy * dy > 35.0f * 35.0f) continue;
        if (GiveStandTask(p, 6000)) n++;
    }
}

struct ArrowSrc { int idx; uint8_t flag; int level; };
static std::vector<ArrowSrc> gCopArrows;

static void Escape(const uint8_t* player, uint32_t level) {
    SaveColdMemory(level);
    uint8_t* w = WantedPtr(player);
    SetBackOff(player, false);
    if (w && SetWanted_fn) SetWanted_fn(w, 0);
    gKnow = Knowledge();
    gReport.active = false;
    MarkState();
    LogC("[policia] saliste de la zona sin que te vieran: pierdes las estrellas y lo que sabian de ti (la zona sigue en rojo)");
}

// vuelves a entrar en la zona donde te buscaban: te vuelven a poner las estrellas con lo que sabian de ti,
// pero lo que hayas cambiado (ropa, cabeza, vehiculo) se borra de lo que saben
static void RestoreFromCold(uint8_t* player, uint32_t now, const CVector& pp) {
    Knowledge k = gCold.know;
    uint32_t a = 0, b = 0;
    bool ok = ClothesKeys(player, a, b);
    if (ok) {
        if (k.attire && a != k.attireKey) k.attire = false;
        if (k.appearance && b != k.appKey) k.appearance = false;
    }
    if (k.vehicle && !VehMatchesKnown(k, player)) k.vehicle = false;
    uint32_t lvl = gCold.level > 0 ? gCold.level : 1;
    uint8_t* w = WantedPtr(player);
    if (w && SetWantedNoDrop_fn) SetWantedNoDrop_fn(w, (int)lvl);
    gKnow = k;
    gCold.valid = false;
    gLastSeen = now;
    gLastLearn = now;       // protege lo restaurado mientras suben las estrellas
    gLastKnown = pp;
    SetBackOff(player, true);   // todavia no saben donde estas: tienen que encontrarte
    MarkState();
    LogC("[policia] volviste a la zona: te vuelven a buscar (estrellas: %u) | ropa=%d cabeza=%d arma=%d vehiculo=%d",
         lvl, (int)k.attire, (int)k.appearance, (int)k.weapon, (int)k.vehicle);
}

// ---- escenas sin testigos: un civil que llega y las ve (o escucha disparos) llama a la policia ----
struct SceneCand { CVector pos; uint32_t until; bool hear; };
static std::vector<SceneCand> gSceneCands;

static bool IsViolentCrime(int t) {
    return t == 2 || t == 3 || t == 4 || t == 5 || t == 10 || t == 11 || t == 17 || t == 18 || t == 19 || t == 20;
}

static void AddSceneCand(const CVector& pos, bool hear) {
    if (!cfg.discover) return;
    uint32_t now = GameNow();
    for (auto& c : gSceneCands) {
        float dx = c.pos.x - pos.x, dy = c.pos.y - pos.y;
        if (dx * dx + dy * dy < 15.0f * 15.0f) { c.until = now + (uint32_t)cfg.sceneCandMs; return; }
    }
    if (gSceneCands.size() >= 6) gSceneCands.erase(gSceneCands.begin());
    SceneCand c; c.pos = pos; c.until = now + (uint32_t)cfg.sceneCandMs; c.hear = hear;
    gSceneCands.push_back(c);
}

// ---- guardar y recuperar lo que la policia sabe (para cuando sales y vuelves a entrar al juego) ----
static bool gStateLoaded = false;

static void SaveState(uint32_t level, uint32_t now) {
    if (!cfg.saveState) return;
    std::string path = gCfgDir + "/SAAI64.state";
    if (gZones.empty() && !gCold.valid) { remove(path.c_str()); return; }
    FILE* f = fopen(path.c_str(), "w");
    if (!f) return;
    fprintf(f, "v 1\nlevel %u\nzonelevel %u\nremain %d\n", level, gZoneLevel, (int)(int32_t)(gZoneUntil - now));
    fprintf(f, "know %d %u %d %u %d %d %u\n", (int)gKnow.attire, gKnow.attireKey, (int)gKnow.appearance, gKnow.appKey,
            (int)gKnow.weapon, (int)gKnow.vehicle, (unsigned)gKnow.vehModel);
    const Knowledge& c = gCold.know;
    fprintf(f, "cold %d %u %d %u %d %u %d %d %u\n", (int)gCold.valid, gCold.level, (int)c.attire, c.attireKey,
            (int)c.appearance, c.appKey, (int)c.weapon, (int)c.vehicle, (unsigned)c.vehModel);
    for (const auto& z : gZones) fprintf(f, "z %.1f %.1f %.1f %.1f\n", z.x1, z.y1, z.x2, z.y2);
    fclose(f);
}

static void LoadState(uint32_t level, uint32_t now) {
    gStateLoaded = true;
    if (!cfg.saveState) return;
    std::string path = gCfgDir + "/SAAI64.state";
    FILE* f = fopen(path.c_str(), "r");
    if (!f) return;
    char tag[16];
    unsigned fZoneLevel = 1, cLevel = 0;
    int remain = 0, cValid = 0;
    Knowledge k, ck;
    std::vector<ZoneRect> zs;
    while (fscanf(f, "%15s", tag) == 1) {
        if (!strcmp(tag, "level")) { unsigned v; if (fscanf(f, "%u", &v) != 1) break; }
        else if (!strcmp(tag, "zonelevel")) { if (fscanf(f, "%u", &fZoneLevel) != 1) break; }
        else if (!strcmp(tag, "remain")) { if (fscanf(f, "%d", &remain) != 1) break; }
        else if (!strcmp(tag, "know")) {
            int at, ap, we, ve; unsigned ak, pk, vm;
            if (fscanf(f, "%d %u %d %u %d %d %u", &at, &ak, &ap, &pk, &we, &ve, &vm) != 7) break;
            k.attire = at; k.attireKey = ak; k.appearance = ap; k.appKey = pk; k.weapon = we; k.vehicle = ve; k.vehModel = (uint16_t)vm;
        } else if (!strcmp(tag, "cold")) {
            int at, ap, we, ve; unsigned ak, pk, vm;
            if (fscanf(f, "%d %u %d %u %d %u %d %d %u", &cValid, &cLevel, &at, &ak, &ap, &pk, &we, &ve, &vm) != 9) break;
            ck.attire = at; ck.attireKey = ak; ck.appearance = ap; ck.appKey = pk; ck.weapon = we; ck.vehicle = ve; ck.vehModel = (uint16_t)vm;
        } else if (!strcmp(tag, "z")) {
            ZoneRect z; memset(&z, 0, sizeof(z));
            if (fscanf(f, "%f %f %f %f", &z.x1, &z.y1, &z.x2, &z.y2) != 4) break;
            if (zs.size() < 3) zs.push_back(z);
        }
    }
    fclose(f);
    if (remain <= 0 || zs.empty()) return;
    gZones = zs;
    gZoneUntil = now + (uint32_t)remain;
    gZoneLevel = fZoneLevel < 1 ? 1 : fZoneLevel;
    if (level > 0) {
        gKnow = k;               // sigues con estrellas: la policia sigue sabiendo lo mismo de ti
        gLastSeen = now;
        gLastLearn = now;
        LogC("[estado] recuperado: estrellas=%u zona(s)=%u ropa=%d cabeza=%d arma=%d vehiculo=%d", level, (unsigned)zs.size(),
             (int)k.attire, (int)k.appearance, (int)k.weapon, (int)k.vehicle);
    } else if (cValid) {
        gCold.valid = true; gCold.zones = zs; gCold.know = ck; gCold.level = cLevel;
        gCold.until = gZoneUntil; gCold.exited = false;
        LogC("[estado] recuperada la zona de busqueda (%d s restantes)", remain / 1000);
    }
}

// ---- disparos: los policias cercanos identifican de donde vienen y los civiles que los escuchan pueden llamar ----
static void NoteShot(uint8_t* storage, uint8_t* flags, int size, uint8_t* player, const CVector& pp, uint32_t level, uint32_t now) {
    static uint32_t lastShot = 0;
    if ((int32_t)(now - lastShot) < 1500) return;
    lastShot = now;
    AddSceneCand(pp, true);
    bool copHears = false;
    float r2 = cfg.shotCopRadius * cfg.shotCopRadius;
    for (int i = 0; i < size && !copHears; i++) {
        if (flags[i] & 0x80) continue;
        uint8_t* p = storage + (size_t)i * gElemSize;
        if (p == player || !(*(float*)(p + PED_HEALTH) > 0.0f) || *(int*)(p + PED_TYPE) != PEDTYPE_COP) continue;
        CVector cp; GetPos(p, cp);
        float dx = cp.x - pp.x, dy = cp.y - pp.y;
        if (dx * dx + dy * dy <= r2) copHears = true;
    }
    if (!copHears) return;
    if (gInvest.active) {
        gLastKnown = pp;
        gForceSearch = true;
        LogC("[disparo] los policias identifican de donde vienen los disparos");
    } else if (level > 0 && gBackOffByUs) {
        gLastKnown = pp;
        AddZoneAt(pp.x, pp.y, pp.z);
        gForceSearch = true;
        LogC("[disparo] los policias escuchan los disparos y van hacia alla");
    }
}

static void DetectShot(uint8_t* storage, uint8_t* flags, int size, uint8_t* player, const CVector& pp, uint32_t level, uint32_t now) {
    static int lastSlot = -1, lastType = 0, lastTotal = -1, lastClip = -1;
    unsigned slot = *(const uint8_t*)(player + PED_CURWEAPON);
    if (slot == 0 || slot > 12) { lastSlot = -1; return; }
    const uint8_t* w = player + PED_WEAPONSLOTS + WEAPON_STRIDE * (int)slot;
    int type = *(const int*)w, clip = *(const int*)(w + 8), total = *(const int*)(w + 12);
    bool same = (lastSlot == (int)slot && lastType == type);
    bool fired = same && (total < lastTotal || clip < lastClip) && type >= 22 && type <= 38 && type != 23;   // 23 = silenciada
    lastSlot = (int)slot; lastType = type; lastTotal = total; lastClip = clip;
    if (fired && cfg.shots) NoteShot(storage, flags, size, player, pp, level, now);
}

static void ProcessSceneCands(uint8_t* storage, uint8_t* flags, int size, uint8_t* player, uint32_t now);
static void ProcessCollisions(uint8_t* storage, uint8_t* flags, int size, uint8_t* player, uint32_t now);

static bool gChasing = false;   // la policia sabe donde estas y te persigue

static void UpdatePolice() {
    if (!cfg.enabled || !FindPlayerPed_fn) return;
    uint32_t now = GameNow();
    static uint32_t last = 0, prevLevel = 0, s3Since = 0, zoneStamp = 0, lightLog = 0, stayMs = 0, saveAt = 0;
    static int lightLines = 0;
    if ((int32_t)(now - last) < 200) return;
    uint32_t dt = (uint32_t)(now - last);
    if (dt > 1000) dt = 200;
    last = now;

    uint8_t* player = (uint8_t*)FindPlayerPed_fn(0);
    uint8_t *storage = nullptr, *flags = nullptr; int size = 0;
    if (!player || !GetPedPool(&storage, &flags, &size) || !gElemSize) { gCopArrows.clear(); return; }

    uint32_t level = ReadWantedLevel(player);
    if (!gStateLoaded) LoadState(level, now);
    if (level > 0 && prevLevel == 0) { gLastSeen = now; gPatrolsSent = 0; gLastExtraPatrol = now; }
    prevLevel = level;

    // la zona de busqueda sigue visible aunque te vayas o pierdas las estrellas, durante 10 minutos como minimo
    if (level > 0) {
        if (level > gZoneLevel) gZoneLevel = level;
        uint32_t until = now + ZoneDurationMs(gZoneLevel);
        if ((int32_t)(until - gZoneUntil) > 0) gZoneUntil = until;
    } else if (!gZones.empty() && (int32_t)(now - gZoneUntil) >= 0) {
        gZones.clear();
        gZoneLevel = 1;
        gCold.valid = false;
        MarkState();
        LogC("[policia] la zona de busqueda termino");
    }

    ProcessPatrolQueue(now);

    int sus = CalcSuspicion(player);
    gSuspicion = sus;
    CVector pp; GetPos(player, pp);
    gCopArrows.clear();

    // cerca de la escena de un crimen tambien parece sospechoso
    bool nearScene = false, nearScene30 = false;
    {
        CVector sc = { 0, 0, 0 };
        bool has = false;
        if (gInvest.active) { sc = gInvest.center; has = true; }
        else if (gScene.active) { sc = gScene.pos; has = true; }
        if (has) {
            float dx = pp.x - sc.x, dy = pp.y - sc.y, d2 = dx * dx + dy * dy;
            nearScene = d2 < 25.0f * 25.0f;
            nearScene30 = d2 < 30.0f * 30.0f;
        }
    }
    int susEff = sus;
    if (nearScene && susEff < 1) susEff = 1;

    DetectShot(storage, flags, size, player, pp, level, now);

    // de noche, en zonas sin luz, hay una pequena probabilidad de que no te vean
    bool dark = false;
    if (cfg.night && IsNightTime()) {
        float lv = PlayerLight(pp);
        dark = lv < cfg.darkThreshold;
        if (lightLines < 20 && (int32_t)(now - lightLog) > 8000) {
            lightLog = now; lightLines++;
            Log("[noche] luz=%.3f oscuro=%d", lv, (int)dark);
        }
    }
    gDarkNow = dark;
    float seeR = cfg.copRadius;

    if (gCold.valid && (int32_t)(now - gCold.until) >= 0) gCold.valid = false;
    bool anySees = false, seenRecognized = false, foundInvest = false;
    int recIdx = -1; uint8_t recFlag = 0;

    for (int i = 0; i < size; i++) {
        uint8_t fl = flags[i];
        if (fl & 0x80) continue;
        uint8_t* p = storage + (size_t)i * gElemSize;
        if (p == player) continue;
        if (!(*(float*)(p + PED_HEALTH) > 0.0f)) continue;
        if (*(int*)(p + PED_TYPE) != PEDTYPE_COP) continue;

        CVector cp; GetPos(p, cp);
        float dx = cp.x - pp.x, dy = cp.y - pp.y, dz = cp.z - pp.z;
        float dist = sqrtf(dx * dx + dy * dy + dz * dz);
        bool sees = CanSeeFrom(p, player, pp, seeR);
        // de noche en zonas sin luz hay una pequena probabilidad de que no te vean
        if (sees && dark && !RollFor(i, fl, 0x4E1647u, now, 100 - cfg.darkMissPercent)) sees = false;
        bool aware = sees || dist <= cfg.hearRadius;   // a menos de unos metros te notan aunque haya una pared

        if (sees) {
            anySees = true;
            // sospechoso: el policia te mira
            if (susEff >= 1 && SetLookFlag_fn && !PedInVehicle(p)) {
                SetLookFlag_fn(p, player, false, false);
                if (SetLookTimer_fn) SetLookTimer_fn(p, 1500);
            }
        }
        if (aware) {
            if (level > 0) {
                bool vc = false;
                if (CopRecognizes(gKnow, i, fl, player, now, vc)) {
                    if (!seenRecognized) { recIdx = i; recFlag = fl; }
                    seenRecognized = true;
                    if (vc && PedInVehicle(player)) {   // ya conocen tu nuevo vehiculo
                        gKnow.vehicle = true;
                        gKnow.vehPtr = *(void**)(player + PED_VEHICLE);
                        gKnow.vehModel = *(uint16_t*)((uint8_t*)gKnow.vehPtr + ENT_MODEL);
                    }
                }
            } else if (gInvest.active && gInvest.hasCrime) {
                bool vc = false;
                if (CopRecognizes(gInvest.know, i, fl, player, now, vc)) foundInvest = true;
            }
        }

        // flecha: solo si el policia te esta viendo
        if (sees && (susEff >= 1 || level > 0) && gCopArrows.size() < 10) {
            ArrowSrc a; a.idx = i; a.flag = fl; a.level = susEff;
            gCopArrows.push_back(a);
        }
    }

    // el policia que te encontro mientras te buscaban parpadea rapido hasta que reporta
    if (gReport.active) {
        bool placed = false;
        for (auto& a : gCopArrows) if (a.idx == gReport.idx && a.flag == gReport.flag) { a.level = 3; placed = true; }
        if (!placed && gCopArrows.size() < 10) { ArrowSrc a; a.idx = gReport.idx; a.flag = gReport.flag; a.level = 3; gCopArrows.push_back(a); }
    }

    ProcessSceneCands(storage, flags, size, player, now);
    ProcessCollisions(storage, flags, size, player, now);

    // vuelves a la zona donde te buscaban (despues de haber salido de ella)
    if (level == 0 && !gInvest.active && gCold.valid) {
        bool inside = PointInZones(gCold.zones, pp.x, pp.y, ZoneMargin(gCold.level));
        if (!inside) gCold.exited = true;
        else if (gCold.exited) RestoreFromCold(player, now, pp);
    }

    // investigacion en curso (aun no te han visto)
    if (gInvest.active) {
        if (level > 0 || foundInvest) ResolveInvestigation(player);
        else if ((int32_t)(now - gInvest.start) > cfg.investMs) EndInvestigation(now);
        else AssignSearchers(storage, flags, size, player, 1, now);
    }

    // mucho tiempo en la escena del crimen: te dan una estrella con tus caracteristicas
    if (cfg.stayStarMs > 0 && level == 0 && nearScene30) {
        stayMs += dt;
        if ((int32_t)stayMs >= cfg.stayStarMs) {
            uint8_t* w = WantedPtr(player);
            if (w && SetWantedNoDrop_fn) {
                SetWantedNoDrop_fn(w, 1);
                Learn(TakeSnapshot(player));
                if (gInvest.active) ResolveInvestigation(player);
                LogC("[policia] pasaste demasiado tiempo en la escena del crimen: te dan una estrella con tus caracteristicas");
            }
            stayMs = 0;
        }
    } else {
        stayMs = 0;
    }

    // sospecha maxima sostenida delante de un policia: empiezan a buscarte
    if (cfg.suspicion && level == 0 && !gInvest.active && sus >= 3 && anySees) {
        if (!s3Since) s3Since = now;
        else if ((int32_t)(now - s3Since) >= cfg.escalateMs) {
            uint8_t* w = WantedPtr(player);
            if (w && SetWantedNoDrop_fn) {
                SetWantedNoDrop_fn(w, 1);
                Learn(TakeSnapshot(player));
                LogC("[policia] te vieron apuntando delante de un policia: te buscan");
            }
            s3Since = 0;
        }
    } else {
        s3Since = 0;
    }

    bool ours = gKnow.weapon || gKnow.vehicle || gKnow.attire || gKnow.appearance || gBackOffByUs;
    gChasing = false;
    if (level > 0 && ours) {
        bool recentLearn = (int32_t)(now - gLastLearn) < 1500;
        if (recentLearn) {
            gLastSeen = now;
            if (gBackOffByUs) { SetBackOff(player, false); LogC("[policia] te vieron: vuelven a perseguirte"); }
        } else if (seenRecognized) {
            if (gBackOffByUs) {
                // te encontro un policia mientras buscaban: reporta tu ubicacion por radio en 2 a 3 segundos
                if (!gReport.active) {
                    int span = cfg.reportMaxMs > cfg.reportMinMs ? cfg.reportMaxMs - cfg.reportMinMs : 0;
                    gReport.active = true; gReport.idx = recIdx; gReport.flag = recFlag;
                    gReport.due = now + (uint32_t)(cfg.reportMinMs + (span ? rand() % (span + 1) : 0));
                    gReport.pos = pp;
                    LogC("[policia] un policia te encontro y reporta por radio");
                }
            } else {
                gLastSeen = now;
                gLastKnown = pp;
                if ((int32_t)(now - zoneStamp) >= 2500) { zoneStamp = now; AddZoneAt(pp.x, pp.y, pp.z); }
            }
        } else if (cfg.search && (int32_t)(now - gLastSeen) > cfg.hideMs) {
            if (!gBackOffByUs) { SetBackOff(player, true); LogC("[policia] ya no saben donde estas: empiezan a buscar"); }
        }

        // el reporte por radio
        if (gReport.active) {
            bool valid = gReport.idx >= 0 && gReport.idx < size && flags[gReport.idx] == gReport.flag &&
                         *(float*)(storage + (size_t)gReport.idx * gElemSize + PED_HEALTH) > 0.0f;
            if (!valid) {
                gReport.active = false;
                LogC("[policia] el policia que te encontro ya no puede reportar");
            } else if ((int32_t)(now - gReport.due) >= 0) {
                gReport.active = false;
                gLastKnown = gReport.pos;
                gLastSeen = now;
                SetBackOff(player, false);
                AddZoneAt(gReport.pos.x, gReport.pos.y, gReport.pos.z);
                LogC("[policia] reportaron tu ubicacion por radio");
            }
        }

        // buscando: a pie, caminando y apuntando hacia la ultima posicion conocida
        if (gBackOffByUs) AssignSearchers(storage, flags, size, player, level, now);

        // mas policia en la zona mientras te buscan
        if (cfg.extraPatrols && (int32_t)(now - gLastExtraPatrol) > cfg.extraPatrolMs && gPatrolsSent < cfg.patrols + 2 * (int)level) {
            gLastExtraPatrol = now;
            QueuePatrols(1, gLastKnown, now);
        }

        gChasing = !gBackOffByUs && (int32_t)(now - gLastSeen) < cfg.hideMs;

        // saliste de la zona sin que te vieran
        if (cfg.search && !gReport.active && !PointInZones(gZones, pp.x, pp.y, ZoneMargin(level)) &&
            (int32_t)(now - gLastSeen) > cfg.loseMs)
            Escape(player, level);
    } else if (level == 0 && gBackOffByUs) {
        SetBackOff(player, false);
    }

    UpdateScene(storage, flags, size, player, level, now);

    if (gStateDirty || (int32_t)(now - saveAt) > 5000) {
        saveAt = now;
        gStateDirty = false;
        SaveState(level, now);
    }
}

typedef void (*RegisterCrime_t)(void*, int, const CVector&, uint64_t, bool);
static RegisterCrime_t RegisterCrime_orig = nullptr;
static RegisterCrime_t& RealRegisterCrime = RegisterCrime_orig;
static RegisterCrime_t RegisterCrimeImm_orig = nullptr;
static bool gInOrig = false;   // mientras se entrega un crimen al juego no se vuelve a filtrar

static void DeliverCrime(void* self, int type, const CVector& pos, uint64_t ped, bool flag) {
    gInOrig = true;
    RealRegisterCrime(self, type, pos, ped, flag);
    gInOrig = false;
}

// un policia te vio durante la investigacion: ahora si te buscan (zona roja y estrellas)
static void ResolveInvestigation(const uint8_t* player) {
    (void)player;
    if (!gInvest.active) return;
    std::vector<StoredCrime> cs = gInvest.crimes;
    gInvest = Investigation();
    gScene.active = false;
    LogC("[investigacion] un policia te vio: la zona se pone roja y te buscan");
    for (auto& c : cs) {
        Learn(c.snap);
        DeliverCrime(c.self, c.type, c.pos, c.ped, c.flag);
    }
}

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

// ---- quien llama: 20 % una persona, 10 % dos personas, el resto nadie ----
static uint32_t gCallRollUntil = 0;

static int RollCallers() {
    int r = rand() % 100;
    if (r < cfg.call2Percent) return 2;
    if (r < cfg.call2Percent + cfg.call1Percent) return 1;
    return 0;
}

static bool PedHasActiveCall(int idx, uint8_t flag) {
    for (auto& c : gCalls) if (!c.dead && c.idx == idx && c.flag == flag) return true;
    return false;
}

static void StartDiscoveryCall(uint8_t* storage, int idx, uint8_t flag, const CVector& pos, uint32_t now) {
    Call nc;
    nc.id = gNextCallId++; nc.idx = idx; nc.flag = flag;
    nc.due = 0; nc.dueSet = false; nc.dead = false;
    nc.phoneCheckAt = 0; nc.modelByUs = false; nc.phoneStarted = false;
    nc.phase = 0; nc.start = now;
    gCalls.push_back(nc);
    Call& ref = gCalls.back();
    StartTalk(ref, storage + (size_t)idx * gElemSize, now);
    Pending pd;
    memset(&pd, 0, sizeof(pd));
    pd.type = -1;                       // aviso de una escena: sin descripcion tuya
    pd.pos = pos; pd.created = now; pd.nCalls = 1; pd.calls[0] = ref.id; pd.direct = false;
    pd.snap.x = pos.x; pd.snap.y = pos.y; pd.snap.z = pos.z;
    if (gPending.size() >= 32) gPending.erase(gPending.begin());
    gPending.push_back(pd);
    LogC("[escena] un civil encontro la escena y llama a la policia");
}

// un civil a pie que llega y ve al muerto o la explosion (o escucha disparos) llama a la policia con la ubicacion, sin estrellas
static void ProcessSceneCands(uint8_t* storage, uint8_t* flags, int size, uint8_t* player, uint32_t now) {
    if (gSceneCands.empty()) return;
    for (size_t ci = 0; ci < gSceneCands.size();) {
        SceneCand c = gSceneCands[ci];
        if ((int32_t)(now - c.until) >= 0) { gSceneCands.erase(gSceneCands.begin() + ci); continue; }
        float radius = c.hear ? cfg.shotHearRadius : cfg.discoverRadius;
        int best[2] = { -1, -1 };
        float bd[2] = { 1e9f, 1e9f };
        for (int i = 0; i < size; i++) {
            if (flags[i] & 0x80) continue;
            uint8_t* p = storage + (size_t)i * gElemSize;
            if (p == player || !(*(float*)(p + PED_HEALTH) > 0.0f)) continue;
            int t = *(int*)(p + PED_TYPE);
            if (t != 4 && t != 5) continue;
            if (PedInVehicle(p) || PedHasActiveCall(i, flags[i])) continue;
            CVector wp; GetPos(p, wp);
            float dx = wp.x - c.pos.x, dy = wp.y - c.pos.y;
            float d = sqrtf(dx * dx + dy * dy);
            if (d > radius) continue;
            if (!c.hear && LineOfSight_fn) {   // tiene que ver la escena
                CVector a = { wp.x, wp.y, wp.z + 0.8f }, b = { c.pos.x, c.pos.y, c.pos.z + 0.8f };
                if (!LineOfSight_fn(a, b, true, false, false, false, false, false, false)) continue;
            }
            if (d < bd[0]) { bd[1] = bd[0]; best[1] = best[0]; bd[0] = d; best[0] = i; }
            else if (d < bd[1]) { bd[1] = d; best[1] = i; }
        }
        if (best[0] < 0) { ++ci; continue; }
        gSceneCands.erase(gSceneCands.begin() + ci);
        int n = RollCallers();
        for (int k = 0; k < n && k < 2; k++)
            if (best[k] >= 0) StartDiscoveryCall(storage, best[k], flags[best[k]], c.pos, now);
        if (n == 0) LogC("[escena] alguien encontro la escena pero no llamo");
    }
}

// choques con vehiculos de civiles: 30 a 45 % de que el conductor llame con los datos de tu vehiculo y tu rostro
static std::vector<void*> gHitSeen;

static void ProcessCollisions(uint8_t* storage, uint8_t* flags, int size, uint8_t* player, uint32_t now) {
    if (!cfg.hitCar || !gWantedPtr || !PedInVehicle(player)) return;
    uint8_t* myVeh = *(uint8_t**)(player + PED_VEHICLE);
    if (!myVeh) return;
    for (int i = 0; i < size; i++) {
        if (flags[i] & 0x80) continue;
        uint8_t* p = storage + (size_t)i * gElemSize;
        if (p == player || !(*(float*)(p + PED_HEALTH) > 0.0f)) continue;
        int t = *(int*)(p + PED_TYPE);
        if (t != 4 && t != 5) continue;
        if (!PedInVehicle(p)) continue;
        uint8_t* v = *(uint8_t**)(p + PED_VEHICLE);
        if (!v || v == myVeh) continue;
        if (*(void**)(v + VEH_DRIVER) != p) continue;             // solo el conductor
        if (*(void**)(v + VEH_LASTDAMAGE) != myVeh) continue;     // choco contra tu vehiculo
        bool seen = false;
        for (void* s : gHitSeen) if (s == v) { seen = true; break; }
        if (seen) continue;
        if (gHitSeen.size() >= 32) gHitSeen.erase(gHitSeen.begin());
        gHitSeen.push_back(v);
        int span = cfg.hitCarMax > cfg.hitCarMin ? cfg.hitCarMax - cfg.hitCarMin : 0;
        int chance = cfg.hitCarMin + (span ? rand() % (span + 1) : 0);
        if ((rand() % 100) >= chance || PedHasActiveCall(i, flags[i])) continue;
        Call nc;
        nc.id = gNextCallId++; nc.idx = i; nc.flag = flags[i];
        nc.due = 0; nc.dueSet = false; nc.dead = false;
        nc.phoneCheckAt = 0; nc.modelByUs = false; nc.phoneStarted = false;
        nc.phase = 0; nc.start = now;
        gCalls.push_back(nc);
        Call& ref = gCalls.back();
        StartTalk(ref, p, now);
        Pending pd;
        memset(&pd, 0, sizeof(pd));
        pd.self = gWantedPtr; pd.type = 8;   // conduccion temeraria
        GetPos(player, pd.pos);
        pd.created = now; pd.nCalls = 1; pd.calls[0] = ref.id; pd.snap = TakeSnapshot(player); pd.direct = true;
        if (gPending.size() >= 32) gPending.erase(gPending.begin());
        gPending.push_back(pd);
        LogC("[choque] el conductor del otro vehiculo llama a la policia con los datos de tu vehiculo y tu rostro");
    }
}

static uint32_t gLastCarCrime = 0;
static bool gSynthetic = false;

static void RegisterCrime_hook(void* self, int type, const CVector& pos, uint64_t ped, bool flag) {
    if (gInOrig) { RealRegisterCrime(self, type, pos, ped, flag); return; }
    if (self) gWantedPtr = self;
    if (type == CRIME_STEAL_CAR && !gSynthetic) gLastCarCrime = GameNow();
    if (!cfg.enabled) { DeliverCrime(self, type, pos, ped, flag); return; }

    uint8_t *storage = nullptr, *flags = nullptr; int size = 0;
    void* player = FindPlayerPed_fn ? FindPlayerPed_fn(0) : nullptr;
    if (!player || !GetPedPool(&storage, &flags, &size) || !CheckElemSize(storage, flags, size, player)) {
        // sin datos fiables: comportamiento original
        DeliverCrime(self, type, pos, ped, flag);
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
        if (!PedSeesPlayer(p, player, pp)) continue;
        if (cfg.lineOfSight && LineOfSight_fn) {
            CVector a = { wp.x, wp.y, wp.z + 0.6f };
            CVector b = { pp.x, pp.y, pp.z + 0.6f };
            if (!LineOfSight_fn(a, b, true, false, false, false, false, false, false)) continue;
        }
        if (isCop && gDarkNow && !RollFor(i, fl, 0x4E1647u, GameNow(), 100 - cfg.darkMissPercent)) continue;
        if (isCop) { copSees = true; break; }
        found[nFound] = i; foundFlag[nFound] = fl; foundDist[nFound] = sqrtf(d2); nFound++;
    }

    bool isTheft = (type == CRIME_STEAL_CAR);
    if (!isTheft) PanicFlee(storage, flags, size, player, pos, GameNow());   // en un robo de vehiculo la gente se queda viendo

    Snap snap = TakeSnapshot((const uint8_t*)player);

    if (copSees) {
        LogC("[crimen] tipo=%d zona=%s -> lo vio un POLICIA, aviso inmediato", type, zone);
        Learn(snap);
        DeliverCrime(self, type, pos, ped, flag);
        if (gInvest.active) ResolveInvestigation((const uint8_t*)player);
        return;
    }
    if (nFound == 0) {
        if (cfg.requireWitness) {
            LogC("[crimen] tipo=%d zona=%s -> sin testigos a pie, no se reporta", type, zone);
            if (IsViolentCrime(type)) AddSceneCand(pos, false);   // si alguien llega y ve la escena, llamara
        } else {
            DeliverCrime(self, type, pos, ped, flag);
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
    memset(&pd, 0, sizeof(pd));
    pd.self = self; pd.type = type; pd.pos = pos; pd.ped = ped; pd.flag = flag;
    pd.created = GameNow(); pd.nCalls = 0; pd.snap = snap;
    pd.direct = isTheft;    // el dueño del vehiculo da tu descripcion completa y la del vehiculo: sin investigacion
    uint32_t now = GameNow();

    // 1) testigos que ya estan llamando
    bool used[8] = { false, false, false, false, false, false, false, false };
    for (int k = 0; k < nFound && pd.nCalls < 8; k++) {
        for (auto& e : gCalls) {
            if (!e.dead && e.idx == found[k] && e.flag == foundFlag[k]) {
                pd.calls[pd.nCalls++] = e.id; used[k] = true; break;
            }
        }
    }
    // 2) quien llama: 20 % una persona, 10 % dos personas, el resto nadie (se tira cada pocos segundos)
    int budget = 0;
    if (pd.nCalls == 0 && (int32_t)(now - gCallRollUntil) >= 0) {
        gCallRollUntil = now + (uint32_t)cfg.callRollMs;
        budget = RollCallers();
        if (budget == 0) LogC("[testigos] vieron el crimen pero nadie llamo a la policia");
    }
    for (int k = 0; k < nFound && budget > 0 && pd.nCalls < 8; k++) {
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
        if (isTheft) {
            StartTalk(ref, wped, now);          // se queda viendo el robo y lo reporta
            mode = "se queda viendo el robo y lo reporta";
        } else if (cfg.phoneAnim && cfg.witnessFlee) {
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
        budget--;
        LogC("[testigo] peaton #%d a %.1f m empieza a llamar: %s", found[k], foundDist[k], mode);
    }
    // 3) si no se escogio a nadie pero ya hay llamadas en curso, el crimen se suma a ellas
    if (pd.nCalls == 0) {
        for (auto& e : gCalls) {
            if (!e.dead && pd.nCalls < 8) pd.calls[pd.nCalls++] = e.id;
        }
    }
    // 4) el resto de testigos huye (sin llamar); en un robo de vehiculo se quedan mirando
    if (isTheft) {
        for (int k = 0; k < nFound; k++) {
            if (used[k] || !SetLookFlag_fn) continue;
            SetLookFlag_fn(storage + (size_t)found[k] * gElemSize, player, false, false);
        }
    } else if (cfg.witnessFlee) {
        for (int k = 0; k < nFound; k++) {
            if (used[k] || FleeCooling(found[k], foundFlag[k], now)) continue;
            GiveFleeTask(storage + (size_t)found[k] * gElemSize, player);
            FleeMark(found[k], foundFlag[k], now);
        }
    }
    if (pd.nCalls == 0) {
        LogC("[crimen] tipo=%d zona=%s -> sin llamadas, no se reporta", type, zone);
        return;
    }
    LogC("[crimen] tipo=%d zona=%s -> %d testigo(s) vieron, %d llaman", type, zone, nFound, pd.nCalls);
    gPending.push_back(pd);
}

// los crimenes "inmediatos" (como matar a un policia) tambien pasan por los testigos
static void RegisterCrimeImm_hook(void* self, int type, const CVector& pos, uint64_t ped, bool flag) {
    if (gInOrig) { RegisterCrimeImm_orig(self, type, pos, ped, flag); return; }
    RegisterCrime_hook(self, type, pos, ped, flag);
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
    UpdatePolice();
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
            uint8_t* pl = FindPlayerPed_fn ? (uint8_t*)FindPlayerPed_fn(0) : nullptr;
            uint32_t lvlNow = pl ? ReadWantedLevel(pl) : 0;
            if (p.type < 0) {
                // un civil encontro una escena: investigan, pero no hay estrellas ni descripcion tuya
                AddToInvestigation(nullptr, -1, p.pos, 0, false, p.snap, now, false);
            } else if (cfg.investigate && lvlNow == 0 && !p.direct) {
                AddToInvestigation(p.self, p.type, p.pos, p.ped, p.flag, p.snap, now, true);   // primero investigan: zona azul
            } else {
                Learn(p.snap);
                DeliverCrime(p.self, p.type, p.pos, p.ped, p.flag);
                if (gInvest.active) ResolveInvestigation(pl);
            }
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

struct IconRect { uint8_t x, y, w, h, c; };
static const int ICON_GRID = 48;
static const IconRect ICON_HEAD[] = {{20,8,8,1,1},{20,9,9,1,1},{18,10,13,1,1},{18,11,14,1,1},{17,12,15,1,1},{16,13,16,1,1},{16,14,17,6,1},{16,20,16,1,1},{17,21,15,3,1},{18,24,13,1,1},{18,25,12,1,1},{19,26,11,1,1},{20,27,9,1,1},{21,28,7,1,1},{21,29,6,1,1},{18,33,2,1,1},{29,33,2,1,1},{18,34,3,1,1},{28,34,3,1,1},{14,35,21,2,1},{16,37,17,1,1},{18,38,13,1,1},{21,7,7,1,2},{28,8,1,1,2},{18,9,2,1,2},{29,9,2,1,2},{31,10,1,1,2},{17,11,1,1,2},{16,12,1,1,2},{32,11,1,3,2},{15,15,1,2,2},{16,21,1,3,2},{32,20,1,4,2},{17,24,1,1,2},{31,24,1,1,2},{18,26,1,1,2},{30,25,1,2,2},{19,27,1,1,2},{29,27,1,1,2},{20,28,1,1,2},{28,28,1,1,2},{27,29,1,1,2},{22,30,5,1,2},{18,32,2,1,2},{29,32,2,1,2},{20,33,1,1,2},{28,33,1,1,2},{16,34,2,1,2},{21,34,1,1,2},{26,34,2,1,2},{31,34,1,1,2},{13,35,1,2,2},{35,35,1,2,2},{14,37,2,1,2},{33,37,2,1,2},{16,38,2,1,2},{31,38,2,1,2}};
static const int ICON_HEAD_N = (int)(sizeof(ICON_HEAD) / sizeof(ICON_HEAD[0]));
static const IconRect ICON_HANGER[] = {{23,7,3,1,1},{21,8,7,1,1},{20,9,3,1,1},{26,9,2,1,1},{19,10,3,1,1},{20,11,1,1,1},{27,10,2,3,1},{27,13,1,1,1},{25,14,3,1,1},{24,15,3,1,1},{23,16,3,1,1},{23,17,2,1,1},{23,18,3,2,1},{22,20,5,1,1},{20,21,8,1,1},{19,22,4,1,1},{26,22,3,1,1},{17,23,5,1,1},{27,23,4,1,1},{16,24,5,1,1},{28,24,4,1,1},{15,25,5,1,1},{29,25,4,1,1},{14,26,5,1,1},{30,26,4,1,1},{12,27,6,1,1},{31,27,5,1,1},{12,28,4,1,1},{32,28,5,1,1},{10,29,5,1,1},{33,29,5,1,1},{9,30,4,1,1},{35,30,4,1,1},{9,31,3,1,1},{8,32,4,1,1},{36,31,4,2,1},{9,33,5,1,1},{16,33,16,1,1},{34,33,5,1,1},{10,34,29,1,1},{11,35,26,1,1},{23,6,3,1,2},{21,7,2,1,2},{26,7,1,1,2},{20,8,1,1,2},{23,9,3,1,2},{28,8,1,2,2},{18,10,1,1,2},{22,10,1,1,2},{26,10,1,1,2},{19,11,1,1,2},{21,11,1,1,2},{29,10,1,2,2},{26,12,1,2,2},{24,14,1,1,2},{28,13,1,2,2},{23,15,1,1,2},{27,15,1,1,2},{26,16,1,1,2},{25,17,1,1,2},{22,16,1,4,2},{26,19,1,1,2},{20,20,2,1,2},{27,20,1,1,2},{19,21,1,1,2},{28,21,1,1,2},{18,22,1,1,2},{23,22,3,1,2},{29,22,1,1,2},{16,23,1,1,2},{22,23,1,1,2},{25,23,2,1,2},{31,23,1,1,2},{15,24,1,1,2},{21,24,1,1,2},{26,24,2,1,2},{32,24,1,1,2},{14,25,1,1,2},{20,25,1,1,2},{27,25,2,1,2},{33,25,1,1,2},{13,26,1,1,2},{19,26,1,1,2},{29,26,1,1,2},{34,26,1,1,2},{30,27,1,1,2},{36,27,1,1,2},{11,28,1,1,2},{16,28,1,1,2},{31,28,1,1,2},{37,28,1,1,2},{9,29,1,1,2},{15,29,1,1,2},{38,29,1,1,2},{13,30,2,1,2},{33,30,2,1,2},{39,30,1,1,2},{8,30,1,2,2},{12,31,1,2,2},{35,31,1,2,2},{40,31,1,2,2},{8,33,1,1,2},{14,33,2,1,2},{32,33,2,1,2},{39,33,2,1,2},{8,34,2,1,2},{39,34,1,1,2},{10,35,1,1,2},{37,35,2,1,2},{11,36,26,1,2}};
static const int ICON_HANGER_N = (int)(sizeof(ICON_HANGER) / sizeof(ICON_HANGER[0]));
static const IconRect ICON_CAR[] = {{15,10,18,1,1},{14,11,20,1,1},{13,12,3,1,1},{32,12,3,1,1},{12,13,3,1,1},{33,13,3,1,1},{12,14,2,2,1},{34,14,2,2,1},{7,16,7,1,1},{34,16,7,1,1},{7,17,6,1,1},{35,17,6,1,1},{8,18,4,1,1},{36,18,4,1,1},{9,19,3,1,1},{36,19,3,1,1},{9,20,4,1,1},{16,20,16,1,1},{35,20,4,1,1},{9,21,30,1,1},{8,22,32,1,1},{7,23,34,1,1},{7,24,3,1,1},{16,24,16,1,1},{38,24,3,1,1},{7,25,2,3,1},{17,25,14,3,1},{39,25,2,3,1},{7,28,3,1,1},{16,28,16,1,1},{38,28,3,1,1},{7,29,34,3,1},{7,32,7,1,1},{34,32,7,1,1},{7,33,6,3,1},{35,33,6,3,1},{15,9,18,1,2},{14,10,1,1,2},{33,10,1,1,2},{13,11,1,1,2},{34,11,1,1,2},{12,12,1,1,2},{16,12,16,1,2},{35,12,1,1,2},{15,13,1,1,2},{32,13,1,1,2},{10,15,2,1,2},{14,14,1,2,2},{33,14,1,2,2},{36,15,2,1,2},{6,16,1,2,2},{13,17,1,1,2},{34,17,1,1,2},{41,16,1,2,2},{6,18,2,1,2},{40,18,2,1,2},{12,18,1,2,2},{35,18,1,2,2},{13,20,3,1,2},{32,20,3,1,2},{8,19,1,3,2},{39,19,1,3,2},{6,22,2,1,2},{40,22,2,1,2},{13,24,3,1,2},{32,24,3,1,2},{9,25,1,3,2},{16,25,1,3,2},{31,25,1,3,2},{38,25,1,3,2},{10,28,6,1,2},{32,28,6,1,2},{14,32,20,1,2},{6,23,1,13,2},{13,33,1,3,2},{34,33,1,3,2},{41,23,1,13,2},{7,36,6,1,2},{35,36,6,1,2}};
static const int ICON_CAR_N = (int)(sizeof(ICON_CAR) / sizeof(ICON_CAR[0]));
static const IconRect ICON_GUN[] = {{12,12,29,1,1},{11,13,30,2,1},{10,15,31,4,1},{11,19,13,1,1},{30,19,5,1,1},{39,19,1,1,1},{31,20,2,3,1},{12,20,10,4,1},{31,23,1,1,1},{12,24,11,1,1},{29,24,3,1,1},{11,25,20,1,1},{10,26,20,1,1},{10,27,10,2,1},{9,29,11,1,1},{8,30,11,2,1},{8,32,10,1,1},{7,33,11,1,1},{8,34,9,1,1},{12,11,29,1,2},{11,12,1,1,2},{10,13,1,2,2},{9,16,1,3,2},{41,12,1,7,2},{10,19,1,1,2},{24,19,6,1,2},{35,19,4,1,2},{40,19,2,1,2},{11,20,1,1,2},{22,20,2,1,2},{30,20,1,1,2},{33,20,2,1,2},{22,21,1,1,2},{11,23,1,1,2},{30,22,1,2,2},{10,24,2,1,2},{23,24,6,1,2},{32,23,1,2,2},{10,25,1,1,2},{31,25,1,1,2},{30,26,1,1,2},{9,27,1,1,2},{20,27,10,1,2},{8,28,2,1,2},{8,29,1,1,2},{19,30,1,2,2},{7,31,1,2,2},{6,33,1,1,2},{18,32,1,2,2},{6,34,2,1,2},{17,34,1,1,2},{7,35,11,1,2}};
static const int ICON_GUN_N = (int)(sizeof(ICON_GUN) / sizeof(ICON_GUN[0]));

enum { ICON_APPEARANCE = 0, ICON_ATTIRE = 1, ICON_VEHICLE = 2, ICON_WEAPON = 3 };

// iconos redondos rojos de la imagen de referencia (circulo + simbolo blanco)
static void DrawIcon(int kind, float cx, float cy, float R) {
    const CRGBA ring = { 150, 45, 42, 255 };
    const CRGBA fill = { 112, 28, 30, 255 };
    const CRGBA w1 = { 255, 255, 255, 255 };
    const CRGBA w2 = { 255, 255, 255, 150 };
    FillCircle(cx, cy, R, ring);
    FillCircle(cx, cy, R * 0.94f, fill);
    const IconRect* rs = nullptr; int n = 0;
    switch (kind) {
        case ICON_APPEARANCE: rs = ICON_HEAD;   n = ICON_HEAD_N;   break;
        case ICON_ATTIRE:     rs = ICON_HANGER; n = ICON_HANGER_N; break;
        case ICON_VEHICLE:    rs = ICON_CAR;    n = ICON_CAR_N;    break;
        case ICON_WEAPON:     rs = ICON_GUN;    n = ICON_GUN_N;    break;
    }
    float s = (2.0f * R) / (float)ICON_GRID;
    float ox = cx - R, oy = cy - R;
    for (int i = 0; i < n; i++) {
        const IconRect& r = rs[i];
        FillRect(ox + r.x * s, oy + r.y * s, ox + (r.x + r.w) * s + 0.4f, oy + (r.y + r.h) * s + 0.4f, r.c == 1 ? w1 : w2);
    }
}

static const uint8_t* gHudPlayerPtr = nullptr;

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
    uint32_t level = *(const uint32_t*)(w + WANTED_STARS);
    return level > 6 ? 0 : level;
}

// zona de busqueda: el propio juego pinta el area (rectangulo del barrio) en el radar y en el mapa grande
// azul marino = investigando | roja = te buscan (y crece con el nivel del delito)
static void DrawSearchZones(bool inMenu) {
    if (!cfg.searchZone || !DrawAreaOnRadar_fn) return;
    float pulse = 0.8f + 0.2f * sinf((float)GameNow() * 0.004f);
    const std::vector<ZoneRect>* zs = nullptr;
    float margin = 0.0f;
    CRGBA base = { 230, 20, 20, 255 };
    if (gInvest.active && !gInvest.zones.empty()) {
        zs = &gInvest.zones;
        base = CRGBA{ 20, 55, 150, 255 };
    } else if (!gZones.empty() && (gPrevLevel > 0 || (int32_t)(GameNow() - gZoneUntil) < 0)) {
        zs = &gZones;
        margin = ZoneMargin(gPrevLevel > (int)gZoneLevel ? (uint32_t)gPrevLevel : gZoneLevel);
        // parpadea de rojo y azul mientras la policia sabe donde estas y te persigue
        if (gChasing && gPrevLevel > 0 && ((GameNow() / 450) & 1)) base = CRGBA{ 20, 55, 150, 255 };
    }
    if (!zs) return;
    for (size_t i = 0; i < zs->size(); i++) {
        const ZoneRect& z = (*zs)[i];
        float fade = (i == 0) ? 1.0f : 0.55f;
        float al = (float)cfg.searchAlpha * pulse * fade;
        if (al > 255.0f) al = 255.0f;
        CRGBA col = base;
        col.a = (uint8_t)al;
        CRectF r = { z.x1 - margin, z.y2 + margin, z.x2 + margin, z.y1 - margin };
        DrawAreaOnRadar_fn(r, col, inMenu);
    }
    if (!gZoneLogged) { gZoneLogged = true; Log("zona de busqueda dibujada (%u zona(s), mapa=%d)", (unsigned)zs->size(), (int)inMenu); }
}

static bool DrawPoliceIcons(const uint8_t* player, float W, float H, uint32_t level) {
    if (!cfg.icons || !DrawRect_fn) return false;

    // que iconos se muestran ahora (se apagan si cambias de ropa, guardas el arma o bajas del vehiculo)
    int icons[4]; int n = 0;
    uint32_t curAttire = 0, curApp = 0;
    bool clothes = ClothesKeys(player, curAttire, curApp);
    bool okApp = gKnow.appearance && clothes && curApp == gKnow.appKey;
    bool okAtt = gKnow.attire && clothes && curAttire == gKnow.attireKey;
    bool inVeh = PedInVehicle(player);
    bool okVeh = VehMatchesKnown(gKnow, player);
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
        return false;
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
    return true;
}

// ---------- flechas sobre la cabeza (en forma de flecha ancha con muesca, como el dibujo) ----------
static const int HEART_N = 22;
static const float HEART[22][4] = {
    { 0.000f, 0.000f, 0.000f, 0.000f },
    { 0.000f, 0.000f, 0.000f, 0.000f },
    { -0.965f, -0.673f, 0.678f, 0.970f },
    { -0.985f, -0.490f, 0.495f, 0.990f },
    { -0.995f, -0.302f, 0.307f, 1.000f },
    { -0.995f, -0.089f, 0.094f, 1.000f },
    { -0.995f, 1.000f, 0.000f, 0.000f },
    { -0.995f, 1.000f, 0.000f, 0.000f },
    { -0.995f, 1.000f, 0.000f, 0.000f },
    { -0.995f, 1.000f, 0.000f, 0.000f },
    { -0.995f, 1.000f, 0.000f, 0.000f },
    { -0.985f, 0.990f, 0.000f, 0.000f },
    { -0.970f, 0.975f, 0.000f, 0.000f },
    { -0.936f, 0.941f, 0.000f, 0.000f },
    { -0.861f, 0.866f, 0.000f, 0.000f },
    { -0.757f, 0.762f, 0.000f, 0.000f },
    { -0.634f, 0.639f, 0.000f, 0.000f },
    { -0.520f, 0.525f, 0.000f, 0.000f },
    { -0.411f, 0.416f, 0.000f, 0.000f },
    { -0.297f, 0.302f, 0.000f, 0.000f },
    { -0.188f, 0.193f, 0.000f, 0.000f },
    { -0.059f, 0.064f, 0.000f, 0.000f },
};

static void DrawHeartLayer(float cx, float cy, float halfW, float H, float scale, const CRGBA& c) {
    float top = cy - H * 0.5f * scale;
    float rh = H * scale / (float)HEART_N;
    for (int r = 0; r < HEART_N; r++) {
        float y0 = top + rh * (float)r;
        float y1 = y0 + rh + 0.6f;
        if (HEART[r][1] > HEART[r][0])
            FillRect(cx + HEART[r][0] * halfW * scale, y0, cx + HEART[r][1] * halfW * scale, y1, c);
        if (HEART[r][3] > HEART[r][2])
            FillRect(cx + HEART[r][2] * halfW * scale, y0, cx + HEART[r][3] * halfW * scale, y1, c);
    }
}

// azul brillante para policias (todo el mismo azul, tambien la parte difuminada); amarilla para testigos que llaman.
// La del policia se pone toda blanca cuando pareces sospechoso y parpadea segun el nivel.
static void DrawArrow(float cx, float tipY, float sz, bool yellow, bool white) {
    CRGBA base = yellow ? CRGBA{ 250, 196, 20, 255 } : (white ? CRGBA{ 255, 255, 255, 255 } : CRGBA{ 55, 120, 245, 255 });
    float H = sz, halfW = sz * 0.58f;
    float cy = tipY - H * 0.5f;
    static const float sc[3] = { 1.50f, 1.32f, 1.16f };
    static const uint8_t ga[3] = { 20, 36, 62 };
    for (int k = 0; k < 3; k++) { CRGBA g = base; g.a = ga[k]; DrawHeartLayer(cx, cy, halfW, H, sc[k], g); }
    DrawHeartLayer(cx, cy, halfW, H, 1.0f, base);
}

static bool gArrowLogged = false;

// velocidad del parpadeo del borde: 0 fijo | 1 lento | 2 medio | 3 rapido (segun lo sospechoso que pareces)
static bool ArrowFlash(int level, uint32_t now) {
    float f = level == 1 ? 1.4f : (level == 2 ? 2.8f : (level >= 3 ? 5.5f : 0.0f));
    if (f <= 0.0f) return false;
    return sinf((float)now * 0.001f * 6.2832f * f) > 0.0f;
}

static bool ArrowForPed(uint8_t* storage, uint8_t* flags, int size, int idx, uint8_t flag, bool yellow, int level,
                        float W, float H, const CVector& pp, uint32_t now) {
    if (idx < 0 || idx >= size || flags[idx] != flag) return false;
    uint8_t* p = storage + (size_t)idx * gElemSize;
    if (!(*(float*)(p + PED_HEALTH) > 0.0f)) return false;
    CVector wp; GetPos(p, wp);
    // no se ve a traves de paredes
    if (cfg.arrowLOS && LineOfSight_fn) {
        CVector a = { pp.x, pp.y, pp.z + 0.8f }, b = { wp.x, wp.y, wp.z + 0.8f };
        if (!LineOfSight_fn(a, b, true, false, false, false, false, false, false)) return false;
    }
    CVector above = { wp.x, wp.y, wp.z + 1.25f }, out = { 0, 0, 0 };
    float w = 0.0f, h = 0.0f;
    if (!CalcScreen_fn(above, &out, &w, &h, true, true)) return false;
    if (out.x < 0.0f || out.x > W || out.y < 0.0f || out.y > H) return false;
    float dx = wp.x - pp.x, dy = wp.y - pp.y, dz = wp.z - pp.z;
    float dist = sqrtf(dx * dx + dy * dy + dz * dz);
    float scale = 16.0f / (dist + 6.0f);
    if (scale < 0.55f) scale = 0.55f;
    if (scale > 1.15f) scale = 1.15f;
    float sz = 0.034f * H * scale;
    if (!gArrowLogged) {
        gArrowLogged = true;
        Log("flecha: pantalla (%.0f,%.0f) de %.0fx%.0f tam=%.1f", out.x, out.y, W, H, sz);
    }
    DrawArrow(out.x, out.y - sz * 0.15f, sz, yellow, ArrowFlash(level, now));
    return true;
}

static bool DrawPoliceArrows(float W, float H) {
    if (!cfg.arrows || !CalcScreen_fn || !DrawRect_fn || !gHudPlayerPtr) return false;
    uint8_t *storage = nullptr, *flags = nullptr; int size = 0;
    if (!gElemSize || !GetPedPool(&storage, &flags, &size)) return false;
    uint32_t now = GameNow();
    CVector pp; GetPos(gHudPlayerPtr, pp);
    bool drew = false;
    for (const auto& a : gCopArrows)
        drew = ArrowForPed(storage, flags, size, a.idx, a.flag, false, a.level, W, H, pp, now) || drew;
    for (const auto& c : gCalls) {
        if (c.dead) continue;
        drew = ArrowForPed(storage, flags, size, c.idx, c.flag, true, 0, W, H, pp, now) || drew;
    }
    return drew;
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
    bool drew = false;
    if (cfg.debugBox) { DrawDebugMatrix(n); drew = true; }
    if (cfg.drawPoint == n && gHudLevel > 0 && gHudPlayer)
        drew = DrawPoliceIcons(gHudPlayer, gHudW, gHudH, gHudLevel) || drew;
    if (cfg.drawPoint == n && gHudPlayer)
        drew = DrawPoliceArrows(gHudW, gHudH) || drew;
    if (drew) FlushSprites();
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
                bool any = gKnow.weapon || gKnow.vehicle || gKnow.attire || gKnow.appearance;
                if (any && (gPrevLevel > 0 || (int32_t)(now - gLastLearn) > 8000)) {
                    if (gPrevLevel > 0) SaveColdMemory((uint32_t)gPrevLevel);
                    gKnow = Knowledge();   // la zona de busqueda se queda (ya no hay estrellas ni iconos)
                }
            }
            gPrevLevel = (int)level;
            const int* rs = (const int*)(gBase + OFF_RSGLOBAL);
            float W = (float)rs[RSGLOBAL_WIDTH / 4];
            float H = (float)rs[RSGLOBAL_HEIGHT / 4];
            if (W >= 100.0f && H >= 100.0f && W <= 10000.0f && H <= 10000.0f) {
                gHudW = W; gHudH = H; gHudLevel = level; gHudPlayer = player; gHudPlayerPtr = player;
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
    Log("SAAI64 v1.0 (escenas, choques, disparos, identificacion por porcentajes, estado guardado)");
    srand((unsigned)time(nullptr));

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
    Log("config: Suspicion=%d Arrows=%d Search=%d EscalateMs=%d HideMs=%d LoseMs=%d MemoryMs=%d HearRadius=%.0f",
        cfg.suspicion, cfg.arrows, cfg.search, cfg.escalateMs, cfg.hideMs, cfg.loseMs, cfg.memoryMs, cfg.hearRadius);
    Log("config: Investigate=%d InvestMs=%d Patrols=%d Response=%d ExtraPatrols=%d ZoneGrow=%.0f Night=%d Scene=%d SearchWalk=%d",
        cfg.investigate, cfg.investMs, cfg.patrols, cfg.response, cfg.extraPatrols, cfg.zoneGrow, cfg.night, cfg.scene, cfg.searchWalk);
    Log("config: PanicFlee=%d PanicRadius=%.0f FleeTimeMs=%d VehicleChance=%d FootChance=%d ArrowLOS=%d",
        cfg.panicFlee, cfg.panicRadius, cfg.fleeTimeMs, cfg.vehChance, cfg.footChance, cfg.arrowLOS);
    Log("config: ZoneMinMs=%d ZonePerStarMs=%d DarkMissPercent=%d CopRadius=%.0f", cfg.zoneMinMs, cfg.zonePerStarMs, cfg.darkMissPercent, cfg.copRadius);
    Log("config: Call1=%d Call2=%d Discover=%d HitCar=%d StayStarMs=%d Shots=%d SaveState=%d HookImm=%d",
        cfg.call1Percent, cfg.call2Percent, cfg.discover, cfg.hitCar, cfg.stayStarMs, cfg.shots, cfg.saveState, cfg.hookImm);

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
    GenCar_fn = (GenCar_t)FindFn("CCarCtrl::GenerateOneEmergencyServicesCar",
        "_ZN8CCarCtrl30GenerateOneEmergencyServicesCarEj7CVector", OFF_GENCAR);
    AimCtor_fn = (AimCtor_t)FindFn("CTaskComplexGoToPointAiming::ctor",
        "_ZN27CTaskComplexGoToPointAimingC2EiRK7CVectorP7CEntityS1_ff", OFF_AIMTASK);
    StandCtor_fn = (StandCtor_t)FindFn("CTaskSimpleStandStill::ctor",
        "_ZN21CTaskSimpleStandStillC2Eibbf", OFF_STANDTASK);
    Lights_fn = (Lights_t)FindFn("CPointLights::GenerateLightsAffectingObject",
        "_ZN12CPointLights31GenerateLightsAffectingObjectEPK7CVectorPfP7CEntity", OFF_LIGHTS);
    SetWanted_fn = (SetWanted_t)FindFn("CWanted::SetWantedLevel",
        "_ZN7CWanted14SetWantedLevelEi", OFF_SETWANTED);
    SetWantedNoDrop_fn = (SetWanted_t)FindFn("CWanted::SetWantedLevelNoDrop",
        "_ZN7CWanted20SetWantedLevelNoDropEi", OFF_SETWANTED_NODROP);
    CalcScreen_fn = (CalcScreen_t)FindFn("CSprite::CalcScreenCoors",
        "_ZN7CSprite15CalcScreenCoorsERK5RwV3dPS0_PfS3_bb", OFF_CALCSCREEN);
    SetLookFlag_fn = (SetLookFlag_t)FindFn("CPed::SetLookFlag",
        "_ZN4CPed11SetLookFlagEP7CEntitybb", OFF_SETLOOKFLAG);
    SetLookTimer_fn = (SetLookTimer_t)FindFn("CPed::SetLookTimer",
        "_ZN4CPed12SetLookTimerEj", OFF_SETLOOKTIMER);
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
    void* rci = FindFn("CWanted::RegisterCrime_Immediately",
        "_ZN7CWanted23RegisterCrime_ImmediatelyE10eCrimeTypeRK7CVectoryb", OFF_REGISTERCRIME_IMM);
    void* hd = FindFn("CHud::Draw", "_ZN4CHud4DrawEv", OFF_HUD_DRAW);
    void* hr = FindFn("CHud::DrawRadar", "_ZN4CHud9DrawRadarEv", OFF_HUD_DRAWRADAR);
    void* hgo = FindFn("CRadar::DrawRadarGangOverlay", "_ZN6CRadar20DrawRadarGangOverlayEb", OFF_GANGOVERLAY);

    HookFn("RegisterCrime", rc, (void*)RegisterCrime_hook, (void**)&RegisterCrime_orig);
    HookFn("UpdateEachFrame", uf, (void*)UpdateEachFrame_hook, (void**)&UpdateEachFrame_orig);
    if (cfg.hookImm) HookFn("RegisterCrime_Immediately", rci, (void*)RegisterCrimeImm_hook, (void**)&RegisterCrimeImm_orig);
    HookFn("CHud::Draw", hd, (void*)HudDraw_hook, (void**)&HudDraw_orig);
    HookFn("CHud::DrawRadar", hr, (void*)HudRadar_hook, (void**)&HudRadar_orig);
    HookFn("CRadar::DrawRadarGangOverlay", hgo, (void*)GangOverlay_hook, (void**)&GangOverlay_orig);
    Log("listo");
}
