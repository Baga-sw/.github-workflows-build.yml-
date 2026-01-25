#include <pthread.h>
#include <jni.h>
#include <Includes/obfuscate.h>
#include "Includes/Utils.h"
#include "Includes/Chams.h"
#include "Canvas/ESP.h"
#include "Canvas/Bools.h"
#include <random>
#include "Canvas/StructsCommon.h"

#include "ByNameModding/Tools.h"
#include "ByNameModding/fake_dlfcn.h"
#include "ByNameModding/Il2Cpp.h"

#include <Substrate/SubstrateHook.h>
#include <Substrate/CydiaSubstrate.h>

#include "KittyMemory/MemoryPatch.h"
#include "PlayersManager.h"
#include <random>
#include "Includes/MonoString.h"

#define libName "libil2cpp.so"



extern "C" {

JNIEXPORT jstring  JNICALL Java_Weave_Main_getTitleName(JNIEnv *env, jobject activityObject) {
	return env->NewStringUTF(OBFUSCATE("t.me/MagicCheats"));
}
JNIEXPORT jstring  JNICALL Java_Weave_Main_getTiled(JNIEnv *env, jobject activityObject) {
	return env->NewStringUTF(OBFUSCATE("CLOSE"));
}

ESP espOverlay;
Color LineColor = Color::White();
Color BoxColor = Color::Blue();
int LineThickness = 2;

bool chams = false;
bool wireframe = false;
bool outline = false;
bool glow = false;
bool shading = false;
bool rainbow = false;
std::string get_weapon_text(int wid) {
    std::string text;
    switch (wid) {
        case -1:
            text = "None";
            break;
        case 1:
            text = "Iron Axe";
            break;
        case 0:
            text = "Stone Hatchet";
            break;
        case 2:
            text = "Pickaxe";
            break;
        case 3:
            text = "Revolver";
            break;
        case 4:
            text = "ShotGun";
            break;
        case 5:
            text = "Riffle";
            break;
        case 6:
            text = "Automatic Rifle";
            break;
        case 7:
            text = "Bone";
            break;
        case 8:
            text = "Spear";
            break;
        case 9:
            text = "Iron Spear";
            break;
        case 10:
            text = "Bow";
            break;
        case 11:
            text = "Torch";
            break;
        case 12:
            text = "Building Plan";
            break;
        case 13:
            text = "Rocket Launcher";
            break;
        case 14:
            text = "Building Hammer";
            break;
        default:
            text = std::to_string(wid);
            break;
    }
    return text;
}
bool EspEn;
bool Tracer;
bool Box;
bool Distance;
bool IgnoreFriends;
bool Telekill;
bool MagicBullet;
bool AimKill;
bool Kick;
bool AntiDeath;
bool CrouchSpeed;
bool BigEnemy = false;
bool GravityHack;
bool Unbr;
bool TpCity;
bool Tpme;
bool Counter;
bool cup;
bool cown;
bool crashbow;
bool aimothers;
bool anticrash;
bool aimtools;
bool dudant;
bool EspName;
bool InfiniteBullet;
bool AimToolsa;
bool cdef;
bool kickenemy;
bool Weapon;
bool antirally = false;
bool EspDura;
bool PickupDistance;
bool PickupName;
bool TpSafe;
bool Testf;
bool AntiKick;
bool JumpHack;
int TeleDistance;
int AimDelay;
int MaxHealth;
int Speed;
int Gravity;
int oneshot = 1;
bool TpRad;
int JumpValue;
int MagicDistance;
int AimTrigger = 0;
bool waterh;
int AimDistance;
bool AirJump;
int CrashDistance;
int headch;
bool RockTracer;
bool RockDistance;
bool Unlo;
bool EnemyScale;
bool HeadScale;
int ScaleHead;
bool PlayerPos;
int xab;
int yab;
int zab;
bool FrogHack;
bool needsave = true;
int ScaleEnemy;
bool daan;
Vector3 xb;
Vector3 yb;
Vector3 zb;
bool RockName;
bool cowm;
bool cum;
bool celm;
bool crigm;
bool cfwm;
bool cbwm;
bool dudaa;
bool needfly = true;
bool donat;
int bodych;
int nonech;

bool (*get_local)(void *instance);
void (*set_localScale)(void *transform, Vector3 scale);
void *(*get_transform)(void *instance);
void (*set_position)(void *Transform, Vector3 pos);
Vector3 (*get_position)(void *instance);
Vector3 (*WorldToScreenPoint)(void *camera, Vector3 position);
float (*get_health)(void *player);
void *(*get_camera)();
float (*get_time)();
std::default_random_engine generator;
std::uniform_int_distribution<int> distribution(1, 100);

void *localPlayer = NULL;
void *Enemy = NULL;


Vector3 getPos(void *transform) {
 if(transform != NULL) {
     return get_position(get_transform(transform));
   }
} 

void (*FPHitScan_Update)(void *obj, void *Cam);
void _FPHitScan_Update(void *obj, void *Cam) {
    if (obj != NULL) {
        
        void* NetworkBehaviour = *(void**)((uint64_t)localPlayer + 0x84);
    int wid = *(int*)((uint64_t)NetworkBehaviour + 0x68);
    
        if (InfiniteBullet && wid == 4) {
            *(int *) ((uint64_t) obj + 0x74) = 5;
        } else {
            *(int *) ((uint64_t) obj + 0x74) = 1;
        }
    }
    FPHitScan_Update(obj, Cam);
}

void (*old_CCD)(...);
void CCD(void *player) {
    
    if(FrogHack) {
        *(float *) ((uint64_t)player + 0x4C) = -2;  
    } else {
        *(float *) ((uint64_t)player + 0x4C) = 0.17;  
    }
    
    if(GravityHack && !daan && !PlayerPos) {
        *(float *) ((uint64_t)player + 0xAC) = Gravity;  
   } else{
       if(!PlayerPos && !daan){
        *(float *) ((uint64_t)player + 0xAC) = 20;  
    }
    }
    
    
    if (PlayerPos) {
         *(float *) ((uint64_t)player + 0xAC) = 0; 
    } else {
        if(Gravity > 1 && GravityHack && !daan && !PlayerPos){
            *(float *) ((uint64_t)player + 0xAC) = Gravity;  
        } else {
            if(!daan && !PlayerPos){
             *(float *) ((uint64_t)player + 0xAC) = 20;  
        }
    }
    }
    
    if (Telekill && daan != false) {
         *(float *) ((uint64_t)player + 0xAC) = 1;  
    } else {
        if(Gravity > 1 && GravityHack && !PlayerPos){
            *(float *) ((uint64_t)player + 0xAC) = Gravity;  
        } else {
            if(!PlayerPos && !daan){
             *(float *) ((uint64_t)player + 0xAC) = 20;  
        }
        }
    }
    
    if(JumpHack) {
        *(float *) ((uint64_t)player + 0x74) = JumpValue;    
    } else{
        *(float *) ((uint64_t)player + 0x74) = 0.80;    
    }
    
    if(CrouchSpeed) {
      *(float *) ((uint64_t)player + 0x80) = Speed; 
    } else {
        *(float *) ((uint64_t)player + 0x80) = 0.7; 
    }
    
  return old_CCD(player);
}


void (*old_onDestroy)(...);
void onDestroy(void *player) {
    if (player != NULL) {
        old_onDestroy(player);
        players.clear();
    }
}

int framecount = 0;
bool aimKill = 0;
int aimKillConfigAlvo = 0;
int maxAimKillDistance = 210;
void (*SimulationHelper)(void*);
void _SimulationHelper(void* _this){
    if(MagicBullet){
    SimulationHelper(_this);
    framecount = *(int*)((long)_this + 0x48);
  }
}

void (*CmdVerifyHit)(void*,int,bool, int, int,int);
void _CmdVerifyHit(void* z,int a, bool b, int c,int d, int e){
    CmdVerifyHit(z,a,b,c,d,e);
}

void (*CmdTryLaunch)(void*,int,Vector3, Vector3,int);
void _CmdTryLaunch(void* z,int a, Vector3 b, Vector3 c,int d){
    CmdTryLaunch(z,a,b,c,d);
}

float m_MinTimeBetweenShots = 0.0;
float m_NextTimeCanFire = 0;
void (*CmdVerifyShot)(void*, int, bool, int, int, Vector3, Vector3, int);
void _CmdVerifyShot(void* z, int a, bool b, int x, int c, Vector3 d, Vector3 g, int u) {
    if(MagicBullet){
        float closestDistance = std::numeric_limits<float>::max();
        void* closestPlayer = nullptr;

        for (int i = 0; i < players.size(); i++) {
            float playerDistance = Vector3::Distance(get_position(get_transform(localPlayer)), get_position(get_transform(players[i])));
            if (playerDistance < closestDistance) {
                bool skipPlayer = false;
                if (IgnoreFriends) {
                    void* ClassNickLabel = *(void**)((uint64_t)players[i] + 0xA0);
                    bool IsFriend = *(bool*)((uint64_t)ClassNickLabel + 0x44);
                    if (IsFriend) {
                        skipPlayer = true;
                    }
                }
                if (!skipPlayer) {
                    closestDistance = playerDistance;
                    closestPlayer = players[i];
                }
            }
        }

        if (closestPlayer != nullptr) {
            void* playerDeath = *(void**)((uint64_t)closestPlayer + 0x58);
            bool death = *(bool*)((uint64_t)playerDeath + 0x84);

            void* MyWeapon = *(void**)((uint64_t)localPlayer + 0x84);
            int weapon = *(int*)((uint64_t)MyWeapon + 0x68);

            Vector3 myPos = get_position(get_transform(localPlayer));
            Vector3 enemyPos = get_position(get_transform(closestPlayer));
            
            void* NetworkBehaviour = *(void**)((uint64_t)closestPlayer + 0x24);
            int iduser = *(int*)((uint64_t)NetworkBehaviour + 0x14);
            float distance = Vector3::Distance(myPos, enemyPos);
            if (closestPlayer != localPlayer && MyWeapon != NULL && weapon != -1 && iduser != 0 && !death && distance <= 179) {
        int random_num = distribution(generator);
        if (distance < MagicDistance) {
            if (random_num <= headch) {
                
                CmdVerifyShot(MyWeapon, weapon, true, iduser, 2, enemyPos + Vector3(0, 1.25f, 0), (enemyPos - myPos), framecount);
           
            } else if (random_num <= headch + bodych) {
                CmdVerifyShot(MyWeapon, weapon, true, iduser, 1, enemyPos + Vector3(0, 0.5f, 0), (enemyPos - myPos), framecount);
            } else if (random_num <= headch + bodych + nonech) {
    CmdVerifyShot(MyWeapon, weapon, false, -999, 0, Vector3(229229, 99999, 0), Vector3(0,0,0), framecount);
}

            
        }
    }
    }
   
    } else {
        CmdVerifyShot(z, a, b, x, c, d, g, u);
    }
}
void (*old_playeru)(...);
void playeru(void *player) {
    if (player != NULL) {   
    int health = get_health(player);
    
  if(AntiDeath){
        if(health <=  MaxHealth){
        set_position(get_transform(localPlayer), Vector3(999, 99999, 999));
    }
    }
    
    if(get_local(player)) {
      localPlayer = player;
    } else {
      Enemy = player;      
    }
       
    
    float distance = Vector3::Distance(getPos(localPlayer), getPos(player));
    

if (Kick) {
            set_position(get_transform(localPlayer), Vector3(99999, 99999, 99999));
        }
        
     if(TpRad){
            Vector3 myLoc = get_position(get_transform(localPlayer));
            set_position(get_transform(localPlayer),
                         Vector3(1010, 41,
                                 408));
        }
    if(TpCity){
            Vector3 myLoc = get_position(get_transform(localPlayer));
            set_position(get_transform(localPlayer),
                         Vector3(-316.534637, 12.762141,
                                 18.368320));
        }
        
     if(Tpme){
            Vector3 myLoc = get_position(get_transform(localPlayer));
            set_position(get_transform(localPlayer),
                         Vector3(59.809055, 15.58343,
                                 -749.817261));
        }
     if(TpSafe){
            set_position(get_transform(localPlayer),
                         Vector3(-283,12,10));
 }
        
        if (PlayerPos) {
    if (needsave) {
        Vector3 myLoc = get_position(get_transform(localPlayer));
        xb = Vector3(myLoc.x, 0, 0); // Assign the x component of myLoc to xb
        yb = Vector3(0, myLoc.y, 0); // Assign the y component of myLoc to yb
        zb = Vector3(0, 0, myLoc.z); // Assign the z component of myLoc to zb
        needsave = false;
    }
    
    if (cowm) {
        yb.y -= 0.02f; // Move downward
    }

    if (cum) {
        yb.y += 0.02f; // Move upward
    }

    if (celm) {
        xb.x -= 0.02f; // Move left
    }

    if (crigm) {
        xb.x += 0.02f; // Move right
    }

    if (cfwm) {
        zb.z -= 0.02f; // Move backward
    }

    if (cbwm) {
        zb.z += 0.02f; // Move forward
    }

    set_position(get_transform(localPlayer), Vector3(xb.x, yb.y, zb.z)); // Update element's position

} else {
    needsave = true;
}
}

if(Enemy) {   
    float closestDistance = std::numeric_limits<float>::max();
        void* closestPlayer = nullptr;

        for (int i = 0; i < players.size(); i++) {
            float playerDistance = Vector3::Distance(get_position(get_transform(localPlayer)), get_position(get_transform(players[i])));
            if (playerDistance < closestDistance) {
                bool skipPlayer = false;
                void* dhandler = *(void**)((uint64_t)players[i] + 0x58);
                bool isDead = *(bool*)((uint64_t)dhandler + 0x84);
                if(isDead){
                    skipPlayer = true;
                }
                if (IgnoreFriends) {
                    void* ClassNickLabel = *(void**)((uint64_t)players[i] + 0xA0);
                    bool IsFriend = *(bool*)((uint64_t)ClassNickLabel + 0x44);
                    if (IsFriend) {
                        skipPlayer = true;
                    }
                }
                if (!skipPlayer) {
                    closestDistance = playerDistance;
                    closestPlayer = players[i];
                }
            }
        }
        
        if (closestPlayer != nullptr) {
        
        void* playerDeath = *(void**)((uint64_t)closestPlayer + 0x58);
            bool death = *(bool*)((uint64_t)playerDeath + 0x84);

            void* MyWeapon = *(void**)((uint64_t)localPlayer + 0x84);
            int weapon = *(int*)((uint64_t)MyWeapon + 0x68);

            Vector3 myPos = get_position(get_transform(localPlayer));
            Vector3 enemyPos = get_position(get_transform(closestPlayer));
            
            void* NetworkBehaviour = *(void**)((uint64_t)closestPlayer + 0x24);
            int iduser = *(int*)((uint64_t)NetworkBehaviour + 0x14);
            float distance = Vector3::Distance(myPos, enemyPos);
            
            if(weapon == 6){
               if (distance > 20 && distance <= 30){
                m_MinTimeBetweenShots = 0;
                headch = 20;
                bodych = 46;
                nonech = 34;
                }
                if(distance <= 20){
                m_MinTimeBetweenShots = 0;
                headch = 30;
                bodych = 66;
                nonech = 4;
                }
                if(distance >= 30 && distance <= 50){
                m_MinTimeBetweenShots = 0;
                headch = 20;
                bodych = 50;
                nonech = 30;
                }
                if(distance > 50){
                m_MinTimeBetweenShots = 0;
                headch = 20;
                bodych = 40;
                nonech = 40;
                }
                }
            if(weapon == 4){
                if (distance > 20 && distance <= 30){
                m_MinTimeBetweenShots = 0.7;
                headch = 20;
                bodych = 46;
                nonech = 34;
                }
                if(distance <= 20){
                m_MinTimeBetweenShots = 0.7;
                headch = 20;
                bodych = 56;
                nonech = 24;
                }
                if(distance >= 30 && distance <= 60){
                m_MinTimeBetweenShots = 0.7;
                headch = 20;
                bodych = 50;
                nonech = 40;
                }
                }
            if(weapon == 10){
                if (distance > 20 && distance <= 30){
                m_MinTimeBetweenShots = 0.3;
                headch = 20;
                bodych = 46;
                nonech = 34;
                }
                if(distance <= 20){
                m_MinTimeBetweenShots = 0.3;
                headch = 20;
                bodych = 56;
                nonech = 24;
                }
                if(distance >= 30 && distance <= 80){
                m_MinTimeBetweenShots = 0.3;
                headch = 20;
                bodych = 30;
                nonech = 50;
                }
               
                }
           if(weapon == 1){
                if (distance > 20 && distance <= 30){
                m_MinTimeBetweenShots = 0.3;
                headch = 20;
                bodych = 46;
                nonech = 34;
                }
                if(distance <= 20){
                m_MinTimeBetweenShots = 0.3;
                headch = 20;
                bodych = 56;
                nonech = 24;
                }
                if(distance >= 30 && distance <= 60){
                m_MinTimeBetweenShots = 0.3;
                headch = 20;
                bodych = 50;
                nonech = 40;
                }

                }
           if(weapon == 7){
                if (distance > 20 && distance <= 30){
                m_MinTimeBetweenShots = 0.3;
                headch = 20;
                bodych = 46;
                nonech = 34;
                }
                if(distance <= 20){
                m_MinTimeBetweenShots = 0.3;
                headch = 20;
                bodych = 56;
                nonech = 24;
                }
                if(distance >= 30 && distance <= 60){
                m_MinTimeBetweenShots = 0.3;
                headch = 20;
                bodych = 50;
                nonech = 40;
                }
                
                }
           if(weapon == 0){
                if (distance > 20 && distance <= 30){
                m_MinTimeBetweenShots = 0.3;
                headch = 20;
                bodych = 46;
                nonech = 34;
                }
                if(distance <= 20){
                m_MinTimeBetweenShots = 0.3;
                headch = 20;
                bodych = 56;
                nonech = 24;
                }
                if(distance >= 30 && distance <= 60){
                m_MinTimeBetweenShots = 0.3;
                headch = 20;
                bodych = 50;
                nonech = 40;
                }
               
                }
            if(weapon == 2){
                if (distance > 20 && distance <= 30){
                m_MinTimeBetweenShots = 0.3;
                headch = 20;
                bodych = 46;
                nonech = 34;
                }
                if(distance <= 20){
                m_MinTimeBetweenShots = 0.3;
                headch = 20;
                bodych = 56;
                nonech = 24;
                }
                if(distance >= 30 && distance <= 60){
                m_MinTimeBetweenShots = 0.3;
                headch = 20;
                bodych = 50;
                nonech = 40;
                }
                }
            if(weapon == 5){
                if (distance > 20 && distance <= 30){
                m_MinTimeBetweenShots = 0.7;
                headch = 20;
                bodych = 46;
                nonech = 34;
                }
                if(distance <= 20){
                m_MinTimeBetweenShots = 0.7;
                headch = 30;
                bodych = 66;
                nonech = 4;
                }
                if(distance >= 30 && distance <= 50){
                m_MinTimeBetweenShots = 0.7;
                headch = 20;
                bodych = 50;
                nonech = 30;
                }
                if(distance > 50){
                m_MinTimeBetweenShots = 0.7;
                headch = 20;
                bodych = 40;
                nonech = 40;
                }
                
                
                }
                
                if (closestPlayer != localPlayer && MyWeapon != NULL && weapon != -1 && iduser != 0) {
                if(get_time() >= m_NextTimeCanFire) {
                                m_NextTimeCanFire = get_time() + m_MinTimeBetweenShots;
                
                                if(distance <= CrashDistance){
                                if(crashbow){
                                    if(weapon == 10){
                                CmdTryLaunch(MyWeapon, weapon, enemyPos + Vector3(0, 1.25f, 0), (enemyPos - myPos), 1);
                                }
                                }
                                }
                                
                                
                int random_num = distribution(generator);
        if (distance < AimDistance) {
                                if (random_num <= headch) {
                                    
                                if(AimKill){
                                CmdVerifyShot(MyWeapon, weapon, true, iduser, 2, enemyPos + Vector3(0, 1.25f, 0), (enemyPos - myPos), framecount);
                                }
                                
                                if(aimtools){
                                    CmdVerifyHit(MyWeapon, weapon, true, iduser, 2, framecount);
                                }
                                
                                } else if (random_num <= headch + bodych) {
                                
                                    
                                if(AimKill){
                                CmdVerifyShot(MyWeapon, weapon, true, iduser, 1, enemyPos + Vector3(0, 0.5f, 0), (enemyPos - myPos), framecount);
                                }
                                
                                
                                
                                if(aimtools){
                                    CmdVerifyHit(MyWeapon, weapon, true, iduser, 2, framecount);
                                }
                                
                  } else if (random_num <= headch + bodych + nonech) {
                                      if(AimKill){
    CmdVerifyShot(MyWeapon, weapon, false, -999, 0, Vector3(229229, 99999, 0), Vector3(0,0,0), framecount);
}
}
}
}
}
        
        }

        if (closestPlayer != nullptr) {
        void* inva = *(void**)((uint64_t)closestPlayer + 0x64);
        void* headsa = *(void**)((uint64_t)inva + 0x68);
        void* invas = *(void**)((uint64_t)localPlayer + 0x64);
        void* headsas = *(void**)((uint64_t)invas + 0x68);
        void *ccd = *(void **) ((uint64_t) player + 0x48);
        float distance = Vector3::Distance(get_position(get_transform(localPlayer)), get_position(get_transform(closestPlayer)));
        if(Telekill && distance <= TeleDistance){
            Vector3 enemyLoc = get_position(get_transform(closestPlayer));
            daan = true;
            set_position(get_transform(localPlayer),
                         Vector3(enemyLoc.x, enemyLoc.y,
                                 enemyLoc.z - 0.7));
        } else {
            daan = false;
        }
    } else {
            daan = false;
        }
        
        if(player != localPlayer){
        if(EnemyScale && ScaleEnemy >= 1){
            set_localScale(get_transform(player), Vector3(ScaleEnemy, ScaleEnemy, ScaleEnemy));
        } else {
            set_localScale(get_transform(player), Vector3(1, 1, 1));
        }
        
        if(HeadScale && ScaleHead >= 1){
            void *inva = *(void **) ((uint64_t) player + 0x64);
            void *headsa = *(void **) ((uint64_t) inva + 0x68);
            set_localScale(get_transform(headsa), Vector3(ScaleHead, ScaleHead, ScaleHead));
        } else {
            void *inva = *(void **) ((uint64_t) player + 0x64);
            void *headsa = *(void **) ((uint64_t) inva + 0x68);
            set_localScale(get_transform(headsa), Vector3(1, 1, 1));
        }
        
        
    }
    
    
  
    
     if(EspEn) {    
  
      if(player != localPlayer) {  
        if(!playerFind(player)) players.push_back(player);
    }
    }
    
  }
  return old_playeru(player);
}


bool (*old_Water)(void *instance);
bool Water(void *instance) {
    if (waterh) {
        return false;
    }
    return old_Water(instance);
}

bool (*old_Godm)(void *instance);
bool Godm(void *instance) {
    if(Unbr){
        return false;
        }
    return old_Godm(instance);
}

bool (*old_Donat)(void *instance);
bool Donat(void *instance) {
    if(donat){
        return true;
        }
    return old_Donat(instance);
}

bool (*_Air)(void *dudo);
bool Air(void *dudo) {
    if (dudo != NULL) {
        if (AirJump) {
            return true;
        }
    }
    return _Air(dudo);
}

bool (*old_AntiCrash)(void *instance);
bool AntiCrash(void *instance) {
        return false;
    return old_AntiCrash(instance);
}

bool (*old_AntiCrashn)(void *instance);
bool AntiCrashn(void *instance) {
        return false;
    return old_AntiCrashn(instance);
}

bool (*old_AntiCrashs)(void *instance);
bool AntiCrashs(void *instance) {
        return false;
    return old_AntiCrashs(instance);
}

bool (*old_AntiCrashns)(void *instance);
bool AntiCrashns(void *instance) {
        return false;
    return old_AntiCrashns(instance);
}

bool (*old_AntiCrashnsa)(void *instance);
bool AntiCrashnsa(void *instance) {
        return false;
    return old_AntiCrashnsa(instance);
}

bool (*old_AntiCrashnsas)(void *instance);
bool AntiCrashnsas(void *instance) {
        return false;
    return old_AntiCrashnsas(instance);
}

bool (*old_AntiCrashnsasa)(void *instance);
bool AntiCrashnsasa(void *instance) {
        *(bool *) ((uint64_t)instance + 0x38) = false;  
        *(void**)((uint64_t)instance + 0x3C) = NULL;
        *(void**)((uint64_t)instance + 0x40) = NULL;
        *(void**)((uint64_t)instance + 0x30) = NULL;
        *(void**)((uint64_t)instance + 0x34) = NULL;
        *(void**)((uint64_t)instance + 0x2C) = NULL;
        *(void**)((uint64_t)instance + 0x28) = NULL;
        *(void**)((uint64_t)instance + 0x24) = NULL;
        *(void**)((uint64_t)instance + 0x20) = NULL;
        *(void**)((uint64_t)instance + 0x1C) = NULL;
        *(void**)((uint64_t)instance + 0x18) = NULL;
        *(void**)((uint64_t)instance + 0x14) = NULL;
        *(void**)((uint64_t)instance + 0x10) = NULL;
    return old_AntiCrashnsasa(instance);
}

bool (*old_AntiCrashnsasn)(void *instance);
bool AntiCrashnsasn(void *instance) {
        return false;
    return old_AntiCrashnsasn(instance);
}

bool (*old_AntiCrashnsasan)(void *instance);
bool AntiCrashnsasan(void *instance) {
        return false;
    return old_AntiCrashnsasan(instance);
}

bool (*old_AntiCrashnsasna)(void *instance);
bool AntiCrashnsasna(void *instance) {
        return false;
    return old_AntiCrashnsasna(instance);
}

bool (*old_AntiCrashnsasana)(void *instance);
bool AntiCrashnsasana(void *instance) {
        return false;
    return old_AntiCrashnsasana(instance);
}

void DrawESP(ESP esp,int screenWidth,int screenHeight) {
    esp.DrawText(Color::Red(), "    MagicCheats.t.me", Vector2(screenWidth / 5.29, screenHeight / 1.023f), 25.0f); 
    
    if (Counter) {
        std::string Allplayers;
        Allplayers += "Count: ";
        int playerCount = players.size();
        Allplayers += std::to_string((int32_t) playerCount);

        esp.DrawText(Color::Red(), Allplayers.c_str(), Vector2(screenWidth / 2, 80), 18.0f);
    }
    
     if(EspEn) {     
     clearPlayers();
     
     if(EspEn){
     
     void *camera = get_camera(); 
     if(players.size() != NULL) {    
     for (int i = 0; i < players.size(); i++) {  
     auto Player = players[i];
     
     if(Player != localPlayer && get_camera() != NULL && Player != NULL ) {
         
     float distance = Vector3::Distance(getPos(localPlayer),getPos(Player));    
        
     Vector3 BottomPosition = Vector3(WorldToScreenPoint(camera,getPos(Player)));
     Vector3 HeadPos = Vector3(getPos(Player).x, getPos(Player).y + 2,getPos(Player).z);
     Vector3 HeadPosition = Vector3(WorldToScreenPoint(camera,HeadPos)); 
     
     
     float boxHeight = abs(HeadPosition.y - BottomPosition.y);
     float boxWidth = boxHeight * 0.65f;
            
     Rect PlayerRect(HeadPosition.x - (boxWidth / 2), (screenHeight - HeadPosition.y), boxWidth, boxHeight);                                                                             
     
     void* dhandler = *(void**)((uint64_t) players[i] + 0x58);
     bool isDead = *(bool*)((uint64_t) dhandler + 0x84);

     void* ClassNickLabel = *(void**)((uint64_t) players[i] + 0xA0);
     bool IsFriend = *(bool*)((uint64_t) ClassNickLabel + 0x44);
     
     if(HeadPosition.z < 1.f) continue;
     if(BottomPosition.z < 1.f) continue;   
     
     
     Color playerColor = BoxColor; // Устанавливаем цвет по умолчанию для других игроков.
                    Color jcolor = LineColor;
                    // Проверяем, является ли игрок другом и устанавливаем зеленый цвет.
                    if (IsFriend) {
                        playerColor = Color::Green();
                        jcolor = Color::Green();
                    }
                    // Проверяем, мертв ли игрок и устанавливаем красный цвет.
                    else if (isDead) {
                        playerColor = Color::Red();
                        jcolor = Color::Red();
                    }
                    
     
     if(Tracer) {                 
         esp.DrawLine(jcolor, LineThickness,Vector2(screenWidth / 2, screenHeight),Vector2(BottomPosition.x,screenHeight - BottomPosition.y));  
      }
      
      
    
      
     if(Distance) { 
        char extra[30];                       
        sprintf(extra, "%0.0f m", distance);
        esp.DrawText(playerColor, extra,Vector2(PlayerRect.x + (PlayerRect.width / 2),PlayerRect.y + PlayerRect.height + 30.0f), 20);    
     }
      
      if (EspName) {
                        void* NickLabel = *(void**)((uint64_t) players[i] + 0xA0);
                        void* Text = *(void**)((uint64_t) NickLabel + 0x18);
                        monoString* PlayerName = *(monoString**)((uint64_t) Text + 0x80);
                        char nick[0xFF] = {0};
                        sprintf(nick, "%s", PlayerName->toChars());
                        esp.DrawText(playerColor, nick, Vector2(HeadPosition.x, screenHeight - HeadPosition.y), 20);
                    }

        
      if (Weapon) {
                        void* NetworkBehaviour = *(void**)((uint64_t) players[i] + 0x84);
                        int wid = *(int*)((uint64_t) NetworkBehaviour + 0x68);
                        std::string weapon = get_weapon_text(wid);
                        esp.DrawText(playerColor, weapon.c_str(), Vector2(HeadPosition.x, screenHeight - HeadPosition.y - 20), 20);
                    }
    
    if (Box) {
                        esp.DrawBox(playerColor, 1.6, PlayerRect);
                    }

     }   
    }
   }             
  }
 }
 }
 
void *hack_thread(void *) {
       
   
    
    Il2CppAttach();
    
    sleep(5);   
   
   MSHookFunction((void *) getAbsoluteAddress(libName, 0x84AA80), (void *) AntiCrash,
                   (void **) &old_AntiCrash);
                   
    MSHookFunction((void *) getAbsoluteAddress(libName, 0x84AA88), (void *) AntiCrashn,
                   (void **) &old_AntiCrashn);
                   
    MSHookFunction((void *) getAbsoluteAddress(libName, 0x847094), (void *) AntiCrashs,
                   (void **) &old_AntiCrashs);
                   
    MSHookFunction((void *) getAbsoluteAddress(libName, 0x84AB64), (void *) AntiCrashns,
                   (void **) &old_AntiCrashns);
    MSHookFunction((void *) getAbsoluteAddress(libName, 0x84AD20), (void *) AntiCrashns,
                   (void **) &old_AntiCrashnsa);
    MSHookFunction((void *) getAbsoluteAddress(libName, 0x84AF9C), (void *) AntiCrashns,
                   (void **) &old_AntiCrashnsas);
    MSHookFunction((void *) getAbsoluteAddress(libName, 0x84B710), (void *) AntiCrashns,
                   (void **) &old_AntiCrashnsasa);
    MSHookFunction((void *) getAbsoluteAddress(libName, 0x84B218), (void *) AntiCrashns,
                   (void **) &old_AntiCrashnsasn);
    MSHookFunction((void *) getAbsoluteAddress(libName, 0x84B494), (void *) AntiCrashns,
                   (void **) &old_AntiCrashnsasan);
    MSHookFunction((void *) getAbsoluteAddress(libName, 0x909EE4), (void *) AntiCrashns,
                   (void **) &old_AntiCrashnsasna);
    MSHookFunction((void *) getAbsoluteAddress(libName, 0x90A324), (void *) AntiCrashns,
                   (void **) &old_AntiCrashnsasana);
   
     
    set_localScale = (void (*)(void *, Vector3)) (uintptr_t) Il2CppGetMethodOffset("UnityEngine.dll", "UnityEngine", "Transform", "set_localScale", 1);
    set_position = (void (*)(void*, Vector3)) (uintptr_t) Il2CppGetMethodOffset("UnityEngine.dll", "UnityEngine", "Transform", "set_position", 1);
    get_camera = (void *(*)()) (uintptr_t) Il2CppGetMethodOffset("UnityEngine.dll", "UnityEngine", "Camera", "get_main",0);
    WorldToScreenPoint = (Vector3 (*)(void *, Vector3)) (uintptr_t) Il2CppGetMethodOffset("UnityEngine.dll", "UnityEngine", "Camera", "WorldToScreenPoint", 1);
    get_transform = (void *(*)(void *)) (uintptr_t) Il2CppGetMethodOffset("UnityEngine.dll", "UnityEngine", "Component", "get_transform", 0);
    get_position = (Vector3 (*)(void *)) (uintptr_t) Il2CppGetMethodOffset("UnityEngine.dll", "UnityEngine", "Transform", "get_position", 0);
    get_local = (bool (*)(void*))getAbsoluteAddress("libil2cpp.so", 0x1595950); 
    
    MSHookFunction((void *) getAbsoluteAddress(libName, 0x83F088), (void *) Water,
                   (void **) &old_Water);
    MSHookFunction((void *) getAbsoluteAddress(libName, 0x907588), (void *) Donat,
                   (void **) &old_Donat);
       
    get_health = (float (*)(void *)) (uintptr_t) Il2CppGetMethodOffset("Assembly-CSharp.dll", "Oxide", "PlayerManager", "get_health", 0);    
    MSHookFunction((void *) getAbsoluteAddress(libName, 0x8291EC), (void *) Godm,
                   (void **) &old_Godm);
    MSHookFunction((void *)(getAbsoluteAddress(libName, 0x829A28)), (void *)_FPHitScan_Update, (void **)&FPHitScan_Update);
       
    
    Tools::Hook(Il2CppGetMethodOffset("Assembly-CSharp.dll", "Oxide", "PlayerManager", "Update", 0), 
    (void *) playeru, 
    (void **) &old_playeru);  
    
    MSHookFunction((void *) getAbsoluteAddress("libil2cpp.so", 0x91C9F8), (void *) _SimulationHelper, (void **) &SimulationHelper);
    MSHookFunction((void *) getAbsoluteAddress("libil2cpp.so", 0x90A7B4), (void *) _CmdVerifyShot, (void **) &CmdVerifyShot);
    MSHookFunction((void *) getAbsoluteAddress("libil2cpp.so", 0x90A9C0), (void *) _CmdVerifyHit, (void **) &CmdVerifyHit);
    MSHookFunction((void *) getAbsoluteAddress("libil2cpp.so", 0x90AB6C), (void *) _CmdTryLaunch, (void **) &CmdTryLaunch);
    
    get_time = (float (*)()) getAbsoluteAddress(libName, 0x229BC80);
    
    Tools::Hook(Il2CppGetMethodOffset("Assembly-CSharp.dll", "Oxide", "PlayerLoot", "OnDestroy", 0), 
    (void *) onDestroy, 
    (void **) &old_onDestroy);    
    
    Tools::Hook(Il2CppGetMethodOffset("Assembly-CSharp.dll", "Oxide", "CCDrivenController", "Update", 0), 
    (void *) CCD, 
    (void **) &old_CCD);    
     
    MSHookFunction((void *) getAbsoluteAddress(libName, 0x231A820), (void *) Air,
                   (void **) &_Air);
     
    return NULL;
}


JNIEXPORT jobjectArray  JNICALL Java_Weave_Main_getFeatures(JNIEnv *env, jobject activityObject) {jobjectArray ret;
        	  
	const char *features[] = {
        
        //pages
		
	"page_Main_testicon.png_Globals,Aim,Player", // 0
		"page_Visuals_testicon.png_Esp", // 1
		
        
        //blocks
		"block_0_0_Globals,Settings", // 0, 1
		"block_0_1_Aim, Settings",//2,3
		"block_0_2_Player, Settings", // 4,5
		"block_1_0_Esp", // 6
        
        //functions
		
        "checkbox_0_Ignore Friends_5",
        "checkbox_0_Donate Hack_20001",
        "checkbox_0_Unbreaking Tools_62",
        "checkbox_0_Tele Kill_6",
        "slider_1_TeleKill Distance_20_1_7",
        
        "title_0_Health",
        "checkbox_0_Anti Death_9",
        "title_1_Health",
        "slider_1_Max Health_99_1_10",
        
        "title_1_Camera",
        "checkbox_1_Camera UP_21",
        "checkbox_1_Camera DOWN_22",
        "checkbox_1_Camera RESET_23",
        
        "title_0_Teleport",
        "checkbox_0_Teleport Radiation_83",
        "checkbox_0_Teleport City_84",
        "checkbox_0_Teleport Sand Station_85",
        "checkbox_0_Teleport Safe Zone_86",
        
        "title_2_Magic Bullets",
        "checkbox_2_Enable_17",
        "title_3_Magic Bullets",
        "slider_3_Max Distance_240_1_18",
        
        "title_2_Aim Kill",
        "checkbox_2_Enable_171",
        "title_3_AimKill",
        "slider_3_Max Distance_240_1_181",
        "checkbox_2_Aim Kill Axe_1981",
        
        "title_4_Scale",
        "checkbox_4_Enemy Scale_13376",
        "checkbox_4_HeadScale_133766",
        "title_5_Scale",
        "slider_5_Scale Enemy_50_1_13377",
        "slider_5_Scale Head_50_1_133777",

        "title_4_Kick",
        "checkbox_4_Kick_8",
        "title_4_Walk",
        "checkbox_4_Walk Underwater_8632",
        "checkbox_4_Air Jump_60",
        "checkbox_4_Frog Mode_55",
        
        "title_4_Player Position",
        "checkbox_4_Enable_40",
        "title_5_Player Position",
        "checkbox_5_PlayerPos Forward_45",
        "checkbox_5_PlayerPos Backward_46",
        "checkbox_5_PlayerPos Down_41",
        "checkbox_5_PlayerPos Up_42",
        "checkbox_5_PlayerPos Left_43",
        "checkbox_5_PlayerPos Right_44",
        
        "title_4_Controller",
        "checkbox_4_Crouch SpeedHack_11",
        "checkbox_4_Jump Hack_13",
        "checkbox_4_Gravity Hack_15",
        "title_5_Controller",
        "slider_5_Speed_20_1_12",
        "slider_5_Jump Height_50_1_14",
        "slider_5_Gravity_20_1_16",
        
		"checkbox_6_Enable_1",
		"checkbox_6_Tracer_2",
        "checkbox_6_Box_3",
        "checkbox_6_Distance_4",
        "checkbox_6_Weapon_66",
        "checkbox_6_Name_66612",
        "checkbox_6_Count_6661",
        
        
        
    };
        
	int Total_Feature = (sizeof features / sizeof features[0]); 
	
	ret = (jobjectArray) env->NewObjectArray(Total_Feature, env->FindClass("java/lang/String"), env->NewStringUTF(""));
	int i;
	for (i = 0; i < Total_Feature; i++)
    env->SetObjectArrayElement(ret, i, env->NewStringUTF(features[i]));
	return (ret);
}

std::string jstring2string(JNIEnv *env, jstring jStr) {
    if (!jStr)
        return "";

    const jclass stringClass = env->GetObjectClass(jStr);
    const jmethodID getBytes = env->GetMethodID(stringClass, "getBytes", "(Ljava/lang/String;)[B");
    const jbyteArray stringJbytes = (jbyteArray) env->CallObjectMethod(jStr, getBytes, env->NewStringUTF("UTF-8"));

    size_t length = (size_t) env->GetArrayLength(stringJbytes);
    jbyte* pBytes = env->GetByteArrayElements(stringJbytes, NULL);

    std::string ret = std::string((char *)pBytes, length);
    env->ReleaseByteArrayElements(stringJbytes, pBytes, JNI_ABORT);

    env->DeleteLocalRef(stringJbytes);
    env->DeleteLocalRef(stringClass);
    return ret;
}

JNIEXPORT void JNICALL Java_Weave_Main_Callback(JNIEnv *env, jobject activityObject, jint feature, jboolean check, jint value, jfloat value2, jstring value3, jint red, jint green, jint blue) {
	std::string value_str = jstring2string(env, value3);
	
	switch (feature) {	      
    
    
		
    
       case 1:
            EspEn = !EspEn;
           break;
           
         case 2:
            Tracer = !Tracer;
           break;
           
         case 3:
            Box = !Box;
           break;
         
          
         case 4:
            Distance = !Distance;
           break;
         case 66:
             Weapon = !Weapon;
           break;
         case 5:
            IgnoreFriends = !IgnoreFriends;
           break;
          case 6:
            Telekill = !Telekill;
           break;
        case 7:
            TeleDistance = value;
           break;
         case 8:
            Kick = !Kick;
           break;
           case 9:
            AntiDeath = !AntiDeath;
           break;
        case 10:
            MaxHealth = value;
           break;
           case 11:
            CrouchSpeed = !CrouchSpeed;
           break;
        case 12:
            Speed = value;
           break;
          case 13:
            JumpHack = !JumpHack;
           break;
        case 40:
            PlayerPos = !PlayerPos;
        break;
        case 20001:
            donat = !donat;
        break;
        case 41:
            cowm = !cowm;
        break;
        case 42:
            cum = !cum;
        break;
        case 43:
            celm = !celm;
        break;
        case 44:
            crigm = !crigm;
        break;
        case 45:
            cfwm = !cfwm;
        break;
        case 46:
            cbwm = !cbwm;
        break;
        case 14:
            JumpValue = value;
           break;
         case 55:
            FrogHack = !FrogHack;
           break;
        case 15:
            GravityHack = !GravityHack;
           break;
        case 83:
            TpRad = !TpRad;
        break;
        case 60:
            AirJump = !AirJump;
        break;
        case 61:
            Unlo = !Unlo;
        break;
        case 62:
            Unbr = !Unbr;
        break;
        case 84:
            TpCity = !TpCity;
        break;
        case 85:
            Tpme = !Tpme;
        break;
        case 16:
            Gravity = value;
           break;
           case 17:
            MagicBullet = !MagicBullet;
           break;
           case 171:
            AimKill = !AimKill;
           break;
           case 1816:
               AimDelay = value;
           break;
           
           
           
            
           case 13376:
               EnemyScale = !EnemyScale;
               break;
            case 13377:
                ScaleEnemy = value;
                break;
          case 133766:
               HeadScale = !HeadScale;
               break;
            case 133777:
                ScaleHead = value;
                break;
           
           case 281:
               crashbow = !crashbow;
           break;
           case 282:
               CrashDistance = value;
           break;
           case 8632:
               waterh = !waterh;
               break;
           case 86:
               TpSafe = !TpSafe;
            break;
        case 18:
            MagicDistance = value;
           break;
       case 181:
            AimDistance = value;
           break;
       case 1981:
           aimtools = !aimtools;
           break;
        case 189:
            AimTrigger = value;
         break;
        case 191:
            Testf = !Testf;
            break;
        case 19:
            headch = value;
           break;
           case 20:
            bodych = value;
           break;
           case 381:
           InfiniteBullet = !InfiniteBullet;
           break;
           case 21:
               cup = !cup;
               break;
           case 22:
               cown = !cown;
               break;
          case 23:
               cdef = !cdef;
               break;
            case 2023:
                oneshot = value;
                break;
            case 9999:
                anticrash = !anticrash;
                break;
             case 6661:
                 Counter = !Counter;
             break;
             case 66612:
                 EspName = !EspName;
                 break;
             case 8888:
                 EspDura = !EspDura;
                 break;
             case 666122:
                 PickupDistance = !PickupDistance;
                 break;
             case 666123:
                 PickupName = !PickupName;
                 break;
             
             case 66618:
                 dudant = !dudant;
              break;
              case 2001:
                  AimToolsa = !AimToolsa;
               break;
               case 99997:
                   AntiKick = !AntiKick;
                break;
	}
}

JNIEXPORT void JNICALL
Java_Weave_menu_Menu_DrawOn(JNIEnv *env, jclass type, jobject espView, jobject canvas) {   
    espOverlay = ESP(env, espView, canvas);
    if (espOverlay.isValid()) {
         DrawESP(espOverlay, espOverlay.getWidth(), espOverlay.getHeight());
    }
  }
}

JNIEXPORT jint JNICALL
JNI_OnLoad(JavaVM *vm, void *reserved) {
    JNIEnv *globalEnv;
    vm->GetEnv((void **) &globalEnv, JNI_VERSION_1_6);

    pthread_t ptid;
    pthread_create(&ptid, NULL, hack_thread, NULL);

    return JNI_VERSION_1_6;
}

JNIEXPORT void JNICALL
JNI_OnUnload(JavaVM *vm, void *reserved) {}
